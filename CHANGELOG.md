# Changelog

All notable changes for Perihelion Kernel (`raphael` / `raphaelin`).

## Unreleased (`v3.3-elts`)

### Fixed
- **USB PD:** Avoid `PE_SEND_SOFT_RESET` loop on transient `-EBUSY` Request TX inside an explicit contract; restore `tx_msgid` on `-EBUSY`.
- **USB PD:** Cancel `request_9v_after_verify_work` in `usbpd_destroy()`, scan all `received_pdos[]` slots instead of hardcoding `PDO2`, bound retries (`MAX_9V_RETRY_COUNT=3`), and restore `MAX_FIXED_PDO_MA=2000` (18 W fixed 9 V cap).
- **SMB5 Bypass Charging:** Check `CHG_DISABLE`/`CP_DISABLE` vote results before updating `bypass_charge_active`, unwind on failure, lock sysfs under `bypass_lock`, remove eval side effect from `bypass_active_show()`, and defer evaluation out of `usb_plugin_irq_handler()` to `bms_update_work`.
- **Goodix GT9886:** Fix debugfs buffer success-path `kfree` use-after-free and handle `IS_ERR_OR_NULL()`; register `ABS_MT_PRESSURE` when `panel_max_p` is set.
- **KGSL:** Acquire process reference inside `process_mutex` in `kgsl_iommu_identify_process()`, return `NULL` on miss, release reference on suppressed-pagefault early return, and move `atomic_set(&dispatcher->fault, 0)` after `BUG_ON(ret)`.
- **Devfreq (`memlat`):** Skip zero `inst_count` samples.
- **Thermal:** Reject `cpu >= nr_cpu_ids` in `cpu_limits_store()`, use `<= cpufreq_cdev->max_level` in `cpu_limits_set_level()`, and guard `cdev->ops->set_cur_state`.
- **USB Gadget (`f_fs`):** Unlock `ffs->ev.waitq.lock` and `ffs->mutex` during `FFS_NO_SETUP` ep0 event wait to prevent deadlock.
- **F2FS:** Promote `segment_count_{ckpt,sit,nat,ssa}` to `u64` before shifting in `sanity_check_area_boundary()`.
- **KernelSU:** Demote per-APK `Found new base.apk` log in `throne_tracker.c` from `pr_info` to `pr_debug`.
- **Build Warnings:** Remove unused `conn->display` dereference before NULL check in `sde_connector.c`, remove unused `kcal` in `sde_hw_reg_dma_v1_color_proc.c`, mark `do_bpf_send_signal()` `__maybe_unused`, and mark unused-but-set `w2`/`w8` globals in `scripts/sortextable.c`.

### Added
- Optional Adrenoboost (`0..3`) and Boeffla-style `wakelock_blocker` (`perihelion-main`).
- Parallel 4-way GitHub Actions workflow (`main`/`legacy` × `root`/`noroot`) using Clang 21 + `ccache` and AnyKernel3 ZIP packaging with Perihelion ASCII banner and dynamic `version` file.
- Aphelion-style `Documentation/` suite (`banner.svg`, `release-v3.3.svg`, `features.md`, `flashing.md`, `build.md`, `releases/release-v3.3.md`, `CHANGELOG.md`).

### Changed
- Reverted CI toolchain from Neutron Clang 24 (`06092026`) back to Clang 21 after Neutron Clang 24 tripped Android 17 BoringSSL's `FIPS integrity test failed.` check on boot.

## `v3.2-elts`
- Baseline audited release (`3303a4f56` on `perihelion-main`, `25a20a50f` on `perihelion-legacy`).
