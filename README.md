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
<pre><code>all      [█▒▒░░░░░░░░░░░░░░░░░]   8.41% (~15.83%)  3,531,070 of 41,943,040 bytes</code><br><code>us       [█▒▒░░░░░░░░░░░░░░░░░]   8.27% (~15.68%)  693,751 of 8,388,608 bytes</code><br><code>us-rev1  [█▒░░░░░░░░░░░░░░░░░░]   7.35% (~14.78%)  617,027 of 8,388,608 bytes</code><br><code>eu       [█▒▒░░░░░░░░░░░░░░░░░]   9.10% (~16.52%)  763,815 of 8,388,608 bytes</code><br><code>eu-x     [█▒▒░░░░░░░░░░░░░░░░░]   8.27% (~15.70%)  694,273 of 8,388,608 bytes</code><br><code>de       [█▒▒░░░░░░░░░░░░░░░░░]   9.08% (~16.46%)  762,204 of 8,388,608 bytes</code></pre>

<a href="https://itsmo.me/attic/cake-unbake/nrw/"><img src="docs/Artifacts/overview-us-rev1.svg" width="720"></a>

| us (NUS-NRWE-0, North America). First NTSC release (black cartridge). SHA256 `0433043aaba2649bdd1fe717c4020550ac663c0362527aa082490f5977a3e46b` |
|---|
| <pre><code>code      [████████▒▒▒▒▒▒▒▒▒▒▒░]  43.68% (~99.60%)  485,812 of 1,111,972</code><br><code>data      [██████████████░░░░░░]  74.63%  203,843 of 273,120</code><br><code>functions [███████████▒▒▒▒▒▒▒▒▒]  58.99% (~100.00%)  2,509 of 4,253</code><br><code>blobs     [░░░░░░░░░░░░░░░░░░░░]   0.00%  0 of 6,999,420</code></pre> |

| us-rev1 (NUS-NRWE-1, North America). Revised NTSC release (grey cartridge). SHA256 `5dfbae59e4a3860b740ccbb28f33aad624315e30bfca6d60abd62d12a89e0089` |
|---|
| <pre><code>code      [████████▒▒▒▒▒▒▒▒▒▒▒░]  44.76% (~99.61%)  508,444 of 1,135,684</code><br><code>data      [███████████████████░]  98.99%  104,487 of 105,552</code><br><code>functions [███████████▒▒▒▒▒▒▒▒▒]  59.86% (~100.00%)  2,609 of 4,358</code><br><code>blobs     [░░░░░░░░░░░░░░░░░░░░]   0.00%  0 of 7,143,276</code></pre> |

| eu (NUS-NRWP-0, Europe). PAL release. SHA256 `d763cbbe485a5f9e1b7be97d5ac16735087e23d0bb62c05dc844e01b7e1156d1` |
|---|
| <pre><code>code      [████████▒▒▒▒▒▒▒▒▒▒▒░]  43.88% (~99.61%)  490,320 of 1,117,300</code><br><code>data      [███████████████████░]  99.70%  269,399 of 270,204</code><br><code>functions [███████████▒▒▒▒▒▒▒▒▒]  59.05% (~100.00%)  2,514 of 4,257</code><br><code>blobs     [░░░░░░░░░░░░░░░░░░░░]   0.00%  0 of 6,997,008</code></pre> |

| eu-x (NUS-NRWX-0, Europe). PAL multi-language release. SHA256 `511f6c876586bf401faf01a270c67f26fcb7db55ed3f35759c71ab15a29de750` |
|---|
| <pre><code>code      [████████▒▒▒▒▒▒▒▒▒▒▒░]  43.88% (~99.61%)  490,444 of 1,117,668</code><br><code>data      [███████████████████░]  99.61%  199,733 of 200,508</code><br><code>functions [███████████▒▒▒▒▒▒▒▒▒]  59.01% (~100.00%)  2,513 of 4,258</code><br><code>blobs     [░░░░░░░░░░░░░░░░░░░░]   0.00%  0 of 7,066,336</code></pre> |

| de (NUS-NRWD-0, Germany). Censored German release. SHA256 `9dc401252bacb2ad7412ef003f97f28cb225d76b3cc76f430fbc27fa05067ca8` |
|---|
| <pre><code>code      [████████▒▒▒▒▒▒▒▒▒▒▒░]  43.89% (~99.59%)  487,992 of 1,111,812</code><br><code>data      [███████████████████░]  99.74%  270,116 of 270,796</code><br><code>functions [███████████▒▒▒▒▒▒▒▒▒]  58.99% (~100.00%)  2,509 of 4,253</code><br><code>blobs     [░░░░░░░░░░░░░░░░░░░░]   0.00%  0 of 7,001,904</code></pre> |
<!-- /progress -->

## License

[CC0 1.0](LICENSE)

## Dependencies

<!-- dependencies -->
- [GCC 2.8.1](https://github.com/pmret/gcc-papermario)
- [abumas](https://github.com/MoAttic/AbuMasN64)
<!-- /dependencies -->

