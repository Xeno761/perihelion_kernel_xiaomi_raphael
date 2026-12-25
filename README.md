<img src="Documentation/assets/banner.svg" alt="Perihelion Kernel — Xiaomi Redmi K20 Pro / Mi 9T Pro (raphael)" width="100%"/>

<p align="center">
  <a href="https://github.com/Xeno761/perihelion_kernel_xiaomi_raphael/releases/latest"><img src="https://img.shields.io/github/v/release/Xeno761/perihelion_kernel_xiaomi_raphael?label=Release&color=D9A441&labelColor=0C0F14&style=flat-square" alt="Latest release"/></a>
  <a href="https://github.com/Xeno761/perihelion_kernel_xiaomi_raphael/releases"><img src="https://img.shields.io/github/downloads/Xeno761/perihelion_kernel_xiaomi_raphael/total?label=Downloads&color=343B48&labelColor=0C0F14&style=flat-square" alt="Total downloads"/></a>
  <img src="https://img.shields.io/badge/Kernel-4.14.357--ELTS-343B48?labelColor=0C0F14&style=flat-square" alt="Linux 4.14.357 ELTS"/>
  <img src="https://img.shields.io/badge/SoC-SM8150-343B48?labelColor=0C0F14&style=flat-square" alt="SM8150"/>
  <img src="https://img.shields.io/badge/License-GPL--2.0-343B48?labelColor=0C0F14&style=flat-square" alt="GPL-2.0"/>
</p>

<p align="center">
  Longevity-focused Linux 4.14 OpenELA ELTS kernel for the <b>Xiaomi Redmi K20 Pro / Mi 9T Pro</b> (<code>raphael</code> / <code>raphaelin</code>).<br/>
  <a href="https://github.com/Xeno761/perihelion_kernel_xiaomi_raphael/releases/latest">Download</a> · <a href="#which-file-should-i-download">Variants</a> · <a href="#installation">Install</a> · <a href="#features">Features</a> · <a href="#faq">FAQ</a> · <a href="#building-from-source">Build</a>
</p>

---

## Overview

**Perihelion Kernel** is a longevity-focused Linux `4.14.357` (OpenELA ELTS) custom kernel for the **Xiaomi Redmi K20 Pro / Mi 9T Pro / K20 Pro Premium Edition**, built on [Zundamon-Evo](https://github.com/HeliumStudio-Dev/kernel_xiaomi_raphael) and modernized with selective upstream Linux (`4.19`–`7.x`), CAF/SM8150, and community backports.

It is designed for daily-driver reliability—smooth display and touch response, cool thermals, strong overnight standby, fast charging, and modern Android, USB, container, and Windows emulation support.

| Component | Details |
| --- | --- |
| Target Devices | Redmi K20 Pro / Mi 9T Pro / K20 Pro Premium Edition (`raphael` / `raphaelin`) |
| SoC & Architecture | Qualcomm Snapdragon 855 / 855+ (`SM8150`, ARM64 `aarch64`) |
| Supported Hardware | `6 GB / 8 GB / 12 GB` RAM; CN / Global / India SKUs; NFC & non-NFC |
| Kernel Base | Linux `4.14.357` OpenELA ELTS (`-Perihelion-v3.3-elts`) |
| Toolchain | LLVM / Clang 21 + `ld.lld` ThinLTO (`-mtune=cortex-a76`) |
| Package Format | AnyKernel3 flashable `.zip` (`Image.gz-dtb` + `dtbo.img`; keeps ROM ramdisk intact) |

> [!NOTE]
> Perihelion includes **no baseband guard** and supports all `raphael` / `raphaelin` RAM capacities, regional SKUs, and NFC variants in a single build per variant.

---

## Which File Should I Download?

Download the matching `.zip` from the [**Latest Release**](https://github.com/Xeno761/perihelion_kernel_xiaomi_raphael/releases/latest) based on **two simple choices**:

### 1. Partition Layout (`dynamic` vs `legacy`)
- **`dynamic`** — For **Android 17** ROMs using **Retrofit Dynamic Partitions** (`super` partition). *(Targeted for Android 17; untested on older Android versions.)*
- **`legacy`** — For classic **non-dynamic partition** ROMs (`system` / `vendor` / `cust`), including older Android & MIUI builds (includes the Android 12 `netd` / eBPF compatibility fix).

### 2. Root Preference (`root` vs `noroot`)
- **`root`** — Includes unified **KernelSU / BakaSU / FinaSU** multi-manager root support, **SUSFS**, and **NoMount**.
- **`noroot`** — Completely **root-free** build with KernelSU, SUSFS, and NoMount stripped out at compile time.

| Release Zip | Partition Layout | Root Included | Recommended For |
| --- | --- | --- | --- |
| `Perihelion-v3.3-elts-dynamic-root-*.zip` | Dynamic (`super`) | Yes | Android 17 dynamic ROMs with KernelSU |
| `Perihelion-v3.3-elts-dynamic-noroot-*.zip` | Dynamic (`super`) | No | Android 17 dynamic ROMs without root |
| `Perihelion-v3.3-elts-legacy-root-*.zip` | Legacy (`system` / `vendor` / `cust`) | Yes | Classic non-dynamic ROMs with KernelSU |
| `Perihelion-v3.3-elts-legacy-noroot-*.zip` | Legacy (`system` / `vendor` / `cust`) | No | Classic non-dynamic ROMs without root |

---

## Installation

> [!WARNING]
> Your bootloader must be unlocked, and you should use a custom recovery (TWRP / OrangeFox) that matches your ROM's partition layout (`dynamic` or `legacy`). Always back up your stock `Boot` and `DTBO` partitions before flashing.

### Flashing Steps
1. Reboot into your custom recovery (**TWRP** / **OrangeFox**).
2. **(Recommended)** Create a backup of **Boot** and **DTBO**.
3. Select **Install** and flash your chosen `Perihelion-v3.3-elts-*.zip` *(AnyKernel3 updates `boot` and `dtbo` cleanly while leaving your ROM's ramdisk untouched)*.
4. **Reboot System** — no data wipe or Magisk re-flash is required unless switching root setups.

### Rollback
If anything goes wrong or you want to return to your ROM's original kernel:
1. Reboot into custom recovery.
2. Restore your **Boot** and **DTBO** backup (or dirty-flash your ROM's `boot.img` and `dtbo.img`).
3. Reboot.

---

## Features

### 1. Display, Touch & Fingerprint (`ea8076` OLED)
- **60 / 69 / 75 / 81 / 90 Hz Refresh Rates:** Restores full multi-Hz OLED panel timings.
- **Anti-Green-Tint High-Hz Calibration:** Tuned default KCAL color calibration for `69 / 75 / 81 / 90 Hz` (keeping `60 Hz` stock-neutral) and refreshes colors cleanly during seamless refresh-rate switches.
- **DC Dimming & FOD Fixes:** Fixes Xiaomi DC dimming backlight freeze bugs, preserves High Brightness Mode (HBM) smoothly during fingerprint unlock, and improves Double-Tap-to-Wake (DT2W) reliability when AOD or FOD is active.

### 2. Battery, Charging & Deep Sleep
- **Hardware Bypass Charging:** Supports hardware-level bypass charging with an automatic **10% battery safety floor**, plus **battery health (SOH)** reporting.
- **Fast Charging Stability:** Supports **9V USB-PD** and fixes **Samsung 25W / 45W PD+PPS** charger connect/disconnect loops.
- **Standby & Power Efficiency:** Throttles redundant `s2idle` wakeups, cleanly aborts suspend on incoming wakeup interrupts, improves idle timekeeping handoff, and uses a balanced **300 Hz** kernel tick.

### 3. Gaming, Adreno GPU & Windows Emulation
- **Mainline `/dev/ntsync`:** Built-in NT synchronization driver (with 64-object waits) for smoother Windows game emulation in **Wine / Proton / Winlator / Box64**.
- **Higher Memory Map Limit:** Raises default `vm.max_map_count` (`262144`) out of the box for heavy emulators and desktop translation layers.
- **Modern Graphics Sync:** Backports explicit **DMA-BUF sync file** export/import ioctls for **Vulkan / Mesa Turnip** pipelines, paired with Adreno KGSL workqueue and IRQ tuning.
- **Controllers & External Drives:** Plug-and-play support for **Sony DualSense & DualSense Edge**, **Xbox One / Elite 2 / Series S|X** controllers, and **USB UASP** high-speed external SSDs.

### 4. USB Webcam Support
- **DeviceAsWebcam:** Full Android USB webcam gadget support (`f_uvc` / `uvc_configfs` with `function_name`, composite interface normalization, and stable ISOC streaming) so your phone can act as a USB webcam.
- **External USB Webcams:** Built-in USB Video Class (**UVC**) host support for external webcams over OTG.

### 5. Memory, Storage & Hardware Encryption
- **Modern Memory Management:** Enables **MGLRU**, **ZRAM** multi-compressor support, proactive cgroup v2 `memory.reclaim` (`swappiness=`), `MADV_POPULATE_READ` / `MADV_POPULATE_WRITE`, and per-cgroup **PSI** (`memory.pressure` / `cpu.pressure` / `io.pressure`).
- **Hardware-Accelerated Crypto:** Enables **ARMv8 Crypto Extensions** (`AES`, `SHA1/2/512`, `GHASH`, `CRC32`) and **ChaCha20-NEON** for faster encryption, storage checks, and VPN throughput.
- **Broad Filesystem Support:** Native support for **EROFS**, **F2FS** (LZ4/LZ4HC/ZSTD compression), **EXT4**, **OverlayFS**, **FUSE**, **NTFS3**, **exFAT**, **Btrfs**, **SquashFS**, **CIFS/SMB3.1.1**, **NFS v3/v4**, and legacy `sdcardfs`.

### 6. Networking, Security & Containers
- **Fast Networking:** TCP **BBRv3** congestion control with **CAKE / FQ** queue disciplines and tuned socket buffer ceilings.
- **Android Platform & App Compatibility:** Modern eBPF networking, Binder extended error reporting, complete `memfd_create` execution sealing (`F_SEAL_EXEC` / `MFD_NOEXEC_SEAL`), and modern mount APIs.
- **Docker & DroidSpaces Ready:** Full Linux namespaces, cgroup v2 controllers, SysV/POSIX IPC, binfmt, WireGuard, bridge netfilter, and `nftables` NAT/masquerading.
- **Hardening:** SLAB freelist hardening, speculation mitigations, and strict SELinux enforcement.

---

## FAQ

- **Will flashing Perihelion wipe my data?**  
  No. Flashing the AnyKernel3 zip only updates `boot` and `dtbo`; your apps, data, and ROM ramdisk stay intact.
- **Which variant should I choose if I want zero root traces?**  
  Pick a **`noroot`** zip (`dynamic-noroot` or `legacy-noroot`). All KernelSU, SUSFS, and NoMount code and symbols are completely excluded at compile time.
- **Can I switch between `root` and `noroot` later?**  
  Yes. Simply flash the `root` or `noroot` zip for your matching partition layout (`dynamic` or `legacy`) in recovery and reboot.
- **Do I need a specific firmware or baseband version?**  
  No baseband check is enforced—Perihelion works across China, Global, and India (`raphaelin`) variants.

---

## Building from Source

### Branches & Defconfigs

| Branch | Defconfig | Partition Layout | Root |
| --- | --- | --- | --- |
| `perihelion-main` | `raphael_defconfig` | Dynamic (`super`, Android 17 target) | Yes |
| `perihelion-main` | `raphael_noroot_defconfig` | Dynamic (`super`, Android 17 target) | No |
| `perihelion-legacy` | `raphael_defconfig` | Legacy (`system` / `vendor` / `cust`) | Yes |
| `perihelion-legacy` | `raphael_noroot_defconfig` | Legacy (`system` / `vendor` / `cust`) | No |

### Build Commands

Requires **LLVM/Clang + `lld`** (`LLVM=1 LLVM_IAS=1`) and standard ARM64 binutils:

```bash
export ARCH=arm64
export SUBARCH=arm64
make O=out raphael_defconfig
make -j$(nproc) O=out \
  CC=clang LLVM=1 LLVM_IAS=1 \
  CROSS_COMPILE=aarch64-linux-gnu- \
  CROSS_COMPILE_ARM32=arm-linux-gnueabi-
```

For a root-free build, replace `raphael_defconfig` with `raphael_noroot_defconfig`.

---

## Credits

- [HeliumStudio / Zundamon-Evo](https://github.com/HeliumStudio-Dev/kernel_xiaomi_raphael) — Base SM8150 / `raphael` kernel tree
- [OpenELA](https://github.com/openela/kernel-lts) & Linux Stable — `4.14` ELTS maintenance & upstream backports
- [BakaSU](https://github.com/Xeno761/BakaSU) / KernelSU / FinaSU / [SUSFS](https://gitlab.com/simonpunk/susfs4ksu) / NoMount
- [DroidSpaces](https://github.com/Droidspaces/droidspaces-backports), [Sultan Alsawaf](https://github.com/kerneltoast/android_kernel_google_floral), David Hildenbrand (`MADV_POPULATE`), Elizabeth Figura (`ntsync`), Jason Ekstrand (`dma-buf` sync file), Evolution X, Paragon NTFS3, and [osm0sis](https://github.com/osm0sis/AnyKernel3) (`AnyKernel3`)

---

## Disclaimer

```text
Your warranty is void. You are responsible for flashing custom software on your device.
Always keep a backup of your stock Boot and DTBO partitions before making modifications.
```
