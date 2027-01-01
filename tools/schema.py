"""Shared in-memory view for source checks. No generated file required."""
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'codegen'))

from perlin_codegen.backends.json_ir import document
from perlin_codegen.parser import load


def current():
    return document(load(ROOT / 'api'))
