<img src="../assets/release-v3.3.svg" alt="Perihelion Kernel v3.3" width="100%"/>

### Summary

| Area | Changes |
| :--- | :--- |
| **Charging & USB PD** | Fixed Samsung PD+PPS connect/disconnect loop (`-EBUSY` Request TX restores `tx_msgid` and returns to `PE_SNK_READY` inside explicit contracts). Scans all PDO slots, cancels `request_9v_after_verify_work` on teardown, bounds retries (`3`), restores `MAX_FIXED_PDO_MA=2000` (18 W fixed PD cap). Checks bypass vote results under `bypass_lock`, removes eval side effect from `bypass_active_show()`, and defers bypass eval out of `usb_plugin_irq_handler()`. |
| **Display & Touch** | Fixed Goodix GT9886 debugfs buffer success-path `kfree` UAF and `IS_ERR_OR_NULL()` cleanup. Registered `ABS_MT_PRESSURE` when `panel_max_p` is set. Removed unused `conn->display` dereference before NULL check in `sde_connector.c`. |
| **GPU & Memory** | Fixed KGSL IOMMU `kgsl_iommu_identify_process()` refcount race, `NULL` return on miss, and suppressed-pagefault ref leak. Moved `atomic_set(&dispatcher->fault, 0)` after `BUG_ON(ret)`. Skipped zero `inst_count` samples in `governor_memlat.c`. Added optional Adrenoboost (`0..3`). |
| **Thermal & Power** | Validated `cpu_limits` CPU index (`< nr_cpu_ids`), fixed `<= max_level` bound in `cpu_cooling.c`, guarded `cdev->ops->set_cur_state`, and added Boeffla-style `wakelock_blocker`. |
| **Storage, USB & KSU** | Fixed FunctionFS ep0 event read wait deadlock (`f_fs.c`), promoted shift operands to `u64` in F2FS `sanity_check_area_boundary()`, and demoted KernelSU `throne_tracker.c` per-APK `pr_info` spam to `pr_debug`. |
| **CI & Build** | Added parallel 4-way GitHub Actions workflow using Clang 21 + `ccache`, AnyKernel3 ZIP packaging with Perihelion banner & dynamic `version`, and fixed Clang build warnings. |

<br/>

### Downloads

| File | Partition Layout | Root | Notes |
| :--- | :--- | :--- | :--- |
| `Perihelion-v3.3-elts-dynamic-root-raphael-<sha>-<ts>.zip` | Dynamic (`super`) | Yes | Android 17 dynamic ROMs with root |
| `Perihelion-v3.3-elts-dynamic-noroot-raphael-<sha>-<ts>.zip` | Dynamic (`super`) | No | Android 17 dynamic ROMs without root |
| `Perihelion-v3.3-elts-legacy-root-raphael-<sha>-<ts>.zip` | Legacy | Yes | Non-dynamic / older Android & MIUI with root |
| `Perihelion-v3.3-elts-legacy-noroot-raphael-<sha>-<ts>.zip` | Legacy | No | Non-dynamic / older Android & MIUI without root |

*SHA-256 checksums will be populated from the final release build run.*

<br/>

### Verification & Rollback

- **Live-verified on `raphael` (K20 Pro, Android 17):** Clang 21.1.8 build booted cleanly; Samsung PD+PPS charger survived 3 transient `-EBUSY` Request TX collisions with zero soft resets or disconnects, charging stably up to `9.48 V / 2.50 A` (`-3.40 A` into battery before thermal throttling at `42 °C`).
- **Pending verification:** Final CI run after the latest local commits (`usb_plugin_irq_handler` deferral, `throne_tracker.c`, `ABS_MT_PRESSURE`, `cpu_limits`/`cpu_cooling`, Adrenoboost, `wakelock_blocker`).
- **Rollback:** Restore your backed-up `boot.img` and `dtbo.img` in recovery or via `fastboot`.
