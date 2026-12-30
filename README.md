<img src="Documentation/assets/banner.svg" alt="Perihelion Kernel — Xiaomi Redmi K20 Pro / Mi 9T Pro" width="100%"/>

<p align="center">
  <a href="https://github.com/Xeno761/perihelion_kernel_xiaomi_raphael/releases/latest"><img src="https://img.shields.io/github/v/release/Xeno761/perihelion_kernel_xiaomi_raphael?label=Release&color=D9A441&labelColor=0C0F14&style=flat-square" alt="Latest release"/></a>
  <a href="https://github.com/Xeno761/perihelion_kernel_xiaomi_raphael/releases"><img src="https://img.shields.io/github/downloads/Xeno761/perihelion_kernel_xiaomi_raphael/total?label=Downloads&color=343B48&labelColor=0C0F14&style=flat-square" alt="Total downloads"/></a>
  <img src="https://img.shields.io/badge/Kernel-4.14.357--ELTS-343B48?labelColor=0C0F14&style=flat-square" alt="Linux 4.14.357 ELTS"/>
  <img src="https://img.shields.io/badge/SoC-SM8150-343B48?labelColor=0C0F14&style=flat-square" alt="SM8150"/>
  <img src="https://img.shields.io/badge/License-GPL--2.0-343B48?labelColor=0C0F14&style=flat-square" alt="GPL-2.0"/>
  <a href="https://buymeacoffee.com/Xeno2OP"><img src="https://img.shields.io/badge/Buy_Me_a_Coffee-FFDD00?logo=buymeacoffee&logoColor=0C0F14&style=flat-square" alt="Buy Me a Coffee"/></a>
</p>

<p align="center">
  Custom Linux 4.14 kernel for the <b>Redmi K20 Pro / Mi 9T Pro</b> (<code>raphael</code> / <code>raphaelin</code>).
</p>

<br/>

### Highlights
- **File sharing & storage** — SMB & NFS (Samsung Storage Share), ISO/UDF, large NTFS, UTF-8 USB/SD
- **Accessories & USB** — Logitech receivers, accessory battery levels, USB/IP, serial/Ethernet & virtual audio
- **Standby & charging** — better deep sleep, wakelock cleanup, PD+PPS & warm charging fixes
- **Display & touch** — 60–90 Hz, KCAL, DC dimming, DT2W, fingerprint gesture fix
- **Performance** — faster LZ4, ZRAM recompression, smoother CPU/GPU scaling, Adrenoboost, Re:Kernel

<br/>

### Install

Back up `boot.img` and `dtbo.img`, flash the matching ZIP from [Releases](https://github.com/Xeno761/perihelion_kernel_xiaomi_raphael/releases), and reboot.

- **dynamic** — Android 14–17+ dynamic-partition ROMs
- **legacy** — older non-dynamic ROMs
- **root / noroot** — with or without built-in root

<br/>

### Info

| | |
| :--- | :--- |
| **Devices** | `raphael` / `raphaelin` (`SM8150`) |
| **Kernel** | Linux `4.14.357` OpenELA ELTS |
| **Compiler** | Clang 21 + ThinLTO |

<br/>

[v3.4 Notes](Documentation/releases/release-v3.4.md) · [v3.3 Notes](Documentation/releases/release-v3.3.md) · [Features](Documentation/features.md) · [Flashing](Documentation/flashing.md) · [Build](Documentation/build.md) · [Changelog](CHANGELOG.md)

---

☕ Maintaining these builds takes time and late nights — if Perihelion helped you out, you can [buy me a coffee](https://buymeacoffee.com/Xeno2OP). Totally optional, always appreciated.
