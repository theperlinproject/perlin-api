"""Compact, immutable wire descriptors shared by all script VMs."""
from ..model import Enum, Alias, Struct, BUILTINS
from ..common import const_name


def generate(api):
    types, fields, ids = [], [], {'None': 0}
    types.append('{Kind::Void}')
    by_name = {d.name: d for d in api.enums + api.aliases + api.structs}

    def wire(ref):
        key = str(ref)
        if key in ids:
            return ids[key]
        n = ref.name
        d = by_name.get(n)
        if isinstance(d, Alias):
            return wire(d.target)
        if isinstance(d, Enum):
            n = d.base
        elif n == 'flagset':
            return wire(ref.args[0])
        elif n == 'indexset':
            return wire(ref.args[1])
        if isinstance(d, Struct):
            members = []
            for f in d.fields:
                tid = wire(f.type)
                default = '0'
                if f.default is not None:
                    if f.default.kind == 'ident':
                        if isinstance(by_name.get(f.type.name), Enum):
                            default = f'static_cast<double>(abi::{f.type.name}::{f.default.value})'
                        else:
                            default = 'abi::' + const_name(f.default.value)
                    else:
                        default = f.default.text
                members.append(f'{{"{f.name}", {tid}, {default}}}')
            row = f'Kind::Record, {len(fields)}, {len(members)}'
            fields.extend(members)
        elif n in BUILTINS:
            row = 'Kind::' + n.title().replace('_', '')
        elif n in ('optional', 'list', 'array', 'pair'):
            row = f'Kind::{n.title()}, {wire(ref.args[0])}'
            if n == 'pair':
                row += f', {wire(ref.args[1])}'
            if n == 'array':
                row += f', {ref.args[1]}'
        else:
            raise ValueError(key)
        ids[key] = len(types)
        types.append('{' + row + '}')
        return ids[key]

    ops = [f'{{"{o.name}", {o.id}, {wire(o.request)}, {wire(o.response)}}}' for o in api.ops]
    events = [f'{{"{e.name}", {e.id}, {wire(e.payload)}}}' for e in api.events]
    constants = [f'{{"", "{c.name}", double(abi::{const_name(c.name)})}}' for c in api.consts]
    for e in api.enums:
        names = [m.name for m in e.members]
        if e.is_flags and 'None' not in names:
            names.insert(0, 'None')
        constants.extend(f'{{"{e.name}", "{n}", double(abi::{e.name}::{n})}}' for n in names)
    out = ['// Generated from api/**/*.papi by generate.py.']
    for declaration, rows in [('Type types', types), ('Field fields', fields), ('Operation operations', ops),
                              ('Event events', events), ('Constant constants', constants)]:
        out.append(f'static constexpr {declaration}[] = {{')
        out.extend('    ' + row + ',' for row in rows)
        out.append('};')
    return {'sdk/luau/perlin.d.luau': declarations(api), 'host/luau/Schema.inc': '\n'.join(out) + '\n'}


def declarations(api):
    """Global definition file for Luau language servers."""
    names = {s.name for s in api.structs}
    keywords = set('and break do else elseif end false for function if in local nil not or repeat return then true until while'.split())

    def key(name):
        return f'["{name}"]' if name in keywords else name

    def typename(t):
        n = t.name
        if n in names:
            return 'Papi' + n
        if n in ('string', 'rest_text', 'bytes', 'rest_bytes'):
            return 'string'
        if n in ('i64', 'u64', 'indexset'):
            return '(number | string)'
        if n == 'bool':
            return 'boolean'
        if n in ('array', 'list'):
            return '{' + typename(t.args[0]) + '}'
        if n == 'pair':
            return '{' + typename(t.args[0]) + ' | ' + typename(t.args[1]) + '}'
        if n == 'optional':
            return typename(t.args[0]) + '?'
        if isinstance(api.find(n), Alias):
            return typename(api.find(n).target)
        return 'number'

    lines = ['-- Generated from api/**/*.papi. Load as a Luau global definition file.']
    for s in api.structs:
        lines.append('type Papi' + s.name + ' = {')
        for f in s.fields:
            lines.append('    ' + key(f.name) + ': ' + typename(f.type) + ',')
        lines.append('}')
    lines += ['type PerlinAPI = {', '    raw: (number, string) -> (string?, number?),',
              '    on: (string | number, ((any) -> any)?) -> (),']
    lines.extend(f'    {key(c.name)}: number,' for c in api.consts)
    for group, entries in [('Op', api.ops), ('Event', api.events)]:
        lines.append('    ' + group + ': {')
        lines.extend(f'        {key(d.name)}: number,' for d in entries)
        lines.append('    },')
    lines.append('    Enum: {')
    for e in api.enums:
        members = [key(m.name) + ': number' for m in e.members]
        if e.is_flags and not any(m.name == 'None' for m in e.members):
            members.append('None: number')
        lines.append('        ' + key(e.name) + ': {' + ', '.join(members) + '},')
    lines.append('    },')
    for op in api.ops:
        req = typename(op.request) if op.request else ''
        res = typename(op.response) if op.response else 'boolean'
        lines.append(f'    {key(op.name)}: ({req}) -> ({res}?, number?),')
    lines.extend(['}', 'declare papi: PerlinAPI', 'declare perlin: PerlinAPI', ''])
    return '\n'.join(lines)
