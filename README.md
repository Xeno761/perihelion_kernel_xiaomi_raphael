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
  Built on Zundamon-Evo with selective upstream and SM8150 backports for daily-driver stability, cool thermals, and fast charging.
</p>

<br/>

### What changed

| Area | Summary |
| :--- | :--- |
| **Charging & USB PD** | Fixes Samsung PD+PPS connect/disconnect loop (`-EBUSY` Request TX restores `tx_msgid` and returns to `PE_SNK_READY`), scans all PDO slots, avoids hijacking PPS chargers onto Fixed 9 V / 2 A, clamps fixed 9 V RDO `max_current` to `2000 mA`, fixes mA vs uA comparison in `PE_SNK_TRANSITION_SINK`, wakes/cancels 9 V work on disconnect/hard reset and teardown, checks bypass vote results under `bypass_lock`, and defers bypass eval out of `usb_plugin_irq_handler()`. |
| **Display & Touch** | Fixes Goodix GT9886 debugfs use-after-free, `goodix_msg_printf()` size calc, gesture checksum/lift state, drops `BUG_ON`, and removes an unused `conn->display` dereference in `sde_connector.c`. Keeps 60/69/75/81/90 Hz, KCAL, DC dimming, and DT2W. |
| **GPU, CPU & Memory** | Adds `TEO` cpuidle, `Devfreq Boost`, `kshrink_slabd`, ARM64 NEON `lz4armv8.S` (with EROFS in-place overlap guard), `ZRAM-IR` (`zstd`), `KSM` `smart_scan`, `deadline` default, split `schedutil` rate limits, and optional Adrenoboost (`0..3`). Fixes KGSL IOMMU refcount race, suppressed-pagefault leak, invalid-ctx queue wait, dispatcher fault order, and `memlat` zero `inst_count`. |
| **Thermal, Power & Net** | Validates `cpu_limits` CPU index (`< nr_cpu_ids`), fixes `<= max_level` bound in `cpu_cooling.c`, adds Boeffla-style `wakelock_blocker`, enables TCP Fast Open (`TFO=3`), and preserves HyperOS `thermal_message` nodes and s2idle wakeup fixes. |
| **Network Shares & Freezer** | Ships `ksmbd 3.5.4` (SMB2.1/3, SELinux-safe ifindex bind), SMB 3.1.1 client preauth integrity + `AES-128-CCM`, `cifsd`/`ksmbd` suspend-freeze fixes, `NFSD` v3/v4, USB/IP, gadget/audio extras, UTF-8 FAT, Logitech/HID battery, `wakelock_blocker` + `PM_WAKELOCKS_GC`, and hardened `Re:Kernel` (unit `24`). |
| **Storage, USB & CI** | Fixes FunctionFS ep0 event read wait deadlock (`f_fs.c`), F2FS `u64` shift promotion and xattr/dnode self-ref checks, and `f2fs_warn()`. Builds all 4 variants in parallel with Clang 21 + `ccache` into AnyKernel3 ZIPs. |
| **Root & Extras** | Silences per-APK `pr_info` spam in KernelSU `throne_tracker.c` and periodic FG/SMB1390 status logs. Ships paired `root` and completely root-free `noroot` builds. |

<br/>

### Variants

Pick **one** `.zip` from [Releases](https://github.com/Xeno761/perihelion_kernel_xiaomi_raphael/releases) matching your ROM partition layout and root preference:

| Variant | Partition Layout | Root Included | Recommended For |
| :--- | :--- | :--- | :--- |
| **`dynamic-root`** | Retrofit Dynamic (`super`) | Yes | Android 17 dynamic-partition ROMs with root |
| **`dynamic-noroot`** | Retrofit Dynamic (`super`) | No | Android 17 dynamic-partition ROMs without root |
| **`legacy-root`** | Classic (`system`/`vendor`/`cust`) | Yes | Non-dynamic / older Android & MIUI ROMs with root |
| **`legacy-noroot`** | Classic (`system`/`vendor`/`cust`) | No | Non-dynamic / older Android & MIUI ROMs without root |

<br/>

### Install

Back up your current `boot.img` and `dtbo.img` before flashing.

1. Download the matching **AnyKernel3 ZIP** from [Releases](https://github.com/Xeno761/perihelion_kernel_xiaomi_raphael/releases).
2. Flash it in OrangeFox or TWRP (replaces `boot` kernel and `dtbo`, preserves your ROM ramdisk).
3. Reboot.

To revert, restore your backed-up `boot.img` and `dtbo.img` in recovery or via `fastboot`.

<br/>

### Compatibility

| | |
| :--- | :--- |
| **Devices** | Redmi K20 Pro / Mi 9T Pro / K20 Pro Premium Edition (`raphael` / `raphaelin`) |
| **Hardware** | `SM8150` (SD855 / SD855+) · `6 / 8 / 12 GB` RAM · CN / Global / India · NFC & non-NFC |
| **Kernel** | Linux `4.14.357` OpenELA ELTS |
| **Toolchain** | LLVM / Clang 21 + `ld.lld` ThinLTO (`-mtune=cortex-a76`) |
| **Defaults** | `300 Hz` · `CASS` (PELT) · `schedutil` · `MGLRU` · `LZ4 1.10.0` · `BBRv3` · `PSI` · `NTSYNC` |

<br/>

### Documentation

- **[Features & Tunables](Documentation/features.md)** — full breakdown of subsystems, defaults, and sysfs paths.
- **[v3.4 Release Notes](Documentation/releases/release-v3.4.md)** — `ksmbd 3.5.4`, SMB 3.1.1, EROFS LZ4, `Re:Kernel`, and suspend fixes.
- **[v3.3 Release Notes](Documentation/releases/release-v3.3.md)** — previous release summary, verification, and rollback notes.
- **[Flashing & Recovery](Documentation/flashing.md)** — AnyKernel3 flashing, dynamic vs legacy guide, and rollback.
- **[Build Guide](Documentation/build.md)** — branches, defconfigs, Clang 21 build commands, and 4-way CI workflow.
- **[Changelog](CHANGELOG.md)** — changes since `v3.2-elts`.

<br/>

### Credits & Disclaimer

Built on [Zundamon-Evo](https://github.com/HeliumStudio-Dev/kernel_xiaomi_raphael) and [OpenELA Linux 4.14 LTS](https://github.com/openela/kernel-lts), with ideas and references from Evolution X, Sultan Alsawaf, LineageOS, SOVIET-ANDROID, VoltageOS, and osm0sis (AnyKernel3).

Flash at your own risk. Always keep a backup of your working `boot.img` and `dtbo.img`.
