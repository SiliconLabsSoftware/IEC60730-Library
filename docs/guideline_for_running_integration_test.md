# Guideline for Running Integration Tests

This document describes how to build and run IEC60730 integration tests with **IEC60730 Library SDK Extension v2.4.0**.

Supported SDKs:

| SDK | Version | Notes |
| --- | --- | --- |
| Simplicity SDK (SSDK / SimSDK) | 2026.6.2 | Clone/setup through SLT (`make bootstrap` / `recipe.toml`) |

> [!NOTE]
> **SLT supports Simplicity SDK (SimSDK) 2026.6.2** clone/setup.

The build and execution flow described in this document applies to Simplicity SDK (SimSDK) 2026.6.2.

## Prerequisites

- GCC Arm Embedded Toolchain (`arm-none-eabi-gcc`, pin **14.2** via `recipe.toml`)
- SEGGER J-Link software
- SRecord (`srecord`)
- Simplicity CLI (`slc`) on `PATH`
- Ethernet connectivity to the target for watchdog integration tests (`HOST_IP`)

### Manual environment variables (reference only)

| Variable | Purpose |
| --- | --- |
| `SDK_PATH` | Root of Simplicity SDK 2026.6.2 |
| `TOOL_DIRS` | Directory containing `arm-none-eabi-gcc` |
| `TOOL_CHAINS` | `GCC` |
| `JLINK_PATH` | Path to `libjlinkarm.so` |
| `FLASH_REGIONS_TEST` | Flash start address used for IMC CRC calculation (must match NS/S view) |
| `HOST_IP` | Target board IP address (watchdog tests) |
| `ADAPTER_SN` | J-Link / adapter serial number |
| `CHIP` | Board/device part number used by test scripts |
| `LST_PATH` | Path to the built watchdog test listing directory (`S` or `NS`) |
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

### Flash regions and board identity

| Device | Flash start (default / Non-Secure) |
| --- | --- |
| `brd4121a` (MG26) | `0x08000000` |
| `brd4407a` (SixG301 / SIMG301) | `0x01000000` (NS) |

```sh
export FLASH_REGIONS_TEST=0x08000000
# brd4407a / SIMG301 Non-Secure:
# export FLASH_REGIONS_TEST=0x01000000
export CHIP=EFR32MG26BXXXF3200
export HOST_IP=<board_ip>
export ADAPTER_SN=<adapter_serial>
```

> [!NOTE]
> The current integration test implementation supports CRC calculation for a **single** continuous flash region. Set `FLASH_REGIONS_TEST` to the device flash start address only.

### SixG301 (SIMG301 / BRD4407A): Non-Secure vs Secure regions

SixG301 is Series 3 with TrustZone. The **same physical flash** is visible at two CPU addresses:

| View | Start address | When to use |
| --- | --- | --- |
| Non-Secure (NS) | `0x01000000` | Default integration builds; Makefile sets this for `brd4407a` / `SIMG301` |
| Secure (S) | `0x11000000` | Builds with `-DTEST_SECURE_PERIPHERALS_ENABLE=ON` |

**Operations / test notes:**

1. **`FLASH_REGIONS_TEST` must match the image security view.** If you build Secure firmware but leave `FLASH_REGIONS_TEST=0x01000000`, IMC CRC is written/read in the wrong alias and tests fail.
2. For Secure peripherals testing, export Secure start before generate/build/run:
   ```sh
   export FLASH_REGIONS_TEST=0x11000000
   ```
3. Artifacts and listings live under `.../NS/` or `.../S/`. Point `LST_PATH` at the directory that matches the build (see below).
4. Series 3 VMC integration uses a **dual SLC generate** path (Non-Secure VMC support project + Secure library project). Do not mix Secure autogen into the NS VMC support tree.
5. Cortex-M33 has a limited number of hardware breakpoints; VMC scripts rely on a single-breakpoint strategy—avoid stacking extra debugger breakpoints during those tests.

### Watchdog test environment

Watchdog integration tests require Ethernet access to the device. Export `CHIP`, `ADAPTER_SN`, `JLINK_PATH`, `HOST_IP`, and `LST_PATH` before running the Python test script.

`LST_PATH` points at the built watchdog output directory under `build/`, for example:

```sh
# Non-secure peripherals (default)
export LST_PATH=$PWD/build/test/integration_test/build/brd4121a/GCC/integration_test_iec60730_watchdog/NS

# Secure peripherals
export LST_PATH=$PWD/build/test/integration_test/build/brd4121a/GCC/integration_test_iec60730_watchdog/S

# SixG301 examples (adjust board folder name):
# export LST_PATH=$PWD/build/test/integration_test/build/brd4407a/GCC/integration_test_iec60730_watchdog/NS
# export LST_PATH=$PWD/build/test/integration_test/build/brd4407a/GCC/integration_test_iec60730_watchdog/S
```

Adjust the board name and `S`/`NS` suffix to match your build.

## Manually run integration tests

From the repository root:

```sh
make prepare
cd build

cmake --toolchain ../cmake/toolchain.cmake .. -DENABLE_INTEGRATION_TESTING=ON \
  -DINTEGRATION_TEST_USE_MARCHX_DISABLE=ON -DBOARD_NAME=brd4121a
```

For SixG301:

```sh
export FLASH_REGIONS_TEST=0x01000000
cmake --toolchain ../cmake/toolchain.cmake .. -DENABLE_INTEGRATION_TESTING=ON \
  -DINTEGRATION_TEST_USE_MARCHX_DISABLE=ON -DBOARD_NAME=brd4407a
```

Build targets:

```sh
cmake --build . --target integration_test_iec60730_program_counter -j4
cmake --build . --target integration_test_iec60730_irq -j4
cmake --build . --target integration_test_iec60730_system_clock -j4
cmake --build . --target integration_test_iec60730_watchdog -j4
cmake --build . --target integration_test_iec60730_cpu_registers -j4
cmake --build . --target integration_test_iec60730_variable_memory -j4
cmake --build . --target integration_test_iec60730_invariable_memory -j4
```

### Optional CMake flags

| Option | Purpose |
| --- | --- |
| `TEST_SECURE_PERIPHERALS_ENABLE` | Test secure peripherals (TrustZone). Default is non-secure. On SixG301, pair with `FLASH_REGIONS_TEST=0x11000000`. |
| `INTEGRATION_TEST_WDOG1_ENABLE` | Enable Watchdog 1 testing when the device supports it |
| `INTEGRATION_TEST_USE_MARCHX_DISABLE` | Disable the MarchX algorithm for variable memory tests |

Examples:

```sh
cmake --toolchain ../cmake/toolchain.cmake .. \
  -DENABLE_INTEGRATION_TESTING=ON \
  -DTEST_SECURE_PERIPHERALS_ENABLE=ON \
  -DBOARD_NAME=brd4121a
```

SixG301 Secure example:

```sh
export FLASH_REGIONS_TEST=0x11000000
cmake --toolchain ../cmake/toolchain.cmake .. \
  -DENABLE_INTEGRATION_TESTING=ON \
  -DTEST_SECURE_PERIPHERALS_ENABLE=ON \
  -DBOARD_NAME=brd4407a
```

### Manual Python test helpers

From `test/test_script/` (after building images and exporting env vars):

```sh
INTEGRATION_TEST_WDOG1_ENABLE=enable python3 integration_test_iec60730_watchdog.py GCC
INTEGRATION_TEST_USE_MARCHX_DISABLE=disable python3 integration_test_iec60730_variable_memory.py GCC
INTEGRATION_TEST_ENABLE_CAL_CRC_32=enable python3 integration_test_iec60730_invariable_memory.py GCC
```

## Automatically run integration tests

Run the helper script from `test/` (recommended). Paths are anchored to the script location, so invoking `bash test/execute_integration_test.sh ...` from the repo root also works:

```sh
cd test
bash execute_integration_test.sh <BOARD_NAME> <TASK> <COMPONENTS> <ADAPTER_SN> <COMPILER> [OPTIONS]
```

| Argument | Values |
| --- | --- |
| `$1` BOARD_NAME | `brd4121a`, `brd4407a` |
| `$2` TASK | `all`, `gen-only`, `run-only` |
| `$3` COMPONENTS | `all`, or a single integration target |
| `$4` ADAPTER_SN | Adapter serial number |
| `$5` COMPILER | `GCC` |
| `$6` OPTIONS | Optional CMake flags (quoted) |

Supported component targets:

- `integration_test_iec60730_program_counter`
- `integration_test_iec60730_irq`
- `integration_test_iec60730_system_clock`
- `integration_test_iec60730_watchdog`
- `integration_test_iec60730_cpu_registers`
- `integration_test_iec60730_variable_memory`
- `integration_test_iec60730_invariable_memory`

Optional CMake flags for `$6`:

- `-DENABLE_CAL_CRC_32=ON`
- `-DENABLE_CRC_USE_SW=ON`
- `-DTEST_SECURE_PERIPHERALS_ENABLE=ON`
- `-DINTEGRATION_TEST_WDOG1_ENABLE=ON`
- `-DINTEGRATION_TEST_USE_MARCHX_DISABLE=ON`

### Examples

```sh
cd test

bash execute_integration_test.sh brd4121a all all <ADAPTER_SN> GCC

bash execute_integration_test.sh brd4407a all all <ADAPTER_SN> GCC

bash execute_integration_test.sh brd4121a all all <ADAPTER_SN> GCC "-DENABLE_CAL_CRC_32=ON"

bash execute_integration_test.sh brd4121a all all <ADAPTER_SN> GCC \
  "-DTEST_SECURE_PERIPHERALS_ENABLE=ON -DINTEGRATION_TEST_WDOG1_ENABLE=ON -DINTEGRATION_TEST_USE_MARCHX_DISABLE=ON -DENABLE_CAL_CRC_32=ON"
```

For environment setup details, see also [Overview](./index.md).

## CRC calculation options

When building invariable-memory integration tests, CRC post-processing produces images with a `_crc16` or `_crc32` suffix. Flash the image that includes the CRC suffix.

Default CRC mode is CRC-16. Enable CRC-32 or software CRC with:

| Option | Description |
| --- | --- |
| `ENABLE_CAL_CRC_32` | Use CRC-32 instead of CRC-16 |
| `ENABLE_CRC_USE_SW` | Use software CRC instead of GPCRC hardware |
| `ENABLE_SW_CRC_TABLE` | Use a precomputed software CRC table (**requires** `ENABLE_CRC_USE_SW=ON`) |

Manual CMake example:

```sh
cd build

cmake --toolchain ../cmake/toolchain.cmake .. \
  -DENABLE_INTEGRATION_TESTING=ON \
  -DTEST_SECURE_PERIPHERALS_ENABLE=ON \
  -DINTEGRATION_TEST_WDOG1_ENABLE=ON \
  -DINTEGRATION_TEST_USE_MARCHX_DISABLE=ON \
  -DBOARD_NAME=brd4121a \
  -DENABLE_CAL_CRC_32=ON
```

> [!NOTE]
> Enable `ENABLE_SW_CRC_TABLE` only when `ENABLE_CRC_USE_SW` is `ON`. Otherwise the build fails.
