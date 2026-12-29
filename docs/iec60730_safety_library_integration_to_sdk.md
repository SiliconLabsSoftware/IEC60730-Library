# User Guide: IEC60730 Library Integration

This document explains how to install required software, add the IEC60730 SDK extension in Simplicity Studio, generate a demo project, configure CRC post-build steps, and integrate library source into an application.

![Key Features](./images/key_feature_for_sim6.png)


![Silicon Labs](./images/silicon_lab_doc_integration_sdk.png)

SILICON LABS

## Contents

[Contents](#contents)

[Table of pictures](#table-of-pictures)

[1. Background](#1-background)

[2. Install the required software](#2-install-the-required-software)

[3. Add an extension to Simplicity Studio](#3-add-an-extension-to-simplicity-studio)

[3.1 SixG301 (SIMG301 / BRD4407A) Non-Secure and Secure flash regions](#31-sixg301-simg301-brd4407a-non-secure-and-secure-flash-regions)

[4. Generate an example project](#4-generate-an-example-project)

[5. Edit the post-build steps](#5-edit-the-post-build-steps)

[6. Add the source code to the project](#6-add-the-source-code-to-the-project)

[7. Integrate code into the project](#7-integrate-code-into-the-project)

[8. Revision history](#8-revision-history)

## Table of pictures

[Figure 1 Adding Extension to SDK](#figure-1-adding-extension-to-sdk)

[Figure 2 Browse to extension location](#figure-2-browse-to-extension-location)

[Figure 3 Create new project](#figure-3-create-new-project)

[Figure 4 Example Project Selection](#figure-4-example-project-selection)

[Figure 5 Target Device Selection](#figure-5-target-device-selection)

[Figure 6 Project Configuration](#figure-6-project-configuration)

[Figure 7 Project generation in workspace](#figure-7-project-generation-in-workspace)

[Figure 8 Build Project](#figure-8-build-project)

[Figure 9 CRC-16 and CRC-32 scripts](#figure-9-crc-16-and-crc-32-scripts)

[Figure 10 Output command from the Post-build Steps](#figure-10-output-command-from-the-post-build-steps)

[Figure 11 Result after Post-build complete](#figure-11-result-after-post-build-complete)

[Figure 12 Components support library IEC60730](#figure-12-components-support-library-iec60730)

[Figure 13 Add source code library IEC60730](#figure-13-add-source-code-library-iec60730)

[Figure 14 Assembly code algorithm MARCHC for GCC compiler](#figure-14-assembly-code-algorithm-marchc-for-gcc-compiler)

[Figure 15 Flow chart of the library IEC60730](#figure-15-flow-chart-of-the-library-iec60730)

[Figure 16 Demo OEM files integrated with Library IEC60730](#figure-16-demo-oem-files-integrated-with-library-iec60730)

[Figure 17 Configuration for watchdog module](#figure-17-configuration-for-watchdog-module)

[Figure 18 Configuration for system clock module](#figure-18-configuration-for-system-clock-module)

## 1. Background

IEC 60730 is a safety standard used in household appliances. It defines diagnostic methods that help ensure safe device operation. This library provides tests for CPU registers, variable memory, invariable memory, program counter, clock, and interrupts.

At the time of this writing, the IEC60730 Library SDK Extension **v2.4.0** has been tested on EFR32MG26 and Series 3 **SixG301 (SIMG301 / BRD4407A)** devices using GNU Arm Embedded Toolchain **14.2** with Simplicity SDK (SSDK) **2026.6.2**. The runtime library version reported by `SL_IEC60730_LIBRARY_VERSION` remains **2.0.1**; only the SDK Extension package version is **2.4.0**.

## 2. Install the required software

Install [SRecord](https://srecord.sourceforge.net/) to calculate CRC values for Flash images.

- **Windows:** download the installer from the SRecord site and run it.
- **Ubuntu / Debian:**

```sh
sudo apt update
sudo apt install srecord
```

## 3. Add an extension to Simplicity Studio

The IEC60730 safety library is delivered as a Simplicity Studio SDK extension. The validated environment is:

- Ubuntu 24.04
- Simplicity Studio 6
- Simplicity SDK (SSDK) 2026.6.2
- GNU Arm Embedded Toolchain 14.2

> [!NOTE]
> **SLT supports Simplicity SDK (SimSDK) 2026.6.2** clone/setup (`make bootstrap` / `recipe.toml`).

**Install Simplicity SDK 2026.6.2 in Studio:** after installing [Simplicity Studio 6](https://www.silabs.com/software-and-tools/simplicity-studio?tab=getting-started), use `PACKAGES > PACKAGE MANAGER > Simplicity SDKs > Add New SDK > Simplicity SDK 2026.6.2`.

To add the IEC60730 extension: `SETTINGS > SDKs > <selected SDK> > Add Extension`.

![Figure 1 Adding Extension to SDK](./images/figure_1_adding_extension_to_sdk.png)
###### Figure 1 Adding Extension to SDK


Press `Browse` to find the directory of this extension. Then choose the folder that has the file name `iec60730.slce`. Simplicity Studio will detect SDK extensions automatically. Click `OK` then `Apply and Close`.

![ Figure 2 Browse to extension location](./images/figure_2_brows_to_extension_location.png)
###### Figure 2 Browse to extension location

## 3.1 SixG301 (SIMG301 / BRD4407A) Non-Secure and Secure flash regions

Series 3 **SixG301** uses TrustZone. Flash is accessed through **two address views** of the same physical memory:

| Security view | Flash start | Typical workflow |
| --- | --- | --- |
| Non-Secure (NS) | `0x01000000` | Default demo / test builds; CRC post-build and `FLASH_REGIONS_TEST` for `brd4407a` |
| Secure (S) | `0x11000000` | Secure-peripheral / TrustZone-aware builds (`TEST_SECURE_PERIPHERALS_ENABLE=ON`) |

**When integrating or testing on SixG301:**

- Point IMC / CRC region starts at the alias that matches the binary you flash (NS vs S). Do not mix `0x01000000` CRC with a Secure image linked at `0x11000000`.
- Integration and unit test scripts take a single `FLASH_REGIONS_TEST` start; Makefile defaults `brd4407a` / `SIMG301` to `0x01000000`. Override to `0x11000000` for Secure runs.
- Build outputs and listings use `NS/` or `S/` directories—keep debugger and `LST_PATH` on the matching tree.
- Series 3 VMC integration tests regenerate both an NS VMC support project and a Secure library project; keep those autogen trees isolated.

## 4. Generate an example project

Before using Simplicity Studio to generate the project, you need to add the IEC60730 extension. Please remember the following text:

> This extension provides an IEC60730 demo project for EFR32MG26 devices (and Series 3 SixG301 / BRD4407A test coverage in extension v2.4.0).

The project-generation workflow for EFR32MG26 devices is shown below:

![Figure 3 Create new project](./images/figure_3_create_new_project.png)
######  Figure 3 Create new project

To create a new Simplicity Studio® 6 (SSv6) project, follow these three dialog steps:

- Target, SDK, and Toolchain

- Examples

- Configuration

An indicator at the top of the dialog will show you your current position in the process. You can click `Back` at any time to return to a previous dialog if you need to make changes.

In `Example Project Selection`, use the checkboxes or keywords to find the example of interest. To create a radio board example IEC60730 Demo, search the keyword `iec60730` in the search box, related examples will show. Choose `IEC60730 Example Demo`. Click `create`

![Figure 4 Example Project Selection](./images/figure_4_example_project_selection.png)
###### Figure 4 Example Project Selection

In Target Device, select the target device for the project. For this example, choose `brd4121a`, then click `Next`.
<br>

![Figure 5 Target Device Selection](./images/figure_5_target_device_selection.png)
###### Figure 5 Target Device Selection

In `Project Configuration Selection`, rename your project and choose its location if you want. For the three selections under `Copy contents`, you can choose any of the selections you want.

![Figure 6 Project Configuration](./images/figure_6_project_configuration.png)
###### Figure 6 Project Configuration

Once you finish project creation, the Simplicity IDE perspective opens. There may be a slight delay in the initial configuration.

The project typically opens `README tab`, which contains an example project description, and `OVERVIEW tab`.

![Figure 7 Project generation in workspace](./images/figure_7_project_generation_in_workspace.png)
###### Figure 7 Project generation in workspace

For building the project, select `Open in VS Code` to synchronize the project with Visual Studio Code. Then, open the Extensions view in VS Code and install the `Simplicity Studio for VS Code` extension. After installation, click the hammer icon to build the project, or right-click the project and select Build Project.

![Figure 8 Build Project](./images/figure_8_build_project.png)
###### Figure 8 Build Project


## 5. Edit the post-build steps

By default, after building the project, firmware files in `*.bin`, `*.hex`, and `*.s37` formats will be created.

Modify the post-build steps so new firmware images are generated with a CRC value written into FLASH at the `check_sum` symbol. Scripts `sl_iec60730_cal_crc16.sh` and `sl_iec60730_cal_crc32.sh` produce `*_crc16` / `*_crc32` images (documented generically as `*_crcNN`). They run on Windows and Ubuntu and live under `iec60730_<version>/lib/crc/`.

![Figure 9 CRC-16 and CRC-32 scripts](./images/figure_9_crc_16_and_crc_32_scripts.png)
###### Figure 9 CRC-16 and CRC-32 scripts

Detailed parameters are described in [Support calculate CRC](./support_calculate_crc.md).

> **Important — customer notice (CRC-16 production path)**
>
> When **`SL_IEC60730_CRC_DEBUG_ENABLE` is disabled (`0`)** and **`SL_IEC60730_USE_CRC_32_ENABLE` is disabled (`0`)** (default CRC-16 mode in `config/sl_iec60730_config.h`):
>
> 1. The post-build step **must** run `sl_iec60730_cal_crc16.sh` so a `*_crc16` image is generated with the reference CRC stored at `check_sum`.
> 2. You **must flash** the `*_crc16` firmware (`*.bin` / `*.hex` / `*.s37`), **not** the plain image without the CRC suffix.
> 3. The address list passed to the script **must match** the Flash regions used at runtime in OEM IMC configuration (for example in `oem_iec60730.c`). Otherwise runtime `iec60730_ref_crc` and stored `SL_IEC60730_REF_CRC` (`check_sum`) will differ and IMC POST/BIST will fail.
>
> - If `SL_IEC60730_USE_CRC_32_ENABLE` is enabled (`1`), use `sl_iec60730_cal_crc32.sh` and flash `*_crc32` instead.
> - If `SL_IEC60730_CRC_DEBUG_ENABLE` is enabled (`1`), IMC compares against the runtime-calculated reference and does not require a matching stored `check_sum`; the CRC post-build image is still recommended for production builds.

### Studio-style example (GCC)

Single continuous region (start address to `check_sum`):

```bash
arm-none-eabi-objdump -t -h -d -S '${BuildArtifactFileBaseName}.axf' >'${BuildArtifactFileBaseName}.lst' && bash ${ProjDirPath}/iec60730_2.4.0/lib/crc/sl_iec60730_cal_crc16.sh ${BuildArtifactFileBaseName} "<path_build_dir>" "<path_srecord_bin>" GCC "0x8000000"
```

Multiple regions (must match OEM Flash IMC regions; demo GCC offsets example):

```bash
arm-none-eabi-objdump -t -h -d -S '${BuildArtifactFileBaseName}.axf' >'${BuildArtifactFileBaseName}.lst' && bash ${ProjDirPath}/iec60730_2.4.0/lib/crc/sl_iec60730_cal_crc16.sh ${BuildArtifactFileBaseName} "<path_build_dir>" "<path_srecord_bin>" GCC "0x8000000 0x8000050 0x80000a0 0x80000f0 0x8000140 0x8000190"
```

SixG301 Non-Secure single-region example (use `0x11000000` when the image is Secure):

```sh
arm-none-eabi-objdump -t -h -d -S '${BuildArtifactFileBaseName}.axf' >'${BuildArtifactFileBaseName}.lst' && bash ${ProjDirPath}/iec60730_2.4.0/lib/crc/sl_iec60730_cal_crc16.sh ${BuildArtifactFileBaseName} "<path_build_dir>" "<path_srecord_bin>" GCC "0x01000000"
```

These six addresses are **three start/end pairs**. They come from the demo OEM table in `oem_iec60730.c` (`OEM_FLASH_OFFSET = 20` words → `0x50` bytes per region, with one-region gaps). See **Section 7.2** for the OEM code to modify and why multiple regions are used.

![Figure 10 Output command from the Post-build Steps](./images/figure_10_add_the_command_to_post_build_steps.png)
###### Figure 10 Output command from the Post-build Steps

### Add post-build CRC (CMake)

Apply CRC post-build in `cmake_gcc/CMakeLists.txt`. Append to the existing `POST_BUILD` (after `.s37` / `.hex` / `.bin`). Do **not** wrap the CRC invocation in `bash -c "..."` — nested quotes break under Windows `cmd.exe`. On Windows, `bash` must be available (MSYS / MinGW / Cygwin / Git Bash).

Example for CRC-16 (`SL_IEC60730_USE_CRC_32_ENABLE` disabled), multi-region list aligned with the demo OEM Flash IMC regions:

```cmake
add_custom_command(TARGET iec60730_demo
    POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} ${OBJCOPY_SREC_CMD} "$<TARGET_FILE:iec60730_demo>" "$<TARGET_FILE_DIR:iec60730_demo>/$<TARGET_FILE_BASE_NAME:iec60730_demo>.s37"
    COMMAND ${CMAKE_OBJCOPY} ${OBJCOPY_IHEX_CMD} "$<TARGET_FILE:iec60730_demo>" "$<TARGET_FILE_DIR:iec60730_demo>/$<TARGET_FILE_BASE_NAME:iec60730_demo>.hex"
    COMMAND ${CMAKE_OBJCOPY} ${OBJCOPY_BIN_CMD}  "$<TARGET_FILE:iec60730_demo>" "$<TARGET_FILE_DIR:iec60730_demo>/$<TARGET_FILE_BASE_NAME:iec60730_demo>.bin"
    # .lst + CRC-16 (*_crc16.bin/hex/s37). Use bash on Windows (MSYS/MinGW/Cygwin).
    COMMAND ${CMAKE_OBJDUMP} -t -h -d -S "$<TARGET_FILE:iec60730_demo>" > "$<TARGET_FILE_DIR:iec60730_demo>/$<TARGET_FILE_BASE_NAME:iec60730_demo>.lst"
    COMMAND bash "${CMAKE_CURRENT_LIST_DIR}/../iec60730_2.4.0/lib/crc/sl_iec60730_cal_crc16.sh"
            "$<TARGET_FILE_BASE_NAME:iec60730_demo>"
            "$<TARGET_FILE_DIR:iec60730_demo>"
            "C:/Program Files/srecord/bin"
            GCC
            "0x8000000 0x8000050 0x80000a0 0x80000f0 0x8000140 0x8000190"
)
```

For a single continuous Flash range, replace the last argument with `"0x8000000"` and set OEM IMC to one region from `SL_IEC60730_ROM_START` to `SL_IEC60730_ROM_END`.

Use `sl_iec60730_cal_crc32.sh` when `SL_IEC60730_USE_CRC_32_ENABLE` is enabled. On Linux, pass `""` for the srecord path field. After a successful post-build, flash `*_crc16.*` or `*_crc32.*`, not the plain image.

> **Note**
>
>- **Required when `SL_IEC60730_CRC_DEBUG_ENABLE` is `0` and `SL_IEC60730_USE_CRC_32_ENABLE` is `0`:** run `sl_iec60730_cal_crc16.sh` in post-build and flash `<project_name>_crc16` (`*.bin` / `*.hex` / `*.s37`). The plain image does not contain a valid reference CRC at `check_sum`, so IMC will fail.
>
>- Keep the script address list identical to the Flash regions configured for IMC in your OEM code.
>
>- If, during project configuration, you choose **Link to SDK and Copy Project Structures** or **Link to Source**, copy `sl_iec60730_cal_crc16.sh` or `sl_iec60730_cal_crc32.sh` into the `lib/crc` folder of your project directory (or point the CMake path at `iec60730_<version>/lib/crc/`).
>
>- After the build completes, Post-build creates `<project_name>_crc16` or `<project_name>_crc32` files with extensions `*.bin`, `*.hex`, and `*.s37`.
---

![Figure 11 Result after Post-build complete](./images/figure_11_result_after_post_build_complete.png)
###### Figure 11 Result after Post-build complete

## 6. Add the source code to the project

After the SDK extension is added, Simplicity Studio exposes components that add IEC60730 library sources (`*.c`, `*.s`) to the project:

![Figure 12 Components support library IEC60730](./images/figure_12_components_support_library_iec60730.png)
###### Figure 12 Components support library IEC60730

When you install these components, the source code library IEC60730 will be added. For example:

![Figure 13 Add source code library IEC60730](./images/figure_13_add_source_code_library_iec60730.png)
######  Figure 13 Add source code library IEC60730

![Figure 14 Assembly code algorithm MARCHC for GCC compiler](./images/figure_14_assembly_code_alorithm_marchc_for_gcc_compiler.png)
###### Figure 14 Assembly code algorithm MARCHC for GCC compiler

## 7. Integrate code into the project

The IEC60730 library has two main test phases: Power-On Self-Test (POST) and Built-In Self-Test (BIST). Figure 15 shows the basic integration flow in an application.

![Figure 15 Flow chart of the library IEC60730](./images/figure_15_flow_chart_of_the_lib_iec60730.png)
###### Figure 15 Flow chart of the library IEC60730

The demo provides an `oem` folder (Original Equipment Manufacturer glue code) that integrates with the library according to that flow.

![Figure 16 Demo OEM files integrated with Library IEC60730](./images/figure_16_demo_oem_files_intergrade_with_lib_iec.png)
###### Figure 16 Demo OEM files integrated with Library IEC60730

To use your own OEM code instead of the demo files, follow the steps below.

### 1. Declare and initialize IEC60730 variables

Refer to `oem_iec60730_init` in `oem_iec60730.c`.

```sh
sl_iec60730_vmc_test_multiple_regions_t oem_vmc_test;
sl_iec60730_imc_test_multiple_regions_t oem_imc_test __CLASSB_RAM;
sl_iec60730_irq_cfg_t oem_irq_config;
```


These three variables are used for interrupt, invariable memory check and variable memory check.

### 2. To perform an invariable memory check, configure OEM Flash regions (must match post-build CRC script)

The IEC60730 library uses CRC for Flash (IMC). CRC can use GPCRC hardware or software via:

```c
#define SL_IEC60730_CRC_USE_SW_ENABLE
```

If hardware CRC is used, initialize GPCRC before the Flash test.

The library supports two methods:

- **Single continuous region:** from a Flash start address to `check_sum` (`SL_IEC60730_ROM_END`).
- **Multiple discontinuous regions:** start/end pairs for each area to protect (gaps between regions are **not** included in the CRC).

#### Why the demo uses multiple regions

The demo configures **three** Flash regions (not the full image) to show how IMC can protect **selected** Flash ranges when code or data is split (for example several application/image sections with unused gaps between them). That matches the multi-region capability described in the IMC library documentation.

In the demo, `OEM_FLASH_OFFSET` is counted in **`uint32_t` pointer units**. For GCC, `OEM_FLASH_OFFSET = 20` → each region is `20 × 4 = 80` bytes (`0x50`). Regions are placed with a one-region gap between them so the CRC deliberately skips the hole:

| Region | Start | End (exclusive) | Size |
| -- | -- | -- | -- |
| 0 | `0x08000000` | `0x08000050` | `0x50` |
| 1 | `0x080000A0` | `0x080000F0` | `0x50` |
| 2 | `0x08000140` | `0x08000190` | `0x50` |

Gaps `0x08000050`–`0x080000A0` and `0x080000F0`–`0x08000140` are **not** CRC’d. The post-build address list is therefore:

`0x8000000 0x8000050 0x80000a0 0x80000f0 0x8000140 0x8000190`

(start0 end0 start1 end1 start2 end2).

#### OEM code you must modify — `oem/src/oem_iec60730.c`

Highlight and edit these symbols so runtime IMC matches your product Flash map **and** Section 5 post-build script arguments:

```c
/* --- MODIFY: number of Flash IMC regions --- */
#define OEM_NUM_FLASH_REGIONS_CHECK   3

#if defined(__GNUC__)
/* --- MODIFY: region size in uint32_t words (20 words = 0x50 bytes) --- */
#define OEM_FLASH_OFFSET              20
#elif defined(__ICCARM__)
#define OEM_FLASH_OFFSET              80   /* IAR demo uses byte offsets in casts below */
#endif

#if defined(__GNUC__)
/* --- MODIFY: Flash IMC regions (must match CRC script address list) --- */
const sl_iec60730_imc_test_region_t oem_imc_region_test[OEM_NUM_FLASH_REGIONS_CHECK] =
{ { .start = SL_IEC60730_ROM_START, .end = SL_IEC60730_ROM_START + OEM_FLASH_OFFSET },
  { .start = SL_IEC60730_ROM_START + 2 * OEM_FLASH_OFFSET, .end = SL_IEC60730_ROM_START + 3 * OEM_FLASH_OFFSET },
  { .start = SL_IEC60730_ROM_START + 4 * OEM_FLASH_OFFSET, .end = SL_IEC60730_ROM_START + 5 * OEM_FLASH_OFFSET } };
#endif
```

Wire the table in `oem_iec60730_init()`:

```c
oem_imc_param.gpcrc = SL_IEC60730_DEFAULT_GPRC;
oem_imc_test.region = oem_imc_region_test;
oem_imc_test.number_of_test_regions = OEM_NUM_FLASH_REGIONS_CHECK;
sl_iec60730_imc_init(&oem_imc_param, &oem_imc_test);
```

**Single continuous region alternative** (script argument `"0x8000000"` only):

```c
#define OEM_NUM_FLASH_REGIONS_CHECK   1

const sl_iec60730_imc_test_region_t oem_imc_region_test[OEM_NUM_FLASH_REGIONS_CHECK] =
{ { .start = SL_IEC60730_ROM_START, .end = SL_IEC60730_ROM_END } };
```

The reference CRC is written at `check_sum` by the post-build script (Section 5). Flash the `*_crc16` / `*_crc32` image so runtime IMC can compare against `SL_IEC60730_REF_CRC`.

### 3. Configure watchdog testing

These settings select which watchdog units are checked. The library does **not** initialize the watchdog hardware; the application must do that.

![Figure 17 Configuration for watchdog module](./images/figure_17_configuration_for_watchdog_module.png)
###### Figure 17 Configuration for watchdog module

Enable watchdog testing with:

```c
#define SL_IEC60730_WDOG0_ENABLE
#define SL_IEC60730_WDOG1_ENABLE
```

If neither macro is enabled, the build reports that watchdog checking is not enabled.

- To clear reset-cause flags in the `RSTCAUSES` register after watchdog testing completes, enable `#define SL_IEC60730_RSTCAUSES_CLEAR_ENABLE` (enabled in the demo).
- Place the static variable `iec60730_watchdog_count` in a section that survives startup, for example `.ram_no_clear`.
- Place the global variable `iec60730_watchdog_state` in `.ram_no_clear` as well. On Series 2 devices, enable `#define SL_IEC60730_SAVE_STAGE_ENABLE` to store `iec60730_watchdog_state` in backup RAM (disabled by default). Select the BURAM register with `SL_IEC60730_BURAM_IDX` (default `0x0UL`).

### 4. Steps required before calling `sl_iec60730_post`

- Configure clocks for the timers. See `oem_iec60730_init_device.c` in the demo.
- Create two timers with recommended 10 ms and 100 ms interrupt periods to exercise the clock and clock-switch checks. See `oem_iec60730_timer.c`. If you change those periods, also update the related `IEC60730_SYS_CLK` configuration:

![Figure 18 Configuration for system clock module](./images/figure_18_configuration_for_system_clock_module.png)
###### Figure 18 Configuration for system clock module

### 5. Variable memory check

The library uses MarchC and MarchXC algorithms and supports:

- A single RAM region from a user-specified start address to the end of RAM
- Multiple RAM regions defined by start/end address pairs

See `oem_iec60730.c` for details.

### 6. Program-counter flags before `sl_iec60730_bist`

Before calling `sl_iec60730_bist`, update `sl_iec60730_program_counter_check`. The library sets some flags itself, including `IEC60730_VMC_COMPLETE`, `IEC60730_IMC_COMPLETE`, `IEC60730_CPU_CLOCKS_COMPLETE`, and `IEC60730_INTERRUPT_COMPLETE`.

Other flags (`IEC60730_GPIO_COMPLETE`, `IEC60730_ANALOG_COMPLETE`, and similar) must be set by application-specific tests. For checks you do not implement, still set the corresponding complete flags so the program-counter check can pass.

Typical demo pattern:

```c
sl_iec60730_program_counter_check |= IEC60730_GPIO_COMPLETE
                                  | IEC60730_ANALOG_COMPLETE
                                  | IEC60730_OEM0_COMPLETE
                                  | IEC60730_OEM1_COMPLETE
                                  | IEC60730_OEM2_COMPLETE
                                  | IEC60730_OEM3_COMPLETE
                                  | IEC60730_OEM4_COMPLETE
                                  | IEC60730_OEM5_COMPLETE
                                  | IEC60730_OEM6_COMPLETE
                                  | IEC60730_OEM7_COMPLETE;
```

- The demo communications test sets `IEC60730_COMMS_COMPLETE` itself.
- Call `sl_iec60730_bist` from a periodic task or from a main `while (1)` loop.

### 7. Increment IRQ counters

Increment the IRQ counter each time the monitored interrupt fires. See `oem_irq_exec_count_tick` in the demo:

```c
void TIMER0_IRQHandler(void)
{
  /* ... */
  oem_irq_exec_count_tick();
}

void oem_irq_exec_count_tick(void)
{
  oem_irq_exec_count[0]++;
}
```

### 8. Implement `sl_iec60730_safe_state`

Implement `sl_iec60730_safe_state` to handle detected faults. See `oem_iec60730_functions.c` for a reference. After generating the demo, you can add application logic in `app.c` / `app.h`.

## 8. Revision history

| Revision | Date | Description |
| -- | -- | -- |
| 0.1.0 | Oct 2021 | Initial Revision |
| 0.2.0 | Nov 2021 | Section 7: Added description for Watchdog |
| 0.3.0 | Mar 2023 | Remove Section 8. |
| 0.4.0 | Apr 2023 | Update document |
| 1.0.0 | Sep 2023 | Section 1: Added mention aboutEFM32PG22 and EFR32xG22devices. |
| 1.1.0 | June 2024 | Adding Section 3 and Section 4 for support creates a Library Extension Updated other sections for suit with the released package EFR32xG12 and EFR32xG24 devices. |
| 2.0.0 | Nov 2024 | Rewrite the documentation by the re-factory code of the library support device EFR32MG families. |
| 2.1.0 | Aug 2026 | Update the documentation to reflect the extension configuration changes that add support for the EFR32FG23 device family. |
| 2.2.0 | Sep 2026 | SDK Extension packaging release (library runtime version remains 2.0.0). Support for EFR32BG21 and EFR32BG24 devices. Added dual SDK support for Gecko SDK (GSDK) 4.5.0 and Simplicity SDK (SSDK) 2026.6.0. Added SDK profile switching, unit test, and integration test support. Documented that SLT provides Simplicity SDK 2026.6.0 clone/setup, while GSDK 4.5.0 is maintained on GitHub and resolved separately. |
| 2.3.0 | Oct 2026 | Update the documentation to reflect the extension configuration changes that add support for the EFR32MG26 device family and Simplicity SDK 2026.6.0. |
| 2.4.0 | Dec 2026 | Align extension packaging with Simplicity SDK 2026.6.2. Document Series 3 SixG301 (SIMG301 / BRD4407A) support and Non-Secure (`0x01000000`) / Secure (`0x11000000`) flash address views for CRC and TrustZone testing. Runtime library remains 2.0.1. |

