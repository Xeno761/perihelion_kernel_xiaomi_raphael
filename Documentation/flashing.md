# Flashing & Recovery

Always back up your current working **`boot.img`** and **`dtbo.img`** before flashing a new kernel.

## 1. Choose the Right ZIP

| Suffix | Partition Layout | Root | Use When |
| :--- | :--- | :--- | :--- |
| `dynamic-root` | Retrofit Dynamic (`super`) | Yes | Android 17 dynamic-partition ROM with root |
| `dynamic-noroot` | Retrofit Dynamic (`super`) | No | Android 17 dynamic-partition ROM without root |
| `legacy-root` | Classic (`system`/`vendor`/`cust`) | Yes | Non-dynamic / older Android & MIUI ROM with root |
| `legacy-noroot` | Classic (`system`/`vendor`/`cust`) | No | Non-dynamic / older Android & MIUI ROM without root |

> [!WARNING]
> Do not flash a `dynamic` ZIP on a `legacy` ROM (or vice versa) — the partition `fstab` / `boot_devices` and BPF defaults differ.

## 2. Flash via AnyKernel3

1. Boot into OrangeFox or TWRP recovery.
2. Flash the matching `Perihelion-*.zip`.
   - `anykernel.sh` checks `raphael` / `raphaelin`.
   - It patches and flashes `boot` (`Image.gz-dtb`) and flashes `dtbo.img`, keeping your ROM ramdisk intact.
3. Reboot to system.

## 3. Rollback

- **In recovery:** Restore your backed-up `boot.img` and `dtbo.img`, then reboot.
- **In fastboot:**
  ```bash
  fastboot flash boot boot.img
  fastboot flash dtbo dtbo.img
  fastboot reboot
  ```
