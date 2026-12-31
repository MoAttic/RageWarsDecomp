# Turok: Rage Wars decompilation

A matching decompilation of *Turok: Rage Wars* for the Nintendo 64.

> **This repository contains no game content.** You must supply a legally acquired cartridge dump.

<p align="center">
  <a href="https://itsmo.me/support">
    <picture>
      <source media="(prefers-color-scheme: dark)" srcset="docs/Artifacts/support-colophon-dark.svg">
      <source media="(prefers-color-scheme: light)" srcset="docs/Artifacts/support-colophon-light.svg">
      <img src="docs/Artifacts/support-colophon-light.svg" width="340" alt="support this project">
    </picture>
  </a>
  <br>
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
<pre><code>all      [████████████▒▒▒▒▒▒▒░]  60.44% (~99.97%)</code><br><code>us       [████████████▒▒▒▒▒▒▒░]  60.26% (~99.98%)</code><br><code>us-rev1  [████████████▒▒▒▒▒▒▒░]  61.01% (~99.99%)</code><br><code>eu       [████████████▒▒▒▒▒▒▒░]  60.24% (~99.95%)</code><br><code>eu-x     [████████████▒▒▒▒▒▒▒░]  60.26% (~99.95%)</code><br><code>de       [████████████▒▒▒▒▒▒▒░]  60.43% (~99.99%)</code></pre>

<a href="https://itsmo.me/attic/cake-unbake/nrw/"><img src="docs/Artifacts/overview-us-rev1.svg" width="720"></a>

| us (NUS-NRWE-0, North America). First NTSC release (black cartridge). SHA256 `0433043aaba2649bdd1fe717c4020550ac663c0362527aa082490f5977a3e46b` |
|---|
| <pre><code>code      [██████████▒▒▒▒▒▒▒▒▒░]  50.34% (~99.99%)  557,660 of 1,107,648</code><br><code>data      [███████████████████░]  99.99%  274,423 of 274,427</code><br><code>functions [█████████████▒▒▒▒▒▒▒]  65.24% (~100.00%)  2,775 of 4,253</code><br><code>blobs     [███████████████████░]  99.85%  6,599,192 of 6,608,988</code><br><code>linking   [░░░░░░░░░░░░░░░░░░░░]   4.73%  397,545 of 8,388,608</code></pre> |

| us-rev1 (NUS-NRWE-1, North America). Revised NTSC release (grey cartridge). SHA256 `5dfbae59e4a3860b740ccbb28f33aad624315e30bfca6d60abd62d12a89e0089` |
|---|
| <pre><code>code      [██████████▒▒▒▒▒▒▒▒▒░]  51.27% (~99.99%)  580,084 of 1,131,352</code><br><code>data      [███████████████████░]  99.98%  145,650 of 145,670</code><br><code>functions [█████████████▒▒▒▒▒▒▒]  66.01% (~100.00%)  2,877 of 4,358</code><br><code>blobs     [███████████████████░]  99.92%  6,709,009 of 6,713,736</code><br><code>linking   [░░░░░░░░░░░░░░░░░░░░]   4.74%  397,850 of 8,388,608</code></pre> |

| eu (NUS-NRWP-0, Europe). PAL release. SHA256 `d763cbbe485a5f9e1b7be97d5ac16735087e23d0bb62c05dc844e01b7e1156d1` |
|---|
| <pre><code>code      [██████████▒▒▒▒▒▒▒▒▒░]  50.67% (~99.99%)  564,056 of 1,113,036</code><br><code>data      [███████████████████░]  99.99%  271,395 of 271,399</code><br><code>functions [█████████████▒▒▒▒▒▒▒]  65.30% (~100.00%)  2,780 of 4,257</code><br><code>blobs     [███████████████████░]  96.33% (~99.44%)  6,364,086 of 6,606,416</code><br><code>linking   [░░░░░░░░░░░░░░░░░░░░]   4.74%  397,757 of 8,388,608</code></pre> |

| eu-x (NUS-NRWX-0, Europe). PAL multi-language release. SHA256 `511f6c876586bf401faf01a270c67f26fcb7db55ed3f35759c71ab15a29de750` |
|---|
| <pre><code>code      [██████████▒▒▒▒▒▒▒▒▒░]  50.68% (~99.99%)  564,340 of 1,113,444</code><br><code>data      [███████████████████░]  99.99%  201,729 of 201,733</code><br><code>functions [█████████████▒▒▒▒▒▒▒]  65.31% (~100.00%)  2,781 of 4,258</code><br><code>blobs     [███████████████████░]  96.41% (~99.48%)  6,456,146 of 6,696,456</code><br><code>linking   [░░░░░░░░░░░░░░░░░░░░]   4.49%  376,975 of 8,388,608</code></pre> |

| de (NUS-NRWD-0, Germany). Censored German release. SHA256 `9dc401252bacb2ad7412ef003f97f28cb225d76b3cc76f430fbc27fa05067ca8` |
|---|
| <pre><code>code      [██████████▒▒▒▒▒▒▒▒▒░]  50.55% (~99.99%)  559,844 of 1,107,352</code><br><code>data      [███████████████████░]  99.99%  272,224 of 272,228</code><br><code>functions [█████████████▒▒▒▒▒▒▒]  65.29% (~100.00%)  2,777 of 4,253</code><br><code>blobs     [███████████████████░]  99.91%  6,597,143 of 6,602,850</code><br><code>linking   [░░░░░░░░░░░░░░░░░░░░]   4.84%  406,178 of 8,388,608</code></pre> |
<!-- /progress -->

## License

[CC0 1.0](LICENSE)

## Dependencies

<!-- dependencies -->
- [GCC 2.8.1](https://github.com/pmret/gcc-papermario)
- [abumas](https://github.com/MoAttic/AbuMasN64)
<!-- /dependencies -->

