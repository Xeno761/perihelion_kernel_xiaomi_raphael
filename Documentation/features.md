# Features & Tunables

## Display, Touch & Fingerprint
- **Panel (`ea8076` OLED):** 60 / 69 / 75 / 81 / 90 Hz refresh timings, seamless refresh calibration, KCAL color control, DC dimming, and DT2W.
- **Goodix GT9886 (`goodix_ts`):**
  - Fixed `goodix_debugfs_init()` success-path `kfree` use-after-free and `IS_ERR_OR_NULL()` cleanup.
  - Registers `ABS_MT_PRESSURE` when DT provides `panel_max_p`.
- **SDE:** Removed unused `conn->display` dereference before the NULL check in `_sde_connector_report_panel_dead()`.

## Charging, Battery & Thermal
- **USB PD (`drivers/usb/pd/policy_engine.c`):**
  - Scans all advertised PDO slots instead of hardcoding `PDO2`.
  - Restores `tx_msgid` and returns to `PE_SNK_READY` on transient `-EBUSY` Request TX collisions inside an explicit contract (fixes Samsung PD+PPS connect/disconnect loop).
  - Cancels `request_9v_after_verify_work` in `usbpd_destroy()` and bounds retries (`MAX_9V_RETRY_COUNT = 3`).
  - Restores `MAX_FIXED_PDO_MA = 2000` (18 W fixed 9 V safety cap). PPS/SMB1390 path stays available up to board/DTS/thermal limits.
- **Bypass Charging (`smb5-lib.c`, `qpnp-smb5.c`):**
  - Checks `CHG_DISABLE` / `CP_DISABLE` vote results before updating `bypass_charge_active`, unwinds on error, serializes sysfs under `bypass_lock`, removes eval side effect from read-only `bypass_active_show()`, and defers plugin evaluation to `bms_update_work`.
- **Thermal & Power:**
  - HyperOS `thermal_message` nodes (`sconfig`, `temp_state`, `cpu_limits`, `board_sensor_temp`, `ambient_sensor_temp`).
  - `cpu_limits_store()` validates `cpu < nr_cpu_ids`; `cpu_limits_set_level()` uses `<= max_level` and guards `cdev->ops->set_cur_state`.
  - s2idle wakeup fixes and optional Boeffla-style `wakelock_blocker`.

## Scheduler, GPU & Memory
- **Scheduler:** `CONFIG_HZ_300=y`, `CASS` (PELT), `uclamp`, `schedutil`, `CONFIG_LTO_CLANG=y`, `CONFIG_SHADOW_CALL_STACK=y`.
- **Adreno 640 / KGSL:**
  - Fixed `kgsl_iommu_identify_process()` reference acquisition under `process_mutex`, `NULL` return on miss, and suppressed-pagefault ref leak.
  - Moved `atomic_set(&dispatcher->fault, 0)` after `BUG_ON(ret)` in `adreno_dispatch.c`.
  - Optional Adrenoboost (`0..3`) and `memlat` zero `inst_count` sample guard.
- **Memory & ZRAM:** MGLRU (`CONFIG_LRU_GEN=y`), PSI + per-cgroup PSI, ZRAM multi-compressor (`LZ4` default, `Zstd`) + writeback, LZ4 `1.10.0`, `USERFAULTFD`.

## Storage, USB & Networking
- **F2FS & EROFS:** F2FS compression (`LZ4HC`) + `u64` shift promotion in `sanity_check_area_boundary()`; EROFS per-CPU high-priority decompression kthreads.
- **USB:** FunctionFS ep0 event wait deadlock fix (`f_fs.c`), native `f_mtp` / `f_ptp`, Android DeviceAsWebcam UVC support.
- **Networking & Apps:** TCP BBRv3, `sch_cake`, `RTNLGRP_NEXTHOP`, `NTSYNC`.

## Root & No-Root
- **`root` (`raphael_defconfig`):** Multi-manager KernelSU integration with `throne_tracker.c` APK-scan `pr_info` spam demoted to `pr_debug`.
- **`noroot` (`raphael_noroot_defconfig`):** Root-free build with KernelSU disabled at compile time.
