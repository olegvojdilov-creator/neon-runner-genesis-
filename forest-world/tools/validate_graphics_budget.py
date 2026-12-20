#!/usr/bin/env python3
"""Static Mega Drive graphics-layout regression checks for FOREST WORLD."""
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
HEADER = (ROOT / "inc/forest_world.h").read_text(encoding="utf-8")
LEVEL = (ROOT / "src/levels/level_graphics.c").read_text(encoding="utf-8")
RENDER = (ROOT / "src/actors/actor_render.c").read_text(encoding="utf-8")
TIGER = (ROOT / "src/tiger_gfx.h").read_text(encoding="utf-8")

def fail(message):
    print(f"GRAPHICS BUDGET ERROR: {message}", file=sys.stderr)
    raise SystemExit(1)

def macro(name):
    match = re.search(rf"^#define\\s+{name}\\s+(.+)$", HEADER, re.M)
    if not match:
        fail(f"missing #define {name}")
    return match.group(1).strip()

def evaluate(expr, values):
    expr = expr.replace("TILE_USER_INDEX", "16")
    for key, value in values.items():
        expr = re.sub(rf"\\b{key}\\b", str(value), expr)
    if not re.fullmatch(r"[0-9+*()\\s-]+", expr):
        fail(f"unsupported resource expression: {expr}")
    return eval(expr, {"__builtins__": {}}, {})

frame_count = int(macro("TIGER_FRAME_COUNT"))
gfx_base = 16
values = {"GFX_BASE": gfx_base, "TIGER_FRAME_COUNT": frame_count}
tiger_base = evaluate(macro("TIGER_GFX_BASE"), values)
enemy_base = evaluate(macro("ENEMY_GFX_BASE"), {**values, "TIGER_GFX_BASE": tiger_base})
enum_match = re.search(r"enum\\s*\\{([^}]+)\\};", HEADER, re.S)
if not enum_match:
    fail("tile enum not found")
tile_names = [part.strip().split("=")[0].strip() for part in enum_match.group(1).split(",") if part.strip()]
world_count = len(tile_names) - 1
enemy_tiles = 9
world_range = (gfx_base, gfx_base + world_count)
tiger_range = (tiger_base, tiger_base + frame_count * 16)
enemy_range = (enemy_base, enemy_base + enemy_tiles)

for name, (start, end) in (("world", world_range), ("tiger", tiger_range), ("enemy", enemy_range)):
    if start < 0 or end > 2048:
        fail(f"{name} tile range [{start}, {end}) exceeds Mega Drive VRAM tile indices")
if world_range[1] > tiger_range[0]:
    fail(f"world/tiger overlap: {world_range} vs {tiger_range}")
if tiger_range[1] > enemy_range[0]:
    fail(f"tiger/enemy overlap: {tiger_range} vs {enemy_range}")

if f"for (f=0; f<{frame_count}; f++)" not in TIGER:
    fail("tiger frame generator does not build every declared frame")
if "TIGER_FRAME_COUNT * 16" not in LEVEL:
    fail("tile upload size is not tied to TIGER_FRAME_COUNT")
if "frame = ((animationTick - 1) / 3) % 6" not in RENDER and frame_count >= 6:
    fail("walk renderer no longer uses the six declared stride poses")
if "ENEMY_GFX_BASE" not in RENDER:
    fail("enemy renderer does not use the reserved enemy tile base")

print("FOREST WORLD graphics budget OK")
print(f"world: {world_range[0]}..{world_range[1]-1} ({world_count} tiles)")
print(f"tiger: {tiger_range[0]}..{tiger_range[1]-1} ({frame_count} frames / {frame_count*16} tiles)")
print(f"enemy: {enemy_range[0]}..{enemy_range[1]-1} ({enemy_tiles} tiles)")
