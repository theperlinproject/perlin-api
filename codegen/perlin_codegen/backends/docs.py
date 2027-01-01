from collections import defaultdict

from ..common import snake

# The hand-written page of a revision. Revisions without one are explained by their schema docs alone.
GUIDES = {
    2: ('camera-blocks-animation.md', 'Camera, block rendering and animation'),
    3: ('content-mods.md', 'Content mods'),
    4: ('AUTOMATION.md', 'Client automation'),
    5: ('revisions/REVISION5.md', 'Retained graphics'),
    7: ('revisions/REVISION7.md', 'Lighting and server actors'),
    8: ('revisions/REVISION8.md', 'GPU, jobs and world tools'),
    9: ('revisions/REVISION9.md', 'Timers, data jobs and snapshots'),
    10: ('revisions/REVISION10.md', 'Content, dependencies and background work'),
    11: ('revisions/REVISION11.md', 'HUD layout'),
    16: ('PACKETS.md', 'Packet control'),
    17: ('revisions/REVISION17.md', 'Client access'),
    18: ('revisions/REVISION18.md', 'Forms, books and benchmarks'),
    19: ('revisions/REVISION19.md', 'Game state and GPU layers'),
    20: ('revisions/REVISION20.md', 'Shared bindings and runtime assets'),
    21: ('revisions/REVISION21.md', 'Alternate bindings, maps and actor state'),
    22: ('revisions/REVISION22.md', 'Post effects, lights and camera paths'),
    23: ('revisions/REVISION23.md', 'Rigging, world edits and emitters'),
    26: ('revisions/REVISION26.md', 'Gaps found by mod ports'),
    27: ('revisions/REVISION27.md', 'Culling'),
    29: ('revisions/REVISION29.md', 'Springs, NPCs, GPU targets and world overlays'),
    28: ('revisions/REVISION28.md', 'Performance control'),
}

def link(api, r):
    if r is None:
        return '-'
    if isinstance(r, int):
        return str(r)
    if r.args:
        return f'{r.name}&lt;' + ', '.join(link(api, a) for a in r.args) + '&gt;'
    if api.find(r.name) is not None:
        return f'[{r.name}](#{r.name.lower()})'
    return f'`{r.name}`'

def tagline(d, skip=('doc', 'hosts', 'permission')):
    extra = [t for t in d.tags if t.name not in skip]
    return ' '.join('`@' + t.name + ('(' + ', '.join(str(a) for a in t.args) + ')' if t.args else '') + '`' for t in extra)

def since(d):
    t = d.tag('since')
    return int(t.args[0]) if t else 1

def category(o):
    t = o.tag('category')
    return t.args[0] if t else 'other'

def names(items):
    return ', '.join(f'`{i.name}`' for i in items)

def operations(api):
    out = ['# Operations by area', '',
           'Generated from `api/**/*.papi` by `codegen/generate.py`. Edit the schema, not this file.', '',
           f'Revision {api.version} has {len(api.ops)} operations and {len(api.events)} events: '
           + ', '.join(f'{sum(h in o.hosts for o in api.ops)} operations and {sum(h in e.hosts for e in api.events)} events on the {h}'
                       for h in ('client', 'server')) + '. Some are on both. '
           'The [reference](API.md) has the request and response of each one.', '',
           '`Since` is the revision that added the operation. A game with an older revision answers `UnknownOp`, see [Versioning](versioning.md).', '']
    for host in ('client', 'server'):
        areas = defaultdict(list)
        for o in sorted(api.ops, key=lambda o: o.name):
            if host in o.hosts:
                areas[category(o)].append(o)
        out += [f'## {host.capitalize()}', '']
        for area, ops in sorted(areas.items()):
            out += [f'### {host.capitalize()}: {area} ({len(ops)})', '', '| Operation | Since | Permission | What it does |', '|---|---|---|---|']
            for o in ops:
                out.append(f'| `{o.name}` | {since(o)} | {", ".join(o.permissions) or "-"} | {o.doc()} |')
            out.append('')
        out += [f'### {host.capitalize()}: events', '',
                names(sorted((e for e in api.events if host in e.hosts), key=lambda e: e.name)), '']
    return '\n'.join(out)

def revisions(api):
    out = ['# What each revision added', '',
           'Generated from `api/**/*.papi` by `codegen/generate.py`. Edit the schema, not this file.', '',
           'Every revision only adds, so a plugin built for one keeps working on all later ones. See [Versioning](versioning.md).', '']
    for r in range(api.version, 0, -1):
        ops = [o for o in api.ops if since(o) == r]
        events = [e for e in api.events if since(e) == r]
        out += [f'## Revision {r}', '']
        if r in GUIDES:
            page, title = GUIDES[r]
            out += [f'Guide: [{title}]({page})', '']
        if r == 1:
            out += [f'The first release: {len(ops)} operations and {len(events)} events. See [Operations by area](OPERATIONS.md).', '']
            continue
        if r not in GUIDES:
            out += [f'- `{o.name}`: {o.doc()}' if o.doc() else f'- `{o.name}`' for o in ops]
        elif ops:
            out.append(f'{len(ops)} {"operation" if len(ops) == 1 else "operations"}: {names(ops)}')
        if events:
            out += ['', f'{len(events)} {"event" if len(events) == 1 else "events"}: {names(events)}']
        out.append('')
    return '\n'.join(out)

def generate(api):
    out = [f'# Perlin mod API reference (schema v{api.version})', '',
           'Generated from `api/**/*.papi` by `codegen/generate.py`. Edit the schema, not this file.', '',
           '## Tags', '', '| Tag | Parameters | Applies to | Meaning |', '|---|---|---|---|']
    for t in api.tags.values():
        out.append(f'| `@{t.name}` | {", ".join(t.params) or "-"} | {", ".join(t.targets)} | {t.doc()} |')
    out += ['', '## Ops', '', '| Id | Op | C | Request | Response | Hosts | Permission | Notes |', '|---|---|---|---|---|---|---|---|']
    for o in sorted(api.ops, key=lambda o: o.id):
        note = (o.doc() + ' ' + tagline(o)).strip()
        out.append(f'| 0x{o.id:04X} | {o.name} | `perlin_{snake(o.name)}` | {link(api, o.request)} | {link(api, o.response)} | '
                   f'{", ".join(o.hosts)} | {", ".join(o.permissions) or "-"} | {note} |')
    out += ['', '## Events', '', '| Id | Event | Payload | Hosts | Notes |', '|---|---|---|---|---|']
    for e in sorted(api.events, key=lambda e: e.id):
        note = (e.doc() + ' ' + tagline(e)).strip()
        out.append(f'| {e.id} | {e.name} | {link(api, e.payload)} | {", ".join(e.hosts)} | {note} |')
    out += ['', '## Enums', '']
    for e in api.enums:
        out += [f'### {e.name}', '', (e.doc() + f' ({"flags" if e.is_flags else "enum"} over `{e.base}`)').strip(), '']
        out.append(', '.join(f'`{m.name}`={("1<<" if e.is_flags else "")}{m.value}' for m in e.members))
        out.append('')
    out += ['## Aliases', '']
    for a in api.aliases:
        out.append(f'- **{a.name}** = {link(api, a.target)} {a.doc()}')
    out += ['', '## Structs', '']
    for s in api.structs:
        out += [f'### {s.name}', '']
        if s.doc():
            out += [s.doc(), '']
        if s.fields:
            out += ['| Field | Type | Default | Notes |', '|---|---|---|---|']
            for f in s.fields:
                note = ' '.join(['`@' + t.name + ('(' + ', '.join(str(a) for a in t.args) + ')' if t.args else '') + '`' for t in f.tags if t.name != 'doc'] +
                                [next((t.args[0] for t in f.tags if t.name == 'doc' and t.args), '')]).strip()
                out.append(f'| {f.name} | {link(api, f.type)} | {f.default.text if f.default else ""} | {note} |')
        out.append('')
    return {'api/README.md': source_index(api), 'docs/API.md': '\n'.join(out) + '\n', 'docs/OPERATIONS.md': operations(api), 'docs/REVISIONS.md': revisions(api)}


def source_index(api):
    lines = ['# Schema sources', '',
             'Edit the relevant `.papi` file and run `python3 codegen/generate.py` from the repository root.',
             'The numeric prefixes control parse order. The `@since` tag records the revision.', '',
             'See [the syntax guide](../docs/schema-and-codegen.md) and [operations by area](../docs/OPERATIONS.md).',
             'This index is generated from the same declarations as the SDK.', '',
             '| Source | Operations | Events |', '| --- | ---: | ---: |']
    files = {d.file for d in [*api.tags.values(), *api.order, *api.ops, *api.events]}
    for path in sorted(files):
        ops = sum(d.file == path for d in api.ops)
        events = sum(d.file == path for d in api.events)
        lines.append(f'| [{path}]({path}) | {ops} | {events} |')
    return '\n'.join(lines) + '\n'
