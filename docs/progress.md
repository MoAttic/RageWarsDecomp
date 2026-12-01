# What the progress figures count

The aggregate line reports exact ROM accounting across the five versions. The code, data and function rows report
matching coverage, including handwritten assembly. C source coverage is a separate measure. This tree also
uses inline assembly and extracts raw binary regions from the supplied dumps.

After building the five matching ROMs, use `python3 tools/check_progress.py --render` to refresh ROM
credit across the README, JSON, five maps, SVG description and digest manifest. The release
check compares the rendered result with the committed files. The renderer uses the committed
source coverage counts and data debt offsets as inputs. Refresh those inputs together when
source ownership changes.

- **ROM line**: matched code, matched data, decoded blobs and the cartridge header, as a share of the 8 MiB ROM. Linker
  fill is credited where the tracked fill record reproduces both ROM slices. Explicit zero fill
  from the GNU map is credited inside linked data debt. The checker excludes fill already
  counted in another class. `(~x%)` includes identified blobs.
  Zero gaps between adjacent loaded sections and exact linker records inside data debt are
  also credited as layout fill. These bytes drop out of the linked data denominator.
- **code / data**: bytes of the text and data sections that a source compiles to exactly. Hand-written SDK assembly
  (`.s`, 44 to 45 functions per version) is counted as matched.
- **functions**: functions whose bytes match, of all functions in the version.
- **blobs**: non-code ROM content listed in `config/blobs.toml`; decoded rows over all blob bytes. Every row is typed:
  content (audio, graphics, model, world, text), fill, sn-debug, or the stale code and data an older link left behind
  (stale-code, stale-data). The report counts exact, fuzzy and untyped blob rows. The aggregate line reports bytes
  outside the classified regions separately as unknown.

## Standalone assembly inventory

The assembly function count in `progress.json` counts exact function rows credited to assembly. At the purge base
`49455eea`, the linked assembly had 46 routine labels for Germany and 47 for each other version. The German
debugger omits `Libgultra_DispatchExceptionVectors`. The progress report credits 44 functions for Germany and
45 for each other version.

The linked extents include the exception handlers, boot entry, and RNC decoder's private register
convention. The queue helpers and debugger installer also have ordinary C equivalents. Prior GCC 2.8.1 SN64
trials emitted different instructions for those routines. Their original assembly continues to supply the linked code.
