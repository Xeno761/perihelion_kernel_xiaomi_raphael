# Changelog

All notable changes for Perihelion Kernel (`raphael` / `raphaelin`).

## `v3.4-elts`

### Added
- **SMB Server (`ksmbd 3.5.4`):** Backported `cifsd-team/ksmbd` `3.5.4` (SMB2.1/SMB3 only, `CONFIG_SMB_INSECURE_SERVER=n`, `CONFIG_SMB_SERVER_CHECK_CAP_NET_ADMIN=y`) with Linux 4.14 compatibility shims (`compat_414.h` xarray/lockdep/inetdevice helpers, native `-asn1` rules).
- **Sharing, FS, USB/IP, Gadget & Audio:** Enabled `NFSD` (`V3`, `V4`), `CIFS_XATTR`, `CIFS_ACL`, `CIFS_UPCALL`, `CIFS_DFS_UPCALL`, `ISO9660_FS`, `JOLIET`, `ZISOFS`, `UDF_FS`, `NTFS3_64BIT_CLUSTER`, `NLS_CODEPAGE_850`, `NLS_ASCII`, `NLS_UTF8`, `USB_NET_CDC_EEM`, `USB_NET_RNDIS_HOST`, `USB_ACM`, `USB_SERIAL_FTDI_SIO`, `USB_SERIAL_PL2303`, `USBIP_HOST`, `USBIP_VUDC`, `USB_CONFIGFS_SERIAL`, `USB_CONFIGFS_ACM`, `USB_CONFIGFS_ECM`, `USB_CONFIGFS_EEM`, `USB_CONFIGFS_F_UAC1`, and `SND_ALOOP`.
- **Daily-Life & Peripheral Configs:** Enabled `CONFIG_FAT_DEFAULT_UTF8=y`, `CONFIG_HID_BATTERY_STRENGTH=y`, `CONFIG_PM_WAKELOCKS_GC=y`, and `CONFIG_HID_LOGITECH{,_DJ,_HIDPP}=y`.
- **Freezer Notifications (`Re:Kernel`):** Added hardened `Re:Kernel` (`CONFIG_REKERNEL=y`, no TCP netfilter hook) initialized in `late_initcall()` on netlink unit `24` (avoids Goodix FP unit `25` and `MILLET` unit `29`) with `CAP_NET_ADMIN` `#proc_remove`, bounds/RCU checks, and zero C89 warnings.
- **Release Artwork & Notes:** Added dynamic `Documentation/assets/release-v3.4.svg` and `Documentation/releases/release-v3.4.md`.

### Fixed
- **SMB 3.1.1 Client (`cifs`):** Backported `8bd68c6e47ab` (Linux 4.16.4) SHA-512 preauth integrity hashing (serialized under `server->srv_mutex`), advertised `AES-128-CCM` only to match `ccm(aes)` support, skipped `FSCTL_VALIDATE_NEGOTIATE_INFO` on SMB 3.1.1, and silenced spurious `NEGOTIATE` context length warnings (`268` vs `202`).
- **`ksmbd` Under SELinux Enforcing:** Bound listener sockets directly via `sk->sk_bound_dev_if` on Linux `< 4.15` to avoid `CAP_NET_RAW` denials on `u:r:kernel:s0`.
- **SMB Suspend Freeze Aborts:** Wrapped `sock_recvmsg()` in `cifs_readv_from_socket()` and `kernel_recvmsg()` in `ksmbd_tcp_readv()` with `freezer_do_not_count()` / `freezer_count()`, and switched `ksmbd_durable_scavenger()` to `wait_event_freezable_timeout()` with signed `long remaining_jiffies`.
- **EROFS `lz4` In-Place Decompression:** Guarded `lz4_decompress_safe_accel()` against overlapping source/destination buffers in `lib/lz4/lz4.c`, eliminating live `-EIO` decompression errors while preserving NEON acceleration for non-overlapping callers.
- **Goodix GT9886 Gesture:** Validated `checksum_u8()` before setting `FP_Event_Gesture = 1` and cleared it on `0xff` finger-up events.

### Changed
- Bumped kernel release tag to `Perihelion-v3.4-elts`.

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
