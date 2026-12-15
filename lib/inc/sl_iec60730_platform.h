/***************************************************************************/ /**
 * @file
 * @brief Platform headers: Series 1/2 EMLIB, Series 3 HAL shims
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

#ifndef SL_IEC60730_PLATFORM_H
#define SL_IEC60730_PLATFORM_H

#include "em_device.h"

#if (_SILICON_LABS_32B_SERIES >= 3)

#include <stdbool.h>
#include <stdint.h>
#include "sl_core.h"

/*
 * Keep the EMLIB GPCRC_Init_TypeDef layout so library IMC sources stay unchanged.
 * Series 3 writes the same GPCRC registers EMLIB/HAL would write.
 */
typedef struct {
  uint32_t crcPoly;
  uint32_t initValue;
  bool     reverseByteOrder;
  bool     reverseBits;
  bool     enableByteMode;
  bool     autoInit;
  bool     enable;
} GPCRC_Init_TypeDef;

#define SL_IEC60730_GPCRC_CRC32_POLY 0x04C11DB7UL

__STATIC_INLINE void sli_iec60730_gpcrc_disable(GPCRC_TypeDef *gpcrc)
{
#if defined(GPCRC_HAS_SET_CLEAR)
  gpcrc->EN_CLR = GPCRC_EN_EN;
#else
  gpcrc->EN &= ~GPCRC_EN_EN;
#endif
#if defined(GPCRC_EN_DISABLING)
  while ((gpcrc->EN & GPCRC_EN_DISABLING) != 0U) {
  }
#endif
}

__STATIC_INLINE void sli_iec60730_gpcrc_enable(GPCRC_TypeDef *gpcrc)
{
#if defined(GPCRC_HAS_SET_CLEAR)
  gpcrc->EN_SET = GPCRC_EN_EN;
#else
  gpcrc->EN |= GPCRC_EN_EN;
#endif
}

__STATIC_INLINE void GPCRC_Init(GPCRC_TypeDef *gpcrc, const GPCRC_Init_TypeDef *init)
{
  uint32_t poly_select;
  uint32_t rev_poly = 0U;

  if (init->crcPoly == SL_IEC60730_GPCRC_CRC32_POLY) {
    poly_select = GPCRC_CTRL_POLYSEL_CRC32;
  } else {
    poly_select = GPCRC_CTRL_POLYSEL_CRC16;
    rev_poly = __RBIT((uint32_t) (init->crcPoly & 0xFFFFU)) >> 16;
  }

  /* CTRL/POLY/INIT stick only while the peripheral is disabled. */
  sli_iec60730_gpcrc_disable(gpcrc);
  gpcrc->CTRL = (((uint32_t) init->autoInit << _GPCRC_CTRL_AUTOINIT_SHIFT)
                 | ((uint32_t) init->reverseByteOrder << _GPCRC_CTRL_BYTEREVERSE_SHIFT)
                 | ((uint32_t) init->reverseBits << _GPCRC_CTRL_BITREVERSE_SHIFT)
                 | ((uint32_t) init->enableByteMode << _GPCRC_CTRL_BYTEMODE_SHIFT)
                 | poly_select);
  if (poly_select == GPCRC_CTRL_POLYSEL_CRC16) {
    gpcrc->POLY = rev_poly & _GPCRC_POLY_POLY_MASK;
  }
  gpcrc->INIT = init->initValue;

  if (init->enable) {
    sli_iec60730_gpcrc_enable(gpcrc);
  } else {
    sli_iec60730_gpcrc_disable(gpcrc);
  }
}

__STATIC_INLINE void GPCRC_Reset(GPCRC_TypeDef *gpcrc)
{
  gpcrc->CTRL = _GPCRC_CTRL_RESETVALUE;
  gpcrc->POLY = _GPCRC_POLY_RESETVALUE;
  gpcrc->INIT = _GPCRC_INIT_RESETVALUE;
}

__STATIC_INLINE void GPCRC_Start(GPCRC_TypeDef *gpcrc)
{
#if defined(GPCRC_HAS_SET_CLEAR)
  gpcrc->CMD_SET = GPCRC_CMD_INIT;
#else
  gpcrc->CMD = GPCRC_CMD_INIT;
#endif
}

__STATIC_INLINE void GPCRC_InputU32(GPCRC_TypeDef *gpcrc, uint32_t data)
{
  gpcrc->INPUTDATA = data;
}

__STATIC_INLINE void GPCRC_InputU16(GPCRC_TypeDef *gpcrc, uint16_t data)
{
  gpcrc->INPUTDATAHWORD = data;
}

__STATIC_INLINE void GPCRC_InputU8(GPCRC_TypeDef *gpcrc, uint8_t data)
{
  gpcrc->INPUTDATABYTE = data;
}

__STATIC_INLINE uint32_t GPCRC_DataRead(GPCRC_TypeDef *gpcrc)
{
  return gpcrc->DATA;
}

__STATIC_INLINE uint32_t GPCRC_DataReadBitReversed(GPCRC_TypeDef *gpcrc)
{
  return gpcrc->DATAREV;
}

__STATIC_INLINE uint32_t GPCRC_DataReadByteReversed(GPCRC_TypeDef *gpcrc)
{
  return gpcrc->DATABYTEREV;
}

#else /* Series 1 / 2 */

#include "em_core.h"
#include "em_gpcrc.h"

#endif /* (_SILICON_LABS_32B_SERIES >= 3) */

#endif /* SL_IEC60730_PLATFORM_H */
