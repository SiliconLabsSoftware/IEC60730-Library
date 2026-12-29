/***************************************************************************/ /**
 * @file oem_iec60730_timer.c
 * @brief Oem timer used for test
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

#include "oem_iec60730.h"

//oem_test_clock_source_t TestClock_Status = CLK_SYS;

#if (_SILICON_LABS_32B_SERIES < 3)
const TIMER_Init_TypeDef oem_timer_10ms_config       = TIMER_INIT_TEST_10MS;
const LETIMER_Init_TypeDef oem_timer_100ms_config    = TIMER_INIT_TEST_100MS;
#endif

// Change the test clock source
//void TestClock_Switch(oem_test_clock_source_t test_clk);

#if (_SILICON_LABS_32B_SERIES >= 3)
#if defined(TIMER_CFG_CLKSEL_PRESCEM01GRPACLK)
#define OEM_TIMER_CFG_CLKSEL TIMER_CFG_CLKSEL_PRESCEM01GRPACLK
#elif defined(TIMER_CFG_CLKSEL_PRESCHFPERCLK)
#define OEM_TIMER_CFG_CLKSEL TIMER_CFG_CLKSEL_PRESCHFPERCLK
#else
#define OEM_TIMER_CFG_CLKSEL TIMER_CFG_CLKSEL_DEFAULT
#endif

static void oem_timer_wait_ready(TIMER_TypeDef *timer)
{
#if defined(TIMER_EN_DISABLING)
  while ((timer->EN & TIMER_EN_DISABLING) != 0U) {
  }
#else
  (void) timer;
#endif
}

static void oem_timer_wait_sync(TIMER_TypeDef *timer)
{
  while (((timer->EN & TIMER_EN_EN) != 0U)
         && ((timer->STATUS & _TIMER_STATUS_SYNCBUSY_MASK) != 0U)) {
  }
}

static void oem_letimer_wait_ready(LETIMER_TypeDef *letimer)
{
#if defined(LETIMER_EN_DISABLING)
  while ((letimer->EN & LETIMER_EN_DISABLING) != 0U) {
  }
#else
  (void) letimer;
#endif
}

static void oem_letimer_wait_sync(LETIMER_TypeDef *letimer)
{
  while ((letimer->SYNCBUSY & _LETIMER_SYNCBUSY_MASK) != 0U) {
  }
}

static uint32_t oem_timer_clock_freq(void)
{
  uint32_t sel = CMU->EM01GRPACLKCTRL & _CMU_EM01GRPACLKCTRL_CLKSEL_MASK;

#if defined(CMU_EM01GRPACLKCTRL_CLKSEL_FSRCO)
  if (sel == CMU_EM01GRPACLKCTRL_CLKSEL_FSRCO) {
    return SystemFSRCOClockGet();
  }
#endif
#if defined(CMU_EM01GRPACLKCTRL_CLKSEL_HFXO)
  if ((sel == CMU_EM01GRPACLKCTRL_CLKSEL_HFXO)
#if defined(CMU_EM01GRPACLKCTRL_CLKSEL_HFXORT)
      || (sel == CMU_EM01GRPACLKCTRL_CLKSEL_HFXORT)
#endif
      ) {
    return SystemHFXOClockGet();
  }
#endif
#if defined(CMU_EM01GRPACLKCTRL_CLKSEL_HFRCOEM23)
  if (sel == CMU_EM01GRPACLKCTRL_CLKSEL_HFRCOEM23) {
    return SystemHFRCOEM23ClockGet();
  }
#endif
  return SystemHFRCODPLLClockGet();
}

static uint32_t oem_letimer_clock_freq(void)
{
  uint32_t sel = CMU->EM23GRPACLKCTRL & _CMU_EM23GRPACLKCTRL_CLKSEL_MASK;

#if defined(CMU_EM23GRPACLKCTRL_CLKSEL_LFXO)
  if (sel == CMU_EM23GRPACLKCTRL_CLKSEL_LFXO) {
    return SystemLFXOClockGet();
  }
#endif
#if defined(CMU_EM23GRPACLKCTRL_CLKSEL_ULFRCO)
  if (sel == CMU_EM23GRPACLKCTRL_CLKSEL_ULFRCO) {
    return SystemULFRCOClockGet();
  }
#endif
  return SystemLFRCOClockGet();
}
#endif

void oem_timers_init(void)
{
#if (_SILICON_LABS_32B_SERIES >= 3)
  /* UP, prescaled EM01GRPACLK, DIV4. CTRL is written while the timer is enabled. */
  TIMER_10MS->EN_CLR = TIMER_EN_EN;
  oem_timer_wait_ready(TIMER_10MS);
  TIMER_10MS->CFG = TIMER_CFG_MODE_UP | OEM_TIMER_CFG_CLKSEL | TIMER_CFG_PRESC_DIV4;
  TIMER_10MS->EN_SET = TIMER_EN_EN;
  TIMER_10MS->CNT = _TIMER_CNT_RESETVALUE;
  TIMER_10MS->CTRL = _TIMER_CTRL_RESETVALUE;
  oem_timer_wait_sync(TIMER_10MS);
  TIMER_10MS->EN_CLR = TIMER_EN_EN;
  oem_timer_wait_ready(TIMER_10MS);

  TIMER_10MS->EN_SET = TIMER_EN_EN;
  oem_timer_wait_sync(TIMER_10MS);
  TIMER_10MS->CNT = TEST_TIMER_RESET_VAL;
  TIMER_10MS->TOP = TEST_TIMER_10MS_VAL;
  TIMER_10MS->IF_CLR = TIMER_IF_OF;
  TIMER_10MS->IEN_SET = TIMER_IF_OF;

  /* Free-run, DIV1, TOP loaded on underflow. */
  TIMER_100MS->EN_SET = LETIMER_EN_EN;
  oem_letimer_wait_sync(TIMER_100MS);
  TIMER_100MS->CTRL = LETIMER_CTRL_REPMODE_FREE
                      | LETIMER_CTRL_CNTPRESC_DIV1
                      | LETIMER_CTRL_CNTTOPEN;
  TIMER_100MS->EN_CLR = LETIMER_EN_EN;
  oem_letimer_wait_ready(TIMER_100MS);

  TIMER_100MS->EN_SET = LETIMER_EN_EN;
  oem_letimer_wait_sync(TIMER_100MS);
  TIMER_100MS->CNT = TEST_TIMER_PRESET_VAL;
  TIMER_100MS->TOP = TEST_TIMER_100MS_VAL;
  TIMER_100MS->IF_CLR = LETIMER_IF_UF;
  TIMER_100MS->IEN_SET = LETIMER_IEN_UF;
#else
  /* Initialize 10ms timer */
  TIMER_Init(TIMER_10MS, &oem_timer_10ms_config);
  /* Initialize 10ms timer */
  LETIMER_Init(TIMER_100MS, &oem_timer_100ms_config);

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

/* 10ms timer interrupt handler */
void TIMER0_IRQHandler(void)
{
#if (_SILICON_LABS_32B_SERIES >= 3)
  TIMER_10MS->IF_CLR = TIMER_IF_OF;
#else
  TIMER_IntClear(TIMER_10MS, TIMER_IF_OF);
#endif

  // Signal the Bist execution
#ifndef IEC60730_DISABLE_COMM
  oem_bist_check_flag = true;
#endif

  // Increase clock tick counter
  sl_iec60730_sys_clock_count_tick();

  // Increase IRQ counter
  oem_irq_exec_count_tick();
}

/* 100ms timer interrupt handler */
void LETIMER0_IRQHandler(void)
{
#if (_SILICON_LABS_32B_SERIES >= 3)
  TIMER_100MS->IF_CLR = LETIMER_IF_UF;
#else
  LETIMER_IntClear(TIMER_100MS, LETIMER_IF_UF);
#endif

#ifndef IEC60730_DISABLE_COMM
  oem_usart_flag = true;
#endif

  // Execute clock checking
  sl_iec60730_test_clock_tick();
}

void oem_timers_enable(void)
{
#if (_SILICON_LABS_32B_SERIES >= 3)
  oem_timer_wait_sync(TIMER_10MS);
  TIMER_10MS->CMD = TIMER_CMD_START;
  oem_letimer_wait_sync(TIMER_100MS);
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

void oem_timers_disable(void)
{
#if (_SILICON_LABS_32B_SERIES >= 3)
  oem_timer_wait_sync(TIMER_10MS);
  TIMER_10MS->CMD = TIMER_CMD_STOP;
  oem_letimer_wait_sync(TIMER_100MS);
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

void oem_adj_top_val_timer(void)
{
#if (_SILICON_LABS_32B_SERIES >= 3)
  uint32_t freq;
  uint32_t presc;
  uint32_t top_val;

  oem_timer_wait_sync(TIMER_10MS);
  freq = oem_timer_clock_freq();
  /* TIMER prescaler field is (divider - 1). */
  presc = ((TIMER_10MS->CFG & _TIMER_CFG_PRESC_MASK) >> _TIMER_CFG_PRESC_SHIFT) + 1U;
  top_val = (freq * SYSTICK_10MS) / (SYSTICK_1000MS * presc);
  TIMER_10MS->TOP = top_val;

  oem_letimer_wait_sync(TIMER_100MS);
  freq = oem_letimer_clock_freq();
  /* LETIMER prescaler field is log2(divider). */
  presc = 1U << ((TIMER_100MS->CTRL & _LETIMER_CTRL_CNTPRESC_MASK) >> _LETIMER_CTRL_CNTPRESC_SHIFT);
  top_val = (freq * SYSTICK_100MS) / (SYSTICK_1000MS * presc);
  TIMER_100MS->TOP = top_val;
#else
#if defined(TIMER_STATUS_SYNCBUSY)
  TIMER_SyncWait(TIMER_10MS);
#endif

  // Get timer frequency
  uint32_t freq = CMU_ClockFreqGet(cmuClock_TIMER0);

  // Calculate top_value of the timer to generate 10ms
#if (_SILICON_LABS_32B_SERIES < 2)
  uint32_t top_val = (freq * SYSTICK_10MS) / (SYSTICK_1000MS * (1 << oem_timer_10ms_config.prescale));
#else
  uint32_t top_val = (freq * SYSTICK_10MS) / (SYSTICK_1000MS * (oem_timer_10ms_config.prescale + 1));
#endif //(_SILICON_LABS_32B_SERIES < 2)
  TIMER_TopSet(TIMER_10MS, top_val);

  freq = CMU_ClockFreqGet(cmuClock_LETIMER0);

  // Calculate top_value of the timer to generate 100ms
  top_val = (freq * SYSTICK_100MS) / SYSTICK_1000MS;

  LETIMER_TopSet(TIMER_100MS, top_val);
#endif
}
