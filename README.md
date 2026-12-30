<img src="Documentation/assets/banner.svg" alt="Perihelion Kernel — Xiaomi Redmi K20 Pro / Mi 9T Pro (raphael)" width="100%"/>

<p align="center">
  <a href="https://github.com/Xeno761/perihelion_kernel_xiaomi_raphael/releases/latest"><img src="https://img.shields.io/github/v/release/Xeno761/perihelion_kernel_xiaomi_raphael?label=Release&color=D9A441&labelColor=0C0F14&style=flat-square" alt="Latest release"/></a>
  <a href="https://github.com/Xeno761/perihelion_kernel_xiaomi_raphael/releases"><img src="https://img.shields.io/github/downloads/Xeno761/perihelion_kernel_xiaomi_raphael/total?label=Downloads&color=343B48&labelColor=0C0F14&style=flat-square" alt="Total downloads"/></a>
  <img src="https://img.shields.io/badge/Kernel-4.14.357--ELTS-343B48?labelColor=0C0F14&style=flat-square" alt="Linux 4.14.357 ELTS"/>
  <img src="https://img.shields.io/badge/SoC-SM8150-343B48?labelColor=0C0F14&style=flat-square" alt="SM8150"/>
  <img src="https://img.shields.io/badge/License-GPL--2.0-343B48?labelColor=0C0F14&style=flat-square" alt="GPL-2.0"/>
</p>

<p align="center">
  Custom Linux 4.14 kernel for the <b>Redmi K20 Pro / Mi 9T Pro</b> (<code>raphael</code> / <code>raphaelin</code>).<br/>
  Built on Zundamon-Evo with fixes for charging, standby, file sharing, touch, and daily stability.
</p>

<br/>

### What changed

| Area | Summary |
| :--- | :--- |
| **File Sharing & USB** | Added modern SMB and NFS file sharing (including Samsung Storage Share), disc image and large NTFS drive support, proper international file names on USB/SD cards, USB/IP, USB serial/Ethernet adapters, virtual USB audio, and Logitech wireless receiver + accessory battery support. |
| **Sleep & Charging** | Fixed network shares keeping the phone from sleeping, cleaned up stale wakelocks, and fixed warm fast-charging and PD+PPS connect/disconnect loops. |
| **Storage & Touch** | Fixed read errors on compressed system partitions, fixed accidental fingerprint gesture triggers on the touchscreen, and kept 60/69/75/81/90 Hz, KCAL, DC dimming, and DT2W working. |
| **Performance & Memory** | Faster LZ4 decompression, smarter ZRAM recompression and background memory cleanup, smoother CPU/GPU ramp-up, and optional Adrenoboost and wakelock blocker controls. |
| **Background Apps & Root** | Added support for background app freezing managers (Re:Kernel) without conflicting with fingerprint or ROM services. Comes in both rooted and unrooted builds. |

<br/>

### Install

Back up your current `boot.img` and `dtbo.img` before flashing.

1. Pick the matching ZIP from [Releases](https://github.com/Xeno761/perihelion_kernel_xiaomi_raphael/releases):
   - **dynamic** for Android 14–17+ dynamic-partition ROMs, or **legacy** for older non-dynamic ROMs
   - **root** if you want built-in root, or **noroot** if you don't
2. Flash it in OrangeFox or TWRP.
3. Reboot.

To go back, restore your backed-up `boot.img` and `dtbo.img` in recovery or via `fastboot`.

<br/>

### Compatibility

| | |
| :--- | :--- |
| **Devices** | Redmi K20 Pro / Mi 9T Pro / Premium Edition (`raphael` / `raphaelin`) |
| **Hardware** | `SM8150` (SD855 / SD855+) · `6 / 8 / 12 GB` RAM · Global / CN / India |
| **Kernel** | Linux `4.14.357` OpenELA ELTS |
| **Toolchain** | LLVM / Clang 21 + ThinLTO |

<br/>

### Documentation

- **[v3.4 Release Notes](Documentation/releases/release-v3.4.md)** — what changed, downloads, and rollback.
- **[v3.3 Release Notes](Documentation/releases/release-v3.3.md)** — previous release.
- **[Features & Tunables](Documentation/features.md)** — technical breakdown and sysfs paths.
- **[Flashing Guide](Documentation/flashing.md)** — dynamic vs legacy and recovery notes.
- **[Build Guide](Documentation/build.md)** — branches and build setup.
- **[Changelog](CHANGELOG.md)** — version history.

<br/>

Built on [Zundamon-Evo](https://github.com/HeliumStudio-Dev/kernel_xiaomi_raphael) and [OpenELA Linux 4.14 LTS](https://github.com/openela/kernel-lts). Always keep a backup of your stock `boot.img` and `dtbo.img`.
