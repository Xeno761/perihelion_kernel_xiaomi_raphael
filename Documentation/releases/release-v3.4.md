<img src="../assets/release-v3.4.svg" alt="Perihelion Kernel v3.4" width="100%"/>

### What's new
- Added built-in SMB and NFS file sharing so the phone can host and access shared folders over Wi-Fi, including Samsung Storage Share.
- Added support for ISO and UDF disc images, large NTFS drives, and proper international (UTF-8) file names on USB drives and SD cards.
- Added support for Logitech wireless receivers, battery level reporting for Bluetooth/USB accessories, USB serial/Ethernet adapters, USB/IP sharing, and virtual USB audio.
- Added background app freezing support (Re:Kernel) for managers that use it, without interfering with the fingerprint reader or ROM freezer.

### Fixed
- Fixed encrypted Storage Share connections failing when connecting from the phone to another device.
- Fixed the phone staying awake and failing to enter sleep while a network share is mounted, and enabled automatic cleanup of stale wakelocks.
- Fixed file-sharing server startup being blocked under SELinux enforcing.
- Fixed read errors on compressed system partitions.
- Fixed false fingerprint gesture triggers on the touchscreen before a finger lifts or when touch packets fail validation.

### Downloads

| File | Partition Layout | Root |
| :--- | :--- | :--- |
| `Perihelion-v3.4-elts-dynamic-root-raphael-<sha>-<ts>.zip` | Dynamic (`super`) | Yes |
| `Perihelion-v3.4-elts-dynamic-noroot-raphael-<sha>-<ts>.zip` | Dynamic (`super`) | No |
| `Perihelion-v3.4-elts-legacy-root-raphael-<sha>-<ts>.zip` | Legacy | Yes |
| `Perihelion-v3.4-elts-legacy-noroot-raphael-<sha>-<ts>.zip` | Legacy | No |

### Rollback
Flash `v3.3-elts` or restore your backed-up `boot.img` and `dtbo.img` in recovery or via `fastboot`.
