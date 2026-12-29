/***************************************************************************/ /**
 * @file  integration_test_common.c
 * @brief Integration test init
 *******************************************************************************
 * # License
 * <b>Copyright 2025 Silicon Laboratories Inc. www.silabs.com</b>
 *******************************************************************************
 *
 * SPDX-License-Identifier: LicenseRef-MSLA
 *
 * The licensor of this software is Silicon Laboratories Inc. Your use of this
 * software is governed by the terms of the Silicon Labs Master Software License
 * Agreement (MSLA) available at
 * www.silabs.com/about-us/legal/master-software-license-agreement
 * By installing, copying or otherwise using this software, you agree to the
 * terms of the MSLA.
 *
 ******************************************************************************/

#include "integration_test_common.h"

#if (_SILICON_LABS_32B_SERIES < 3)
// Watchdog config
const WDOG_Init_TypeDef integration_test_wdog0_init  = WDOG_INIT_DEFAULT;
const WDOG_Init_TypeDef integration_test_wdog1_init = WDOG_INIT_DEFAULT;
// Timer config
const TIMER_Init_TypeDef integration_test_timer_10ms_config    = TIMER_INIT_TEST_10MS;
const LETIMER_Init_TypeDef integration_test_timer_100ms_config = TIMER_INIT_TEST_100MS;
#else
#if defined(TIMER_CFG_CLKSEL_PRESCEM01GRPACLK)
#define INTEGRATION_TEST_TIMER_CFG_CLKSEL TIMER_CFG_CLKSEL_PRESCEM01GRPACLK
#elif defined(TIMER_CFG_CLKSEL_PRESCHFPERCLK)
#define INTEGRATION_TEST_TIMER_CFG_CLKSEL TIMER_CFG_CLKSEL_PRESCHFPERCLK
#else
#define INTEGRATION_TEST_TIMER_CFG_CLKSEL TIMER_CFG_CLKSEL_DEFAULT
#endif

static void integration_test_timer_wait_ready(TIMER_TypeDef *timer)
{
#if defined(TIMER_EN_DISABLING)
  while ((timer->EN & TIMER_EN_DISABLING) != 0U) {
  }
#else
  (void) timer;
#endif
}

static void integration_test_timer_wait_sync(TIMER_TypeDef *timer)
{
  while (((timer->EN & TIMER_EN_EN) != 0U)
         && ((timer->STATUS & _TIMER_STATUS_SYNCBUSY_MASK) != 0U)) {
  }
}

static void integration_test_letimer_wait_ready(LETIMER_TypeDef *letimer)
{
#if defined(LETIMER_EN_DISABLING)
  while ((letimer->EN & LETIMER_EN_DISABLING) != 0U) {
  }
#else
  (void) letimer;
#endif
}

static void integration_test_letimer_wait_sync(LETIMER_TypeDef *letimer)
{
  while ((letimer->SYNCBUSY & _LETIMER_SYNCBUSY_MASK) != 0U) {
  }
}

/* Same fields as WDOG_INIT_DEFAULT: period 256k, every other CFG bit clear, then enable. */
static void integration_test_wdog_init_default(WDOG_TypeDef *wdog)
{
#if defined(WDOG_HAS_SET_CLEAR)
  wdog->EN_CLR = WDOG_EN_EN;
#else
  wdog->EN &= ~WDOG_EN_EN;
#endif
#if defined(WDOG_EN_DISABLING)
  while ((wdog->EN & WDOG_EN_DISABLING) != 0U) {
  }
#endif
  wdog->CFG = WDOG_CFG_PERSEL_SEL8;
#if defined(WDOG_HAS_SET_CLEAR)
  wdog->EN_SET = WDOG_EN_EN;
#else
  wdog->EN |= WDOG_EN_EN;
#endif
}

static void integration_test_wdog_disable(WDOG_TypeDef *wdog)
{
#if defined(WDOG_HAS_SET_CLEAR)
  wdog->EN_CLR = WDOG_EN_EN;
#else
  wdog->EN &= ~WDOG_EN_EN;
#endif
#if defined(WDOG_EN_DISABLING)
  while ((wdog->EN & WDOG_EN_DISABLING) != 0U) {
  }
#endif
}
#endif

void nvic_init(void)
{
  // One Group Priority
  NVIC_SetPriorityGrouping(7);
  /* Timer 0 */
  NVIC_SetPriority(TIMER0_IRQn, 1);
  NVIC_EnableIRQ(TIMER0_IRQn);
  /* LETIMER 0 */
  NVIC_SetPriority(LETIMER0_IRQn, 1);
  NVIC_EnableIRQ(LETIMER0_IRQn);
}

/* Function Definition */
void integration_test_init(void)
{
  integration_test_clock_config();
  nvic_init();
#if (_SILICON_LABS_32B_SERIES < 3)
#if defined(_RMU_CTRL_PINRMODE_MASK)
  RMU_ResetControl(rmuResetWdog, rmuResetModeExtended);
#endif // defined(_RMU_CTRL_PINRMODE_MASK)
#if (defined(WDOG0) && (SL_IEC60730_WDOG0_ENABLE == 1))
  WDOGn_Init(SL_IEC60730_WDOG_INST(0), &integration_test_wdog0_init);
#endif
#if (defined(WDOG1) && (SL_IEC60730_WDOG1_ENABLE == 1))
  WDOGn_Init(SL_IEC60730_WDOG_INST(1), &integration_test_wdog1_init);
#endif
#else
#if (defined(WDOG0) && (SL_IEC60730_WDOG0_ENABLE == 1))
  integration_test_wdog_init_default(SL_IEC60730_WDOG_INST(0));
#endif
#if (defined(WDOG1) && (SL_IEC60730_WDOG1_ENABLE == 1))
  integration_test_wdog_init_default(SL_IEC60730_WDOG_INST(1));
#endif
#endif
  CORE_ATOMIC_IRQ_ENABLE();
}

void integration_test_deinit(void)
{
  /* Disable watchdog timer */
#if (_SILICON_LABS_32B_SERIES >= 3)
#if (defined(WDOG0) && (SL_IEC60730_WDOG0_ENABLE == 1))
  integration_test_wdog_disable(SL_IEC60730_WDOG_INST(0));
#endif
#if (defined(WDOG1) && (SL_IEC60730_WDOG1_ENABLE == 1))
  integration_test_wdog_disable(SL_IEC60730_WDOG_INST(1));
#endif
#else
#if (defined(WDOG0) && (SL_IEC60730_WDOG0_ENABLE == 1))
  WDOGn_Enable(SL_IEC60730_WDOG_INST(0), false);
#endif
#if (defined(WDOG1) && (SL_IEC60730_WDOG1_ENABLE == 1))
  WDOGn_Enable(SL_IEC60730_WDOG_INST(1), false);
#endif
#endif
}

/* Clock configuration */
void integration_test_clock_config(void)
{
#if (_SILICON_LABS_32B_SERIES >= 3)
#if defined(CMU_EM01GRPACLKCTRL_CLKSEL_FSRCO)
  CMU->EM01GRPACLKCTRL = CMU_EM01GRPACLKCTRL_CLKSEL_FSRCO;
#endif
#if defined(CMU_EM23GRPACLKCTRL_CLKSEL_LFRCO)
  CMU->EM23GRPACLKCTRL = CMU_EM23GRPACLKCTRL_CLKSEL_LFRCO;
#endif
#if defined(CMU_WDOG0CLKCTRL_CLKSEL_LFRCO)
  CMU->WDOG0CLKCTRL = CMU_WDOG0CLKCTRL_CLKSEL_LFRCO;
#endif

#if defined(CMU_HAS_SET_CLEAR)
  CMU->CLKEN0_SET = CMU_CLKEN0_TIMER0
                    | CMU_CLKEN0_LETIMER0
#if defined(CMU_CLKEN0_GPCRC0)
                    | CMU_CLKEN0_GPCRC0
#elif defined(CMU_CLKEN0_GPCRC)
                    | CMU_CLKEN0_GPCRC
#endif
                    | CMU_CLKEN0_BURAM;
#if (defined(WDOG0) && (SL_IEC60730_WDOG0_ENABLE == 1))
  CMU->CLKEN0_SET = CMU_CLKEN0_WDOG0;
#endif
#if (defined(WDOG1) && (SL_IEC60730_WDOG1_ENABLE == 1))
  CMU->CLKEN1_SET = CMU_CLKEN1_WDOG1;
#endif
#else
  CMU->CLKEN0 |= CMU_CLKEN0_TIMER0
                 | CMU_CLKEN0_LETIMER0
#if defined(CMU_CLKEN0_GPCRC0)
                 | CMU_CLKEN0_GPCRC0
#elif defined(CMU_CLKEN0_GPCRC)
                 | CMU_CLKEN0_GPCRC
#endif
                 | CMU_CLKEN0_BURAM;
#if (defined(WDOG0) && (SL_IEC60730_WDOG0_ENABLE == 1))
  CMU->CLKEN0 |= CMU_CLKEN0_WDOG0;
#endif
#if (defined(WDOG1) && (SL_IEC60730_WDOG1_ENABLE == 1))
  CMU->CLKEN1 |= CMU_CLKEN1_WDOG1;
#endif
#endif
#else
#if (_SILICON_LABS_32B_SERIES_2_CONFIG >= 1)
  /* System clock is default FSRCO - 20Mhz */
  /* Watchdog and LETIMER clock use LFRCO - 32Khz (do not rely on LFXO /
   * clock_manager DEFAULT_LF, which breaks watchdog POST under Simplicity SDK). */
  /* FSRCO clocks for timers at fixed 20Mhz */
  CMU_ClockSelectSet(cmuClock_TIMER0, cmuSelect_FSRCO);

  CMU_ClockSelectSet(cmuClock_LETIMER0, cmuSelect_LFRCO);

#if (_SILICON_LABS_32B_SERIES_2_CONFIG > 1)
  CMU_ClockEnable(cmuClock_TIMER0, true);
  CMU_ClockEnable(cmuClock_LETIMER0, true);
  CMU_ClockEnable(cmuClock_FSRCO, true);
  CMU_ClockEnable(cmuClock_LFRCO, true);
#if (defined(WDOG0) && (SL_IEC60730_WDOG0_ENABLE == 1))
  CMU_ClockSelectSet(cmuClock_WDOG0, cmuSelect_LFRCO);
  CMU_ClockEnable(cmuClock_WDOG0, true);
#endif
#if (defined(WDOG1) && (SL_IEC60730_WDOG1_ENABLE == 1))
  CMU_ClockSelectSet(cmuClock_WDOG1, cmuSelect_LFRCO);
  CMU_ClockEnable(cmuClock_WDOG1, true);
#endif
  CMU_ClockEnable(cmuClock_GPCRC, true);
  CMU_ClockEnable(cmuClock_BURAM, true);
#endif
#else
  /* System clock is default HFRCO - 19Mhz */
  /* Watchdog clock is default LFRCO - 32Khz */
  /* FSRCO clocks for timers at 19Mhz */
  CMU_ClockEnable(cmuClock_HFPER, true);
  CMU_ClockEnable(cmuClock_TIMER0, true);
/* Enable Low energy Peripherals clock */
#if defined(CMU_HFCORECLKEN0_LE)
  CMU_ClockEnable(cmuClock_HFLE, true);
#else
  CMU->HFBUSCLKEN0 |= (CMU_HFBUSCLKEN0_LE & _CMU_HFBUSCLKEN0_MASK);
#endif

  /* LFACLK clock is selected as LFRCO */
  CMU_ClockSelectSet(cmuClock_LFA, cmuSelect_LFRCO);
  /* Enable clock for LETIMER0 as LFRCO - 32.768 kHz*/
  CMU_ClockEnable(cmuClock_LETIMER0, true);
  /* Enable clock of CRC */
  CMU_ClockEnable(cmuClock_GPCRC, true);
#endif
#endif
}

/* Init timer test */
void integration_test_timers_init(void)
{
#if (_SILICON_LABS_32B_SERIES >= 3)
  /* UP, prescaled EM01GRPACLK, DIV4. CTRL is written while the timer is enabled. */
  TIMER_10MS->EN_CLR = TIMER_EN_EN;
  integration_test_timer_wait_ready(TIMER_10MS);
  TIMER_10MS->CFG = TIMER_CFG_MODE_UP | INTEGRATION_TEST_TIMER_CFG_CLKSEL | TIMER_CFG_PRESC_DIV4;
  TIMER_10MS->EN_SET = TIMER_EN_EN;
  TIMER_10MS->CNT = _TIMER_CNT_RESETVALUE;
  TIMER_10MS->CTRL = _TIMER_CTRL_RESETVALUE;
  integration_test_timer_wait_sync(TIMER_10MS);
  TIMER_10MS->EN_CLR = TIMER_EN_EN;
  integration_test_timer_wait_ready(TIMER_10MS);

  TIMER_10MS->EN_SET = TIMER_EN_EN;
  integration_test_timer_wait_sync(TIMER_10MS);
  TIMER_10MS->CNT = TEST_TIMER_RESET_VAL;
  TIMER_10MS->TOP = TEST_TIMER_10MS_VAL;
  TIMER_10MS->IF_CLR = TIMER_IF_OF;
  TIMER_10MS->IEN_SET = TIMER_IF_OF;

  /* Free-run, DIV1, TOP loaded on underflow. */
  TIMER_100MS->EN_SET = LETIMER_EN_EN;
  integration_test_letimer_wait_sync(TIMER_100MS);
  TIMER_100MS->CTRL = LETIMER_CTRL_REPMODE_FREE
                      | LETIMER_CTRL_CNTPRESC_DIV1
                      | LETIMER_CTRL_CNTTOPEN;
  TIMER_100MS->EN_CLR = LETIMER_EN_EN;
  integration_test_letimer_wait_ready(TIMER_100MS);

  TIMER_100MS->EN_SET = LETIMER_EN_EN;
  integration_test_letimer_wait_sync(TIMER_100MS);
  TIMER_100MS->CNT = TEST_TIMER_PRESET_VAL;
  TIMER_100MS->TOP = TEST_TIMER_100MS_VAL;
  TIMER_100MS->IF_CLR = LETIMER_IF_UF;
  TIMER_100MS->IEN_SET = LETIMER_IEN_UF;
#else
  /* Initialize 10ms timer */
  TIMER_Init(TIMER_10MS, &integration_test_timer_10ms_config);
  /* Initialize 10ms timer */
  LETIMER_Init(TIMER_100MS, &integration_test_timer_100ms_config);

  /* Reset counter */
  TIMER_CounterSet(TIMER_10MS, TEST_TIMER_RESET_VAL);
  LETIMER_CounterSet(TIMER_100MS, TEST_TIMER_PRESET_VAL);

  /* Set reload value */
  TIMER_TopSet(TIMER_10MS, TEST_TIMER_10MS_VAL);
  LETIMER_TopSet(TIMER_100MS, TEST_TIMER_100MS_VAL);

  /* Clear pending interrupt */
  TIMER_IntClear(TIMER_10MS, TIMER_IF_OF);
  LETIMER_IntClear(TIMER_100MS, LETIMER_IF_UF);

  /* Enable overflow interrupt */
  TIMER_IntEnable(TIMER_10MS, TIMER_IF_OF);
  LETIMER_IntEnable(TIMER_100MS, LETIMER_IEN_UF);
#endif
}

/* Enable timer to test interrupt */
void integration_test_timers_enable(void)
{
#if (_SILICON_LABS_32B_SERIES >= 3)
  integration_test_timer_wait_sync(TIMER_10MS);
  TIMER_10MS->CMD = TIMER_CMD_START;
  integration_test_letimer_wait_sync(TIMER_100MS);
#if defined(LETIMER_HAS_SET_CLEAR)
  TIMER_100MS->CMD_SET = LETIMER_CMD_START;
#else
  TIMER_100MS->CMD = LETIMER_CMD_START;
#endif
#else
  // Start timer
  TIMER_Enable(TIMER_10MS, true);
  LETIMER_Enable(TIMER_100MS, true);
#endif
}

/* Disable timer to test interrupt */
void integration_test_timers_disable(void)
{
#if (_SILICON_LABS_32B_SERIES >= 3)
  integration_test_timer_wait_sync(TIMER_10MS);
  TIMER_10MS->CMD = TIMER_CMD_STOP;
  integration_test_letimer_wait_sync(TIMER_100MS);
#if defined(LETIMER_HAS_SET_CLEAR)
  TIMER_100MS->CMD_SET = LETIMER_CMD_STOP;
#else
  TIMER_100MS->CMD = LETIMER_CMD_STOP;
#endif
#else
  // Start timer
  TIMER_Enable(TIMER_10MS, false);
  LETIMER_Enable(TIMER_100MS, false);
#endif
}

// Dump functions
__WEAK sl_iec60730_test_result_t sl_iec60730_vmc_bist()
{
  return SL_IEC60730_TEST_PASSED;
}

__WEAK sl_iec60730_test_result_t sl_iec60730_imc_bist()
{
  return SL_IEC60730_TEST_PASSED;
}

__WEAK sl_iec60730_test_result_t sl_iec60730_cpu_registers_bist(void)
{
  return SL_IEC60730_TEST_PASSED;
}

__WEAK sl_iec60730_test_result_t sl_iec60730_vmc_post()
{
  return SL_IEC60730_TEST_PASSED;
}

__WEAK sl_iec60730_test_result_t sl_iec60730_imc_post()
{
  return SL_IEC60730_TEST_PASSED;
}

__WEAK sl_iec60730_test_result_t sl_iec60730_watchdog_post(void)
{
  return SL_IEC60730_TEST_PASSED;
}

__WEAK sl_iec60730_test_result_t sl_iec60730_cpu_registers_post(void)
{
  return SL_IEC60730_TEST_PASSED;
}

/* IEC60730 safe state */
void sl_iec60730_safe_state(sl_iec60730_test_failure_t failure)
{
  /* Avoid USART printf — can block on TXBL under HWFC / disabled VCOM. */
  (void)failure;
  LABEL_DEF(IEC60730_SAFE_STATE_BKPT);
  SL_IEC60730_RSTCAUSES_CLEAR();
  while (1) {
    sl_iec60730_restart_watchdogs();
  }
}
