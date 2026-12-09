# Turok: Rage Wars decompilation

A matching decompilation of *Turok: Rage Wars* for the Nintendo 64.

> **This repository contains no game content.** You must supply a legally acquired cartridge dump.

## Progress

<!-- progress -->
<pre><code>all      [███████████████████░]  99.99%  41,940,645 of 41,943,040 bytes, linker fill 452 bytes</code><br><code>de       [███████████████████░]  99.99%  8,388,297 of 8,388,608 bytes, linker fill 184 bytes</code><br><code>eu       [███████████████████░]  99.99%  8,388,402 of 8,388,608 bytes, linker fill 80 bytes</code><br><code>eu-x     [███████████████████░]  99.98% (~99.99%)  8,387,694 of 8,388,608 bytes, linker fill 44 bytes</code><br><code>us       [███████████████████░]  99.99%  8,388,440 of 8,388,608 bytes, linker fill 72 bytes</code><br><code>us-rev1  [███████████████████░]  99.99%  8,387,812 of 8,388,608 bytes, linker fill 72 bytes</code></pre>

<a href="https://itsmo.me/attic/cake-unbake/nrw/"><img src="Docs/overview-us-rev1.svg" width="720"></a>

| de (NUS-NRWD-0, Germany). Censored German release. SHA256 `9dc401252bacb2ad7412ef003f97f28cb225d76b3cc76f430fbc27fa05067ca8` |
|---|
| <pre><code>code      [████████████████████]  100.00%  1,109,496 of 1,109,496</code><br><code>data      [███████████████████░]  99.99%  254,421 of 254,437, linker fill 527 bytes</code><br><code>functions [████████████████████]  100.00%  4,250 of 4,250</code><br><code>blobs     [████████████████████]  100.00%  6,987,676 of 6,987,676</code></pre> |

| eu (NUS-NRWP-0, Europe). PAL release. SHA256 `d763cbbe485a5f9e1b7be97d5ac16735087e23d0bb62c05dc844e01b7e1156d1` |
|---|
| <pre><code>code      [████████████████████]  100.00%  1,114,888 of 1,114,888</code><br><code>data      [████████████████████]  100.00%  346,730 of 346,730, linker fill 486 bytes</code><br><code>functions [████████████████████]  100.00%  4,254 of 4,254</code><br><code>blobs     [███████████████████▒]  99.99% (~100.00%)  6,906,190 of 6,906,232</code></pre> |

| eu-x (NUS-NRWX-0, Europe). PAL multi-language release. SHA256 `511f6c876586bf401faf01a270c67f26fcb7db55ed3f35759c71ab15a29de750` |
|---|
| <pre><code>code      [████████████████████]  100.00%  1,115,600 of 1,115,600</code><br><code>data      [███████████████████░]  99.99%  251,403 of 251,419, linker fill 557 bytes</code><br><code>functions [████████████████████]  100.00%  4,256 of 4,256</code><br><code>blobs     [███████████████████▒]  99.98% (~100.00%)  7,000,018 of 7,000,796</code></pre> |

| us (NUS-NRWE-0, North America). First NTSC release (black cartridge). SHA256 `0433043aaba2649bdd1fe717c4020550ac663c0362527aa082490f5977a3e46b` |
|---|
| <pre><code>code      [████████████████████]  100.00%  1,178,308 of 1,178,308</code><br><code>data      [███████████████████░]  99.99%  190,019 of 190,027, linker fill 497 bytes</code><br><code>functions [████████████████████]  100.00%  4,337 of 4,337</code><br><code>blobs     [████████████████████]  100.00%  6,999,512 of 6,999,512</code></pre> |

| us-rev1 (NUS-NRWE-1, North America). Revised NTSC release (grey cartridge). SHA256 `5dfbae59e4a3860b740ccbb28f33aad624315e30bfca6d60abd62d12a89e0089` |
|---|
| <pre><code>code      [████████████████████]  100.00%  1,133,540 of 1,133,540</code><br><code>data      [███████████████████░]  99.99%  234,909 of 234,913, linker fill 1,751 bytes</code><br><code>functions [████████████████████]  100.00%  4,355 of 4,355</code><br><code>blobs     [████████████████████]  100.00%  6,998,140 of 6,998,140</code></pre> |
<!-- /progress -->

## Development & Contributions

Contributions and corrections are welcome. Run `make check` before opening a pull request.

For detailed instructions please see [CONTRIBUTING.md](CONTRIBUTING.md).

## License

[CC0 1.0](LICENSE)

## Dependencies

<!-- dependencies -->
- [GCC 2.8.1](https://github.com/pmret/gcc-papermario)
- [abumas](https://github.com/AbuN64/mas-n64)
<!-- /dependencies -->

