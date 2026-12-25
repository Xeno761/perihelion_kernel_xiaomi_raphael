<img src="../assets/release-v3.3.svg" alt="Perihelion Kernel v3.3" width="100%"/>

### Summary

| Area | Changes |
| :--- | :--- |
| **Charging & USB PD** | Fixed Samsung PD+PPS connect/disconnect loop (`-EBUSY` Request TX restores `tx_msgid` and returns to `PE_SNK_READY` inside explicit contracts). Scans all PDO slots, avoids hijacking PPS chargers onto Fixed 9 V / 2 A, clamps fixed 9 V RDO `max_current` to `MAX_FIXED_PDO_MA` (`2000 mA`), fixes mA vs uA comparison in `PE_SNK_TRANSITION_SINK`, wakes/cancels 9 V work immediately on disconnect/hard reset and in `usbpd_destroy()`, and bounds retries (`3`). Checks bypass vote results under `bypass_lock`, removes eval side effect from `bypass_active_show()`, defers bypass eval out of `usb_plugin_irq_handler()`, and downgrades periodic FG/SMB1390 status `pr_info` spam to `pr_debug`. |
| **Display & Touch** | Fixed Goodix GT9886 debugfs buffer success-path `kfree` use-after-free and `IS_ERR_OR_NULL()` cleanup, fixed remaining-size calculation in `goodix_msg_printf()`, and dropped `BUG_ON`. Removed unused `conn->display` dereference before the NULL check in `sde_connector.c`. Keeps 60/69/75/81/90 Hz, KCAL, DC dimming, and DT2W. |
| **GPU, CPU & Devfreq** | Added `TEO` cpuidle governor (4.14 compat) and `Devfreq Boost` (`max_boost`/`is_boost_device`). Added split `schedutil` rate limits (preserving `down_rate_limit_us` on legacy writes), deferred cache key fix, and `deadline` default I/O scheduler. Added optional Adrenoboost (`0..3`). Fixed KGSL IOMMU `kgsl_iommu_identify_process()` refcount race, `NULL` return on miss, suppressed-pagefault ref leak, invalid-ctx queue wait, and moved `atomic_set(&dispatcher->fault, 0)` after `BUG_ON(ret)`. Skipped zero `inst_count` samples and fixed a DT phandle leak in `devfreq`. |
| **Memory, LZ4 & ZRAM** | Added `kshrink_slabd` async slab shrinker, ported ARM64 NEON `lz4armv8.S` (`lz4_decompress_safe_accel` wrapper), enabled `CONFIG_KSM=y` with `smart_scan`, enabled `ZRAM-IR` with `zstd` default secondary compressor, set MGLRU `min_ttl=1s`, and fixed `kcompressd` refcount/stop/drain bugs. |
| **Thermal, Power & Network** | Validated `cpu_limits` CPU index (`< nr_cpu_ids`), fixed `<= max_level` bound and `cdev->ops->set_cur_state` guard in `cpu_cooling.c`, added Boeffla-style `wakelock_blocker`, and enabled TCP Fast Open (`TFO=3`). |
| **Storage, USB & KSU** | Fixed FunctionFS ep0 event read wait deadlock (`f_fs.c`). F2FS: promoted shift operands to `u64` in `sanity_check_area_boundary()`, rejected xattr and dnode self-references, and replaced removed `f2fs_msg()` with `f2fs_warn()`. Demoted KernelSU `throne_tracker.c` per-APK `pr_info` spam to `pr_debug`. |
| **CI & Build** | Parallel 4-way GitHub Actions matrix (`main`/`legacy` × `root`/`noroot`) plus `perihelion-main-root` dispatch option, built with Clang 21 + `ccache` into AnyKernel3 ZIPs with the Perihelion ASCII banner and dynamic `version` file. Fixed Clang build warnings across `sde_connector.c`, `sde_hw_reg_dma_v1_color_proc.c`, `bpf_trace.c`, and `sortextable.c`. |

<br/>

### Downloads

| File | Partition Layout | Root | Notes |
| :--- | :--- | :--- | :--- |
| `Perihelion-v3.3-elts-dynamic-root-raphael-<sha>-<ts>.zip` | Dynamic (`super`) | Yes | Android 17 dynamic ROMs with root |
| `Perihelion-v3.3-elts-dynamic-noroot-raphael-<sha>-<ts>.zip` | Dynamic (`super`) | No | Android 17 dynamic ROMs without root |
| `Perihelion-v3.3-elts-legacy-root-raphael-<sha>-<ts>.zip` | Legacy | Yes | Non-dynamic / older Android & MIUI with root |
| `Perihelion-v3.3-elts-legacy-noroot-raphael-<sha>-<ts>.zip` | Legacy | No | Non-dynamic / older Android & MIUI without root |

<br/>

### Verification & Rollback

- **Toolchain:** Built with **LLVM / Clang 21** + `ld.lld` ThinLTO. *(Neutron Clang 24 `06092026` was dropped after triggering Android 17 BoringSSL `FIPS integrity test failed.` on boot.)*
- **Live-verified on `raphael` (K20 Pro, Android 17):** Clang 21.1.8 booted cleanly; Samsung PD+PPS charger survived 3 transient `-EBUSY` Request TX collisions with zero soft resets or disconnects, charging stably up to `9.48 V / 2.50 A` (`-3.40 A` into battery before thermal throttling at `42 °C`).
- **Rollback:** Restore your backed-up `boot.img` and `dtbo.img` in recovery or via `fastboot`.
