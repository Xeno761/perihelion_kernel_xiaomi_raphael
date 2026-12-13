# Perihelion Kernel

Linux `4.14.357` (OpenELA ELTS) kernel for **Xiaomi Redmi K20 Pro / Mi 9T Pro** (`raphael` / `raphaelin`, Snapdragon 855 / SM8150).

- **`perihelion-main` (`dynamic`)**: Targeted for **Android 17** (Retrofit Dynamic Partitions / `super`, untested on previous Android versions).
- **`perihelion-legacy` (`legacy`)**: Built for classic **non-dynamic partition** ROMs (`system` / `vendor` / `cust`) with Perihelion kernel improvements and Android 12 `netd` / eBPF compatibility fixes.

Based on [Zundamon-Evo](https://github.com/HeliumStudio-Dev/kernel_xiaomi_raphael) and modernized with selective upstream Linux (`4.19`–`7.x`), CAF/SM8150, and community backports.

## Highlights

- **Platform & Filesystems**
  - Dedicated **Dynamic** (`perihelion-main`) and **Legacy** (`perihelion-legacy`) trees with verified early-mount UFS device paths
  - EROFS, F2FS (LZ4/LZ4HC/ZSTD compression), EXT4, OverlayFS, FUSE Passthrough/`sdcardfs`, NTFS3, exFAT, Btrfs, SquashFS, CIFS/SMB3.1.1, NFS v3/v4
  - Modern Android userspace & eBPF support, Binder extended error reporting, complete `memfd_create` `F_SEAL_EXEC` / `MFD_NOEXEC_SEAL` sealing, `MADV_POPULATE_READ` / `MADV_POPULATE_WRITE`, `memory.reclaim` (`swappiness=`), per-cgroup PSI (`memory.pressure` / `cpu.pressure` / `io.pressure`), and new mount API
  - Full Android **DeviceAsWebcam** USB gadget support (`f_uvc` / `uvc_configfs` `function_name`, composite interface fixup, ISOC keepalive stability) plus external **USB UVC webcam** host support
- **Display, Touch & FOD**
  - `60 / 69 / 75 / 81 / 90 Hz` panel timings (`ea8076`) with calibrated high-Hz anti-green-tint KCAL defaults and seamless mode-switch color refresh
  - Fixed Xiaomi DC dimming backlight freeze, preserved FOD HBM across unlock, and improved DT2W responsiveness with AOD/FOD active
- **Gaming, GPU & Emulation**
  - Mainline `/dev/ntsync` driver (64-object waits & `_READ` ioctls) for Wine / Proton / Winlator / Box64
  - Explicit `DMA-BUF` sync file export/import ioctls for Vulkan / Mesa Turnip
  - Raised default `vm.max_map_count` (`262144`), Adreno KGSL workqueue/IRQ tuning, LLVM Clang + ThinLTO (`-mtune=cortex-a76`)
  - Sony DualSense / DualSense Edge, Xbox One / Elite 2 / Series S|X controllers, USB UASP storage
- **Battery, Charging & Standby**
  - Hardware bypass charging (`10%` SoC floor), 9V USB-PD, battery SOH reporting, and Samsung 25W/45W PD+PPS stability fixes
  - `300 Hz` tick, idle timekeeping tick handoff, wakeup-IRQ early suspend abort, and redundant `s2idle` wakeup throttling
- **Memory, Networking & Security**
  - MGLRU, ZRAM multi-compressor (`zram`), full ARMv8 CE crypto (`AES`, `SHA1/2/512`, `GHASH`, `CRC32`, `ChaCha20-NEON`)
  - TCP BBRv3 + CAKE/FQ queueing, container/Docker/DroidSpaces namespaces & cgroups, WireGuard, NFTables
  - Built in **Root** (unified KernelSU / BakaSU / FinaSU multi-manager + SUSFS + NoMount) and **No-Root** (root subsystems stripped at compile time) variants

## Build Variants

| Defconfig | Branch | Partition Layout | Root |
|---|---|---|---|
| `raphael_defconfig` | `perihelion-main` | Dynamic (`super`, Android 17 target) | Yes |
| `raphael_noroot_defconfig` | `perihelion-main` | Dynamic (`super`, Android 17 target) | No |
| `raphael_defconfig` | `perihelion-legacy` | Legacy (`system` / `vendor` / `cust`) | Yes |
| `raphael_noroot_defconfig` | `perihelion-legacy` | Legacy (`system` / `vendor` / `cust`) | No |

Supports all `raphael` / `raphaelin` RAM (`6 / 8 / 12 GB`), NFC, and regional variants.

## Building

Requires LLVM/Clang + `lld` (`LLVM=1 LLVM_IAS=1`) and standard ARM64 binutils:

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

## Credits

- [HeliumStudio / Zundamon-Evo](https://github.com/HeliumStudio-Dev/kernel_xiaomi_raphael) — Base SM8150 / `raphael` tree
- [OpenELA](https://github.com/openela/kernel-lts) & Linux Stable — `4.14` ELTS maintenance & upstream backports
- [BakaSU](https://github.com/Xeno761/BakaSU) / KernelSU / FinaSU / [SUSFS](https://gitlab.com/simonpunk/susfs4ksu) / NoMount
- [DroidSpaces](https://github.com/Droidspaces/droidspaces-backports), [Sultan Alsawaf](https://github.com/kerneltoast/android_kernel_google_floral), David Hildenbrand (`MADV_POPULATE`), Elizabeth Figura (`ntsync`), Jason Ekstrand (`dma-buf` sync file), Evolution X, and Paragon NTFS3
