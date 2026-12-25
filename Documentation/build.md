# Building from Source

## Branches & Defconfigs

| Branch | Defconfig | Variant |
| :--- | :--- | :--- |
| `perihelion-main` | `raphael_defconfig` | `dynamic-root` |
| `perihelion-main` | `raphael_noroot_defconfig` | `dynamic-noroot` |
| `perihelion-legacy` | `raphael_defconfig` | `legacy-root` |
| `perihelion-legacy` | `raphael_noroot_defconfig` | `legacy-noroot` |

## Toolchain

Use **LLVM / Clang 21** + `ld.lld` (`LLVM=1 LLVM_IAS=1`) with ARM64/ARM32 binutils.

> [!NOTE]
> Neutron Clang 24 (`06092026`) is intentionally **not** used on Linux 4.14: it triggered `LLVM ERROR: Must reserve x18 to use shadow call stack` during ThinLTO linking and produced a build that failed Android 17 BoringSSL's `FIPS integrity test failed.` check on boot.

## Local Build Commands

```bash
export OUT=out/main-root
mkdir -p "$OUT"

make O="$OUT" ARCH=arm64 raphael_defconfig
make -j"$(nproc)" O="$OUT" ARCH=arm64 \
  CC="ccache clang" LLVM=1 LLVM_IAS=1 \
  CROSS_COMPILE=aarch64-linux-gnu- \
  CROSS_COMPILE_ARM32=arm-linux-gnueabi- \
  Image.gz-dtb dtbo.img
```

Replace `raphael_defconfig` with `raphael_noroot_defconfig` for a root-free build. Use separate `O=` directories per branch/variant.

## GitHub Actions (4-Way Matrix)

`.github/workflows/build.yml` runs on `workflow_dispatch` and builds all 4 variants in parallel on `ubuntu-24.04` with Clang 21 + `ccache`, packaging each into an AnyKernel3 ZIP with the Perihelion ASCII banner and dynamic `version` file:

```text
Perihelion-v3.3-elts-<dynamic|legacy>-<root|noroot>-raphael-<short12sha>-<UTC_timestamp>.zip
```
