# Guideline for Running Unit Tests

This document describes how to build and run IEC60730 unit tests with **IEC60730 Library SDK Extension v2.4.0**.

Supported SDKs:

| SDK | Version | Notes |
| --- | --- | --- |
| Simplicity SDK (SSDK / SimSDK) | 2026.6.2 | Clone/setup through SLT (`make bootstrap` / `recipe.toml`) |

> [!NOTE]
> **SLT supports Simplicity SDK (SimSDK) 2026.6.2** clone/setup.

The build and execution flow described in this document applies to Simplicity SDK (SimSDK) 2026.6.2.

## Prerequisites

- GCC Arm Embedded Toolchain (`arm-none-eabi-gcc`, pin **14.2** via `recipe.toml`)
- Semtech/SEGGER J-Link software (for on-device execution)
- SRecord (`srecord`) for CRC image post-processing
- Simplicity CLI (`slc`) on `PATH`
- Simplicity Commander (`commander`) on `PATH` when the script queries device info

### Manual environment variables (reference only)

If you configure the environment manually:

| Variable | Purpose |
| --- | --- |
| `SDK_PATH` | Root of Simplicity SDK 2026.6.2 |
| `TOOL_DIRS` | Directory containing `arm-none-eabi-gcc` |
| `TOOL_CHAINS` | `GCC` |
| `JLINK_PATH` | Path to `libjlinkarm.so` |
| `FLASH_REGIONS_TEST` | Flash start address used for IMC CRC calculation (must match NS/S view) |
| `PATH` | Must include `slc` |

Example shapes (replace paths with your local installs):

```sh
# Simplicity SDK 2026.6.2 (typically from SLT)
export SDK_PATH=$(slt where simplicity-sdk)
export TOOL_DIRS=/path/to/arm-gnu-toolchain/bin
export TOOL_CHAINS=GCC
export JLINK_PATH=/opt/SEGGER/JLink/libjlinkarm.so
export PATH=/path/to/slc_cli:$PATH
```

### Flash regions (`FLASH_REGIONS_TEST`)

| Device | Flash start (default / Non-Secure) |
| --- | --- |
| `brd4121a` (MG26) | `0x08000000` |
| `brd4407a` (SixG301 / SIMG301) | `0x01000000` (NS) |

```sh
# brd4121a
export FLASH_REGIONS_TEST=0x08000000
# brd4407a / SIMG301 Non-Secure CRC start
export FLASH_REGIONS_TEST=0x01000000
```

> [!NOTE]
> The current unit test implementation supports CRC calculation for a **single** continuous flash region (start address to end of flash). Set `FLASH_REGIONS_TEST` to the device flash start address only.

### SixG301 (SIMG301 / BRD4407A): Non-Secure vs Secure regions

SixG301 exposes flash through **two address regions** for the same memory:

| View | Start address | Notes |
| --- | --- | --- |
| Non-Secure (NS) | `0x01000000` | Default for `brd4407a` / `SIMG301` in Makefile |
| Secure (S) | `0x11000000` | Use when exercising Secure / TrustZone-aware images |

Keep `FLASH_REGIONS_TEST` aligned with the security view of the binary under test. Using the NS start with a Secure image (or the reverse) places CRC at the wrong alias and fails invariable-memory checks.

## Manually run unit tests

From the repository root:

```sh
make prepare
cd build

# brd4121a
cmake --toolchain ../cmake/toolchain.cmake .. -DENABLE_UNIT_TESTING=ON -DBOARD_NAME=brd4121a
```

SixG301:

```sh
export FLASH_REGIONS_TEST=0x01000000
cmake --toolchain ../cmake/toolchain.cmake .. -DENABLE_UNIT_TESTING=ON -DBOARD_NAME=brd4407a
```

Build individual components:

```sh
cmake --build . --target unit_test_iec60730_post -j4
cmake --build . --target unit_test_iec60730_bist -j4
cmake --build . --target unit_test_iec60730_program_counter -j4
cmake --build . --target unit_test_iec60730_safety_check -j4
cmake --build . --target unit_test_iec60730_irq -j4
cmake --build . --target unit_test_iec60730_system_clock -j4
cmake --build . --target unit_test_iec60730_watchdog -j4
cmake --build . --target unit_test_iec60730_cpu_registers -j4
cmake --build . --target unit_test_iec60730_variable_memory -j4
cmake --build . --target unit_test_iec60730_invariable_memory -j4
```

## Automatically run unit tests

Run the helper script from `test/` (recommended). Paths are anchored to the script location, so invoking `bash test/execute_unit_test.sh ...` from the repo root also works:

```sh
cd test
bash execute_unit_test.sh <BOARD_NAME> <TASK> <COMPONENTS> <ADAPTER_SN> <COMPILER> [OPTIONS]
```

| Argument | Values |
| --- | --- |
| `$1` BOARD_NAME | `brd4121a`, `brd4407a` |
| `$2` TASK | `all`, `gen-only`, `run-only` |
| `$3` COMPONENTS | `all`, or a single target such as `unit_test_iec60730_bist` |
| `$4` ADAPTER_SN | J-Link / adapter serial number |
| `$5` COMPILER | `GCC` (IAR is not supported) |
| `$6` OPTIONS | Optional CMake flags (quoted) |

Supported component targets:

- `unit_test_iec60730_post`
- `unit_test_iec60730_bist`
- `unit_test_iec60730_program_counter`
- `unit_test_iec60730_safety_check`
- `unit_test_iec60730_irq`
- `unit_test_iec60730_system_clock`
- `unit_test_iec60730_watchdog`
- `unit_test_iec60730_cpu_registers`
- `unit_test_iec60730_variable_memory`
- `unit_test_iec60730_invariable_memory`

### Examples

```sh
cd test

# Build and run all unit tests
bash execute_unit_test.sh brd4121a all all <ADAPTER_SN> GCC
bash execute_unit_test.sh brd4407a all all <ADAPTER_SN> GCC

# CRC / software CRC options
bash execute_unit_test.sh brd4121a all all <ADAPTER_SN> GCC "-DENABLE_CAL_CRC_32=ON"
bash execute_unit_test.sh brd4121a all all <ADAPTER_SN> GCC "-DENABLE_CRC_USE_SW=ON"
bash execute_unit_test.sh brd4121a all all <ADAPTER_SN> GCC "-DENABLE_CRC_USE_SW=ON -DENABLE_SW_CRC_TABLE=ON"
bash execute_unit_test.sh brd4121a all all <ADAPTER_SN> GCC "-DENABLE_CRC_USE_SW=ON -DENABLE_SW_CRC_TABLE=ON -DENABLE_CAL_CRC_32=ON"
```

For environment setup details, see also [Overview](./index.md).

## CRC calculation options

When building invariable-memory unit tests, CRC post-processing produces images with a `_crc16` or `_crc32` suffix. Flash the image that includes the CRC suffix.

Default CRC mode is CRC-16. Enable CRC-32 or software CRC with CMake options:

| Option | Description |
| --- | --- |
| `ENABLE_CAL_CRC_32` | Use CRC-32 instead of CRC-16 |
| `ENABLE_CRC_USE_SW` | Use software CRC instead of GPCRC hardware |
| `ENABLE_SW_CRC_TABLE` | Use a precomputed software CRC table (**requires** `ENABLE_CRC_USE_SW=ON`) |

Manual CMake examples:

```sh
cd build

cmake --toolchain ../cmake/toolchain.cmake .. \
  -DENABLE_UNIT_TESTING=ON \
  -DBOARD_NAME=brd4121a \
  -DENABLE_CAL_CRC_32=ON

cmake --toolchain ../cmake/toolchain.cmake .. \
  -DENABLE_UNIT_TESTING=ON \
  -DBOARD_NAME=brd4121a \
  -DENABLE_CRC_USE_SW=ON \
  -DENABLE_SW_CRC_TABLE=ON
```

> [!NOTE]
> Enable `ENABLE_SW_CRC_TABLE` only when `ENABLE_CRC_USE_SW` is `ON`. Otherwise the build fails.
