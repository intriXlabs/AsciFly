# Total Ops Per Cycle (Full `nextFrame()`)

Reading the whole file, `nextFrame()` does **five things** per frame:

1. `updateTerminalSize()` — 1 syscall (ioctl)
2. `simulateFirefly()` × N — positions + blinking + colors
3. `updateGlow()` — N × (2·reachRows+1)·(2·reachCols+1) cells
4. `drawBackground()` — R·C cells, each with `backgroundAt()` + ANSI string building
5. `drawFireflies()` × N — ANSI string building per firefly

The **dominant cost is not the physics** — it's the **string building for ANSI escape codes** and the **glow spread**. Here are the three numbers per firefly per frame (whole pipeline):

| Case | Ops per firefly per frame |
|---|---|
| **Best** (no glow, no bush overlap, short ANSI) | **~350–450** |
| **Average** (glow on, typical bush/glow overlap) | **~700–900** |
| **Worst** (max glow radius, dense bush, all boundaries hit) | **~1,500–2,000** |

### Where the ops actually go (average case, per firefly)

| Stage | ~Ops | Note |
|---|---|---|
| `updateFireflyPositions` | ~50 | what we counted before |
| `updateFireflyBlinking` | ~6 | trivial |
| `updateFireflyColors` | ~15 | 3 lerps + casts |
| `updateGlow` (per firefly) | **~400–600** | `(2·reachCols+1)·(2·reachRows+1)` cells, each with sqrt + 3 float adds. With radius 4 → 9×5 = **45 cells** × ~10 ops = ~450 |
| `drawFireflies` (per firefly) | **~150–250** | 6–8 `std::to_string` calls + string concatenations for cursor + fg + bg + reset |
| `drawBackground` (amortized per firefly) | **~80–150** | R·C cells ÷ N fireflies; each cell does `backgroundAt()` + `setBackground()` (3 `to_string` + concat) |

### Whole-system at 60 fps (average ~800 ops/firefly/frame)

| Fireflies (N) | Ops/sec | Single-core note (5600G) |
|---|---|---|
| 1 000 | ~48 M | ~5–10 % |
| 5 000 | ~240 M | ~25–40 % |
| 10 000 | ~480 M | ~50–70 % |
| 20 000 | ~960 M | saturates single core |

### Bottom line

- **Best: ~400 ops/firefly/frame**
- **Average: ~800 ops/firefly/frame**
- **Worst: ~1,800 ops/firefly/frame**