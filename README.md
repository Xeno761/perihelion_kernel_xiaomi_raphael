# Perihelion Kernel

A longevity-focused Linux `4.14.357` (OpenELA ELTS) kernel for the **Xiaomi Redmi K20 Pro / Mi 9T Pro / K20 Pro Premium Edition** (`raphael` / `raphaelin`, Snapdragon 855).

Built to keep the device fast, cool, dependable, and compatible with modern Android features, USB accessories, and gaming/emulation workloads.

> **Supported Hardware:** All `raphael` and `raphaelin` models (`6 GB / 8 GB / 12 GB` RAM, China / Global / India SKUs, with or without NFC). No baseband guard.

---

## Which File Should I Download?

Download the matching `.zip` from the [**Releases page**](https://github.com/Xeno761/perihelion_kernel_xiaomi_raphael/releases) based on **two choices**:

### 1. Your ROM's Partition Layout (`dynamic` vs `legacy`)
- **`dynamic`** — For **Android 17** custom ROMs using **Retrofit Dynamic Partitions** (`super` partition). *(Targeted for Android 17; untested on older Android versions.)*
- **`legacy`** — For classic **non-dynamic partition** ROMs (`system` / `vendor` / `cust`), including older Android & MIUI builds (includes Android 12 `netd` networking fix).

### 2. Root Preference (`root` vs `noroot`)
- **`root`** — Includes unified **KernelSU / BakaSU / FinaSU** multi-manager root support, **SUSFS**, and **NoMount**.
- **`noroot`** — Completely **root-free** build with KernelSU, SUSFS, and NoMount stripped out at compile time.

| Release Zip | Partition Layout | Root Included | Best For |
|---|---|---|---|
| `Perihelion-v3.2-elts-dynamic-root-*.zip` | Dynamic (`super`) | Yes | Android 17 dynamic ROMs with KernelSU |
| `Perihelion-v3.2-elts-dynamic-noroot-*.zip` | Dynamic (`super`) | No | Android 17 dynamic ROMs without root |
| `Perihelion-v3.2-elts-legacy-root-*.zip` | Legacy (`system`/`vendor`/`cust`) | Yes | Classic non-dynamic ROMs with KernelSU |
| `Perihelion-v3.2-elts-legacy-noroot-*.zip` | Legacy (`system`/`vendor`/`cust`) | No | Classic non-dynamic ROMs without root |

---

## How to Install (Flash)

1. **Back up** your existing `Boot` and `DTBO` partitions in custom recovery before flashing.
2. Boot into a custom recovery (TWRP / OrangeFox) that matches your ROM's partition layout (`dynamic` or `legacy`).
3. Flash your chosen `Perihelion-v3.2-elts-*.zip` *(flashes `boot` and `dtbo` cleanly while leaving your ROM's ramdisk untouched)*.
4. Reboot and enjoy.

---

## What Perihelion Improves

### Display, Touch & Fingerprint
- Restores **60 / 69 / 75 / 81 / 90 Hz** refresh rate modes on the `ea8076` OLED panel.
- Calibrates high-refresh-rate (`69–90 Hz`) colors to reduce green tint while keeping `60 Hz` neutral, and keeps color calibration updated across seamless refresh-rate switches.
- Fixes Xiaomi DC dimming backlight freeze bugs, preserves fingerprint High Brightness Mode (HBM) on unlock, and improves Double-Tap-to-Wake (DT2W) when AOD / FOD is active.

### Battery, Charging & Standby
- Supports **hardware bypass charging** (with an automatic 10% battery safety floor), **9V USB-PD** fast charging, and **battery health (SOH)** reporting.
- Fixes **Samsung 25W / 45W PD+PPS** charger connect/disconnect loops.
- Improves deep-sleep (`s2idle`) efficiency by throttling redundant wakeups, handling wakeup interrupts cleanly during suspend, and using a balanced `300 Hz` kernel tick.

### Gaming, Emulation & Controllers
- Built-in **`/dev/ntsync`** synchronization driver (with 64-object waits) and a higher default process memory-map ceiling (`262144`) for Windows emulation (**Wine / Proton / Winlator / Box64**).
- Backports explicit **DMA-BUF sync file** import/export for modern **Vulkan / Mesa Turnip** graphics pipelines and tunes Adreno GPU scheduling.
- Plug-and-play support for **Sony DualSense & DualSense Edge**, **Xbox One / Elite 2 / Series S|X** gamepads, and **USB UASP** high-speed external drives.

### USB Webcam
- Supports Android **DeviceAsWebcam** (use your phone as a USB webcam) as well as external **USB UVC webcams** connected via OTG.

### Memory, Storage, Networking & Containers
- Enables **MGLRU** memory management, **ZRAM** multi-compressor support, per-cgroup **PSI** (`memory.pressure` / `cpu.pressure` / `io.pressure`), and proactive `memory.reclaim` (`swappiness=`).
- Enables full **ARMv8 Crypto Extensions** (`AES`, `SHA1/2/512`, `GHASH`, `CRC32`) and **ChaCha20-NEON** for faster storage encryption and VPN throughput.
- Out-of-the-box support for **EROFS**, **F2FS** (LZ4/LZ4HC/ZSTD compression), **EXT4**, **OverlayFS**, **FUSE**, **NTFS3**, **exFAT**, **Btrfs**, **SquashFS**, **CIFS/SMB3.1.1**, **NFS v3/v4**, and legacy `sdcardfs`.
- Upgrades TCP congestion control to **BBRv3** with **CAKE / FQ** scheduling, plus full **Docker / DroidSpaces** container readiness (namespaces, cgroup v2 controllers, WireGuard, nftables), modern `memfd` execution sealing (`F_SEAL_EXEC` / `MFD_NOEXEC_SEAL`), `MADV_POPULATE_READ` / `MADV_POPULATE_WRITE`, and Binder extended error reporting.

---

## Building from Source (For Developers)

### Branches & Defconfigs

| Branch | Defconfig | Partition Target | Root |
|---|---|---|---|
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
- [DroidSpaces](https://github.com/Droidspaces/droidspaces-backports), [Sultan Alsawaf](https://github.com/kerneltoast/android_kernel_google_floral), David Hildenbrand (`MADV_POPULATE`), Elizabeth Figura (`ntsync`), Jason Ekstrand (`dma-buf` sync file), Evolution X, and Paragon NTFS3
