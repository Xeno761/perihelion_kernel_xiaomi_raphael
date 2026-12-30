# Changelog

All notable changes for Perihelion Kernel (`raphael` / `raphaelin`).

## `v3.4-elts`

### Added
- Built-in SMB and NFS file sharing (including Samsung Storage Share).
- Support for ISO/UDF disc images, large NTFS drives, and UTF-8 file names on USB/SD storage.
- Support for Logitech wireless receivers, battery reporting for accessories, USB serial/Ethernet adapters, USB/IP, and virtual USB audio.
- Background app freezing support (Re:Kernel) that stays out of the way of the fingerprint reader and ROM freezer.
- Automatic cleanup of stale wakelocks.

### Fixed
- Fixed encrypted SMB connections failing when connecting to another device (such as Storage Share).
- Fixed network shares preventing the phone from sleeping.
- Fixed the file-sharing server failing to start under SELinux enforcing.
- Fixed read errors on compressed system partitions.
- Fixed false fingerprint gesture triggers on the touchscreen.

## `v3.3-elts`

### Fixed
- **USB PD:** Avoid `PE_SEND_SOFT_RESET` loop on transient `-EBUSY` Request TX inside an explicit contract; restore `tx_msgid` on `-EBUSY`.
- **USB PD:** Cancel `request_9v_after_verify_work` in `usbpd_destroy()`, wake immediately on disconnect/hard reset, scan all `received_pdos[]` slots instead of hardcoding `PDO2`, avoid hijacking PPS chargers onto Fixed 9 V / 2 A, clamp fixed 9 V RDO `max_current` to `MAX_FIXED_PDO_MA` (`2000 mA`), fix mA vs uA comparison in `PE_SNK_TRANSITION_SINK`, and bound retries (`MAX_9V_RETRY_COUNT=3`).
- **SMB5 Bypass Charging:** Check `CHG_DISABLE`/`CP_DISABLE` vote results before updating `bypass_charge_active`, unwind on failure, lock sysfs under `bypass_lock`, remove eval side effect from `bypass_active_show()`, and defer evaluation out of `usb_plugin_irq_handler()` to `bms_update_work`.
- **Power Log Spam:** Downgrade periodic FG / SMB1390 status `pr_info` messages to `pr_debug`.
- **Goodix GT9886:** Fix debugfs buffer success-path `kfree` use-after-free, handle `IS_ERR_OR_NULL()`, fix remaining-size calculation in `goodix_msg_printf()`, and drop `BUG_ON`.
- **KGSL:** Acquire process reference inside `process_mutex` in `kgsl_iommu_identify_process()`, return `NULL` on miss, release reference on suppressed-pagefault early return, handle invalid ctx on queue wait, and move `atomic_set(&dispatcher->fault, 0)` after `BUG_ON(ret)`.
- **Devfreq:** Skip zero `inst_count` samples in `governor_memlat.c`, fix DT phandle leak, and add `max_boost`/`is_boost_device` fields for `devfreq_boost`.
- **Memory (`kcompressd`):** Fix `kcompressd` refcount, stop, and drain bugs.
- **Thermal:** Reject `cpu >= nr_cpu_ids` in `cpu_limits_store()`, use `<= cpufreq_cdev->max_level` in `cpu_limits_set_level()`, and guard `cdev->ops->set_cur_state`.
- **USB Gadget (`f_fs`):** Unlock `ffs->ev.waitq.lock` and `ffs->mutex` during `FFS_NO_SETUP` ep0 event wait to prevent deadlock.
- **F2FS:** Promote `segment_count_{ckpt,sit,nat,ssa}` to `u64` before shifting in `sanity_check_area_boundary()`, reject xattr and dnode self-references, and use `f2fs_warn()` instead of removed `f2fs_msg()`.
- **CPUIdle (`teo`):** Drop `poll_time_limit` absent from Linux 4.14 `cpuidle_device`.
- **LZ4:** Avoid kernel `current` macro collision in `lz4.c` via `lz4_decompress_safe_accel` wrapper.
- **KernelSU:** Demote per-APK `Found new base.apk` log in `throne_tracker.c` from `pr_info` to `pr_debug`.
- **Build Warnings:** Remove unused `conn->display` dereference before NULL check in `sde_connector.c`, remove unused `kcal` in `sde_hw_reg_dma_v1_color_proc.c`, mark `do_bpf_send_signal()` `__maybe_unused`, and mark unused-but-set `w2`/`w8` globals in `scripts/sortextable.c`.

### Added
- `TEO` cpuidle governor and `Devfreq Boost` (kerneltoast 4.14).
- `kshrink_slabd` async slab shrinker and ARM64 NEON `lz4armv8.S`.
- `ZRAM-IR` with `zstd` default secondary compressor, `CONFIG_KSM=y` with `smart_scan`, MGLRU `min_ttl=1s`, and TCP Fast Open (`TFO=3`).
- Split `schedutil` rate limits (preserving `down_rate_limit_us` on legacy writes), deferred cache key fix, and `deadline` default I/O scheduler.
- Optional Adrenoboost (`0..3`) and Boeffla-style `wakelock_blocker`.
- Parallel 4-way GitHub Actions workflow (`main`/`legacy` × `root`/`noroot`) plus `perihelion-main-root` dispatch option using Clang 21 + `ccache` and AnyKernel3 ZIP packaging with Perihelion banner and dynamic `version` file.
- Aphelion-style `Documentation/` suite (`banner.svg`, `release-v3.3.svg`, `features.md`, `flashing.md`, `build.md`, `releases/release-v3.3.md`, `CHANGELOG.md`).

### Changed
- Bumped kernel release tag to `Perihelion-v3.3-elts`.
- Reverted CI toolchain from Neutron Clang 24 (`06092026`) back to Clang 21 after Neutron Clang 24 tripped Android 17 BoringSSL's `FIPS integrity test failed.` check on boot.

## `v3.2-elts`
- Baseline audited release (`3303a4f56` on `perihelion-main`, `25a20a50f` on `perihelion-legacy`).
