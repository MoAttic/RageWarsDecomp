# Unbake Rules

Decompilation in `RageWarsDecomp` follows the four standardized CakeUnbake64 stages in order.

## Decompilation stages

1. **Stage 1 Map**: Function map to near 100% while decompiling as we go.
2. **Stage 2 Data**: Data alongside code until data hits 100%.
3. **Stage 3 Blobs**: Blobs alongside code until blobs hit 100%.
4. **Stage 4 Code**: Remaining code to 100%.

## Transitions

- Complete the function map to near 100% during Stage 1 Map before shifting primary focus to Stage 2 Data.
- During Stage 2 Data, decompile data alongside code until data reaches 100%.
- During Stage 3 Blobs, decode and type blobs alongside code until blobs reach 100%.
- During Stage 4 Code, finish all remaining code until code reaches 100%.
- Source audit and anti-cheat rules are enforced by `CakeUnbake64` (`rules.toml` and `docs/audit-rules.md`).
