<img src="../assets/release-v3.4.svg" alt="Perihelion Kernel v3.4" width="100%"/>

### Summary

| Area | Changes |
| :--- | :--- |
| **SMB Server (`ksmbd 3.5.4`)** | Backported `cifsd-team/ksmbd` `3.5.4` (SMB2.1/SMB3 only, `CONFIG_SMB_INSECURE_SERVER=n`, `CAP_NET_ADMIN` enforced) with Linux 4.14 compatibility shims and direct `sk_bound_dev_if` listener binding so `ksmbd` opens TCP `445` cleanly under SELinux enforcing without needing `CAP_NET_RAW`. |
| **SMB 3.1.1 Client (`cifs`)** | Backported SMB 3.1.1 SHA-512 preauth integrity hashing (`8bd68c6e47ab`, serialized under `srv_mutex`), fixed encryption negotiation to advertise `AES-128-CCM` matching `ccm(aes)` support, and silenced spurious `NEGOTIATE` context length warnings (`268` vs `202`). Enables signed and encrypted SMB 3.1.1 shares (including Samsung Storage Share). |
| **Power & Suspend** | Fixed `cifsd` and `ksmbd` idle receive loops blocking Android suspend (`freezer_do_not_count()` / `freezer_count()` and `wait_event_freezable_timeout()` with signed `long` timeout). Enabled `CONFIG_PM_WAKELOCKS_GC=y`. |
| **EROFS & LZ4** | Guarded the ARM64 NEON `lz4_decompress_safe_accel()` fast path against overlapping in-place buffers, fixing live EROFS `-EIO` decompression failures while keeping full NEON speed for non-overlapping callers like ZRAM. |
| **Touch & Freezer** | Goodix GT9886: validate gesture checksum before latching `FP_Event_Gesture` and clear it on `0xff` lift. Added hardened `Re:Kernel` (`CONFIG_REKERNEL=y`, no TCP netfilter hook, `late_initcall()` init, netlink unit `24` avoiding Goodix FP unit `25` and `MILLET` unit `29`, `CAP_NET_ADMIN` `#proc_remove`). |
| **Filesystems, USB & Peripherals** | Enabled 28 sharing/FS/USB-IP/gadget/audio options (`NFSD` v3/v4, `CIFS` XATTR/ACL/UPCALL/DFS, `ISO9660`/`UDF`, `NTFS3_64BIT_CLUSTER`, `NLS_UTF8`/`850`/`ASCII`, `USBIP_HOST`/`VUDC`, `USB_ACM`/`FTDI`/`PL2303`, `CDC_EEM`/`RNDIS_HOST`, gadget serial/ACM/ECM/EEM/`F_UAC1`, `SND_ALOOP`) plus `CONFIG_FAT_DEFAULT_UTF8=y`, `CONFIG_HID_BATTERY_STRENGTH=y`, and `CONFIG_HID_LOGITECH{,_DJ,_HIDPP}=y`. |

<br/>

### Downloads

| File | Partition Layout | Root | Notes |
| :--- | :--- | :--- | :--- |
| `Perihelion-v3.4-elts-dynamic-root-raphael-<sha>-<ts>.zip` | Dynamic (`super`) | Yes | Android 14–17 dynamic ROMs with root |
| `Perihelion-v3.4-elts-dynamic-noroot-raphael-<sha>-<ts>.zip` | Dynamic (`super`) | No | Android 14–17 dynamic ROMs without root |
| `Perihelion-v3.4-elts-legacy-root-raphael-<sha>-<ts>.zip` | Legacy | Yes | Non-dynamic / older Android & MIUI with root |
| `Perihelion-v3.4-elts-legacy-noroot-raphael-<sha>-<ts>.zip` | Legacy | No | Non-dynamic / older Android & MIUI without root |

<br/>

### Verification & Rollback

- **Toolchain:** LLVM / Clang 21 + `ld.lld` ThinLTO.
- **Verified on `raphael` (K20 Pro, Android 17 / SELinux enforcing):**
  - EROFS `z_erofs_lz4_decompress` errors dropped from `7` to `0`.
  - `Re:Kernel` initialized cleanly on `/proc/rekernel/24`.
  - `cifs` SMB 3.1.1 mounted and browsed a live Storage Share peer (`vers=3.1.1`, mandatory signing/encryption).
  - `ksmbd` bound TCP `445` on `wlan0` and accepted connections with zero `SO_BINDTODEVICE` / `net_raw` denials.
  - Zero `cifsd` suspend freeze aborts (`PM: suspend entry` succeeded while mounted).
- **Rollback:** Flash `v3.3-elts` or restore your backed-up `boot.img` and `dtbo.img` in recovery or via `fastboot`.
