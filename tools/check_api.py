#!/usr/bin/env python3
import argparse
from schema import current
import re
import sys
from pathlib import Path

root = Path(__file__).resolve().parent.parent
ap = argparse.ArgumentParser(description="Checks that every op and event in the schema is served by the hosts that are given")
ap.add_argument("--client", type=Path, help="directory with the client's sources; omitted: client ops are not checked")
ap.add_argument("--server", type=Path, help="directory with the server's sources; omitted: server ops are not checked")
args = ap.parse_args()
api = current()

def references(paths):
    ops, events = set(), set()
    for path in paths:
        text = path.read_text(encoding="utf-8", errors="ignore")
        ops.update(re.findall(r"Op::(\w+)", text))
        ops.update(re.findall(r"\bOp(\w+)\(", text))
        events.update(re.findall(r"Event::(\w+)", text))
    return ops, events


hosts = {}
for name, path in (("client", args.client), ("server", args.server)):
    if path is not None:
        files = list(path.rglob("*.cpp"))
        if not files:
            ap.error(f"No C++ sources under {path}")
        hosts[name] = references(files)
_, runtime = references(p for p in (root / "sdk/perlin").rglob("*.hpp") if "gen" not in p.parts)

problems = []
for op in api["ops"]:
    name = op["name"]
    for host in op["hosts"]:
        if host not in hosts:
            continue
        if name not in hosts[host][0]:
            problems.append(f"{host}: Op::{name} (0x{op['id']:04X}) is in the schema but the {host} never serves it")

internal = {"Load", "Unload"}
for ev in api["events"]:
    name = ev["name"]
    if name in internal:
        continue
    for host in ev["hosts"]:
        if host not in hosts:
            continue
        if name not in hosts[host][1]:
            problems.append(f"{host}: Event::{name} ({ev['id']}) is in the schema but the {host} never raises it")
    if any(t["name"] == "internal" for t in ev["tags"]) and name not in runtime:
        problems.append(f"sdk: internal Event::{name} is never consumed by the runtime")

print(f"check_api: {len(api['ops'])} operations, {len(api['events'])} events, schema v{api['version']}")
for p in problems:
    print("  " + p)
sys.exit(1 if problems else 0)
