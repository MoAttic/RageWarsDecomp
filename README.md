<p align="center"><a href="https://ko-fi.com/moalawi"><img src="https://img.shields.io/badge/Support%20me%20on%20Ko--fi-f57873?style=for-the-badge&logo=ko-fi&logoColor=white" alt="Support me on Ko-fi"></a></p>

# Turok: Rage Wars decompilation

A matching decompilation of *Turok: Rage Wars* for the Nintendo 64.

> **This repository contains no game content.** You must supply a legally acquired cartridge dump.

<p align="center">
  <a href="https://github.com/MoAttic/MonkeyWars">
    <picture>
      <source media="(prefers-color-scheme: dark)" srcset="docs/Artifacts/monkeywars-restoration-card-dark.png">
      <source media="(prefers-color-scheme: light)" srcset="docs/Artifacts/monkeywars-restoration-card-light.png">
      <img src="docs/Artifacts/monkeywars-restoration-card-light.png" width="340" alt="Restoration: See the restoration project at MoAttic/MonkeyWars">
    </picture>
  </a>
</p>

## Progress

<!-- progress -->
<pre><code>all      [████████████▒▒▒▒▒▒▒░]  60.19% (~99.37%)</code><br><code>us       [████████████▒▒▒▒▒▒▒░]  60.02% (~99.48%)</code><br><code>us-rev1  [████████████▒▒▒▒▒▒▒░]  60.71% (~99.44%)</code><br><code>eu       [████████████▒▒▒▒▒▒▒░]  60.00% (~99.21%)</code><br><code>eu-x     [████████████▒▒▒▒▒▒▒░]  60.03% (~99.23%)</code><br><code>de       [████████████▒▒▒▒▒▒▒░]  60.17% (~99.47%)</code></pre>

<a href="https://itsmo.me/attic/cake-unbake/nrw/"><img src="docs/Artifacts/overview-us-rev1.svg" width="720"></a>

| us (NUS-NRWE-0, North America). First NTSC release (black cartridge). SHA256 `0433043aaba2649bdd1fe717c4020550ac663c0362527aa082490f5977a3e46b` |
|---|
| <pre><code>code      [██████████▒▒▒▒▒▒▒▒▒░]  50.27% (~99.60%)  559,020 of 1,111,972</code><br><code>data      [███████████████████░]  99.72%  272,379 of 273,120</code><br><code>functions [█████████████▒▒▒▒▒▒▒]  65.34% (~100.00%)  2,779 of 4,253</code><br><code>blobs     [███████████████████░]  97.94%  6,598,937 of 6,737,268</code></pre> |

| us-rev1 (NUS-NRWE-1, North America). Revised NTSC release (grey cartridge). SHA256 `5dfbae59e4a3860b740ccbb28f33aad624315e30bfca6d60abd62d12a89e0089` |
|---|
| <pre><code>code      [██████████▒▒▒▒▒▒▒▒▒░]  51.19% (~99.61%)  581,444 of 1,135,684</code><br><code>data      [███████████████████░]  99.27%  143,502 of 144,556</code><br><code>functions [█████████████▒▒▒▒▒▒▒]  66.10% (~100.00%)  2,881 of 4,358</code><br><code>blobs     [███████████████████░]  98.05%  6,709,009 of 6,842,016</code></pre> |

| eu (NUS-NRWP-0, Europe). PAL release. SHA256 `d763cbbe485a5f9e1b7be97d5ac16735087e23d0bb62c05dc844e01b7e1156d1` |
|---|
| <pre><code>code      [██████████▒▒▒▒▒▒▒▒▒░]  50.60% (~99.61%)  565,416 of 1,117,300</code><br><code>data      [███████████████████░]  99.70%  269,399 of 270,204</code><br><code>functions [█████████████▒▒▒▒▒▒▒]  65.39% (~100.00%)  2,784 of 4,257</code><br><code>blobs     [██████████████████░░]  94.49%  6,364,086 of 6,734,672</code></pre> |

| eu-x (NUS-NRWX-0, Europe). PAL multi-language release. SHA256 `511f6c876586bf401faf01a270c67f26fcb7db55ed3f35759c71ab15a29de750` |
|---|
| <pre><code>code      [██████████▒▒▒▒▒▒▒▒▒░]  50.61% (~99.61%)  565,700 of 1,117,668</code><br><code>data      [███████████████████░]  99.61%  199,733 of 200,508</code><br><code>functions [█████████████▒▒▒▒▒▒▒]  65.40% (~100.00%)  2,785 of 4,258</code><br><code>blobs     [██████████████████░░]  94.88%  6,456,146 of 6,803,928</code></pre> |

| de (NUS-NRWD-0, Germany). Censored German release. SHA256 `9dc401252bacb2ad7412ef003f97f28cb225d76b3cc76f430fbc27fa05067ca8` |
|---|
| <pre><code>code      [██████████▒▒▒▒▒▒▒▒▒░]  50.47% (~99.59%)  561,204 of 1,111,812</code><br><code>data      [███████████████████░]  99.74%  270,116 of 270,796</code><br><code>functions [█████████████▒▒▒▒▒▒▒]  65.38% (~100.00%)  2,781 of 4,253</code><br><code>blobs     [███████████████████░]  97.84%  6,594,671 of 6,739,691</code></pre> |
<!-- /progress -->

## License

[CC0 1.0](LICENSE)

## Dependencies

<!-- dependencies -->
- [GCC 2.8.1](https://github.com/pmret/gcc-papermario)
- [abumas](https://github.com/MoAttic/AbuMasN64)
<!-- /dependencies -->

