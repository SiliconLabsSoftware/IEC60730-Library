/***************************************************************************/ /**
 * @file oem_iec60730_comm.c
 * @brief Oem function test uart through com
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

#include <string.h>
#include "uartdrv.h"
#include "oem_iec60730.h"
#include HAL_CONFIG_HEADER

#if (_SILICON_LABS_32B_SERIES >= 3)
#define EUSART0_INIT                                                   \
  {                                                                    \
    HAL_EUSART_PERIPHERAL,       /* EUSART port              */        \
    false,                       /* useLowFrequencyMode      */        \
    HAL_USART0_BAUD_RATE,        /* Baud rate                */        \
    BSP_USART0_TX_PORT,          /* TX port number           */        \
    BSP_USART0_RX_PORT,          /* RX port number           */        \
    BSP_USART0_TX_PIN,           /* TX pin number            */        \
    BSP_USART0_RX_PIN,           /* RX pin number            */        \
    HAL_EUSART_PERIPHERAL_NO,    /* UART instance number     */        \
    SL_HAL_EUSART_STOP_BITS_1,   /* Stop bits                */        \
    SL_HAL_EUSART_NO_PARITY,     /* Parity                   */        \
    SL_HAL_EUSART_OVS_16,        /* Oversampling mode        */        \
    SL_HAL_EUSART_MAJORITY_VOTE_ENABLE, /* Majority vote     */        \
    (UARTDRV_FlowControlType_t)                                        \
    HAL_USART0_FLOW_CONTROL,     /* Flow control             */        \
    BSP_USART0_CTS_PORT,         /* CTS port number          */        \
    BSP_USART0_CTS_PIN,          /* CTS pin number           */        \
    BSP_USART0_RTS_PORT,         /* RTS port number          */        \
    BSP_USART0_RTS_PIN,          /* RTS pin number           */        \
    NULL,                        /* RX operation queue       */        \
    NULL,                        /* TX operation queue       */        \
  }
#else
#if defined(_USART_ROUTELOC0_MASK)
#define USART0_INIT                                                    \
  {                                                                    \
    USART0,                 /* USART port                   */         \
    HAL_USART0_BAUD_RATE,   /* Baud rate                    */         \
    BSP_USART0_TX_LOC,      /* USART Tx pin location number */         \
    BSP_USART0_RX_LOC,      /* USART Rx pin location number */         \
    (USART_Stopbits_TypeDef)                                           \
    USART_FRAME_STOPBITS_ONE,       /* Stop bits                    */ \
    (USART_Parity_TypeDef)                                             \
    USART_FRAME_PARITY_NONE,       /* Parity                       */  \
    (USART_OVS_TypeDef)                                                \
    USART_CTRL_OVS_X16,       /* Oversampling mode            */       \
    false,                    /* Majority vote disable        */       \
    (UARTDRV_FlowControlType_t)                                        \
    HAL_USART0_FLOW_CONTROL,       /* Flow control                 */  \
    BSP_USART0_CTS_PORT,           /* CTS port number              */  \
    BSP_USART0_CTS_PIN,            /* CTS pin number               */  \
    BSP_USART0_RTS_PORT,           /* RTS port number              */  \
    BSP_USART0_RTS_PIN,            /* RTS pin number               */  \
    NULL,                          /* RX operation queue           */  \
    NULL,                          /* TX operation queue           */  \
    BSP_USART0_CTS_LOC,            /* CTS pin location             */  \
    BSP_USART0_RTS_LOC             /* RTS pin location             */  \
  }
#elif defined(_GPIO_USART_ROUTEEN_MASK) // #define USART0_INIT
#define USART0_INIT                                                    \
  {                                                                    \
    USART0,                 /* USART port                   */         \
    HAL_USART0_BAUD_RATE,   /* Baud rate                    */         \
    BSP_USART0_TX_PORT,     /* TX port number               */         \
    BSP_USART0_RX_PORT,     /* RX port number               */         \
    BSP_USART0_TX_PIN,      /* TX pin number                */         \
    BSP_USART0_RX_PIN,      /* RX pin number                */         \
    0,                      /* UART instance number         */         \
    (USART_Stopbits_TypeDef)                                           \
    USART_FRAME_STOPBITS_ONE,       /* Stop bits                    */ \
    (USART_Parity_TypeDef)                                             \
    USART_FRAME_PARITY_NONE,       /* Parity                       */  \
    (USART_OVS_TypeDef)                                                \
    USART_CTRL_OVS_X16,       /* Oversampling mode            */       \
    false,                    /* Majority vote disable        */       \
    (UARTDRV_FlowControlType_t)                                        \
    HAL_USART0_FLOW_CONTROL,       /* Flow control                 */  \
    BSP_USART0_CTS_PORT,           /* CTS port number              */  \
    BSP_USART0_CTS_PIN,            /* CTS pin number               */  \
    BSP_USART0_RTS_PORT,           /* RTS port number              */  \
    BSP_USART0_RTS_PIN,            /* RTS pin number               */  \
    NULL,                          /* RX operation queue           */  \
    NULL,                          /* TX operation queue           */  \
  }
#else
#define USART0_INIT                                                    \
  {                                                                    \
    USART0,                 /* USART port                   */         \
    HAL_USART0_BAUD_RATE,   /* Baud rate                    */         \
    BSP_USART0_ROUTE_LOC,   /* USART pins location number   */         \
    (USART_Stopbits_TypeDef)                                           \
    USART_FRAME_STOPBITS_ONE,       /* Stop bits                    */ \
    (USART_Parity_TypeDef)                                             \
    USART_FRAME_PARITY_NONE,       /* Parity                       */  \
    (USART_OVS_TypeDef)                                                \
    USART_CTRL_OVS_X16,       /* Oversampling mode            */       \
    (UARTDRV_FlowControlType_t)                                        \
    HAL_USART0_FLOW_CONTROL,       /* Flow control                 */  \
    BSP_USART0_CTS_PORT,           /* CTS port number              */  \
    BSP_USART0_CTS_PIN,            /* CTS pin number               */  \
    BSP_USART0_RTS_PORT,           /* RTS port number              */  \
    BSP_USART0_RTS_PIN,            /* RTS pin number               */  \
    NULL,                          /* RX operation queue           */  \
    NULL                           /* TX operation queue           */  \
  }
#endif //defined( _USART_ROUTELOC0_MASK )
#endif /* Series 1 / 2 USART init */

//#define TOOL_LOOPBACK

static oem_message_buffer_t oem_tx_buffer; /*!< Transmit Buffer */
static oem_message_buffer_t oem_rx_buffer; /*!< Receive Buffer */
static uint8_t oem_message_byte = 0;          /*!< Byte to send */
static UARTDRV_HandleData_t oem_uart_handle;
static UARTDRV_Handle_t oem_comm_handle = &oem_uart_handle;
// Use 2 variables to sync TX-RX
static bool oem_ready_to_send_tx_message  = true;
static bool oem_ready_to_check_rx_message = false;
typedef uint8_t oem_usart_error_code_t;
enum {
  E_UART_NOERROR            = 0,
  E_UART_ERROR_ADDRESS      = 1,
  E_UART_ERROR_FUNC_CRC     = 2,
  E_UART_ERROR_RECEIVED_CRC = 3,
  E_UART_ERROR_PAYLOAD      = 4,
  E_UART_ERROR_HARDWARE     = 5,
};

oem_usart_error_code_t oem_error_code = E_UART_NOERROR;
sl_iec60730_crc_t oem_calculated_crc  = (sl_iec60730_crc_t) SL_IEC60730_IMC_CRC_BUFFER_INIT_VALUE;

DEFINE_BUF_QUEUE(1, oem_comm_buffer_queue_rx_usart0);
DEFINE_BUF_QUEUE(1, oem_comm_buffer_queue_tx_usart0);

static sl_iec60730_test_failure_t oem_iec60730_comm_check_status_message(void);

static void oem_rx_callback(UARTDRV_Handle_t handle,
                            Ecode_t transfer_status,
                            uint8_t *data,
                            UARTDRV_Count_t transfer_count)
{
  (void) data;
  (void) handle;
  (void) transfer_count;

  if (transfer_status == ECODE_EMDRV_UARTDRV_ABORTED) {
    oem_error_code            = E_UART_ERROR_HARDWARE;
    sl_iec60730_safety_check_error_occur(SL_IEC60730_USART0_FAIL);
    sl_iec60730_safe_state(SL_IEC60730_USART0_FAIL);
    return;
  }

  if (transfer_status == ECODE_EMDRV_UARTDRV_OK) {
    LABEL_DEF(IEC60730_COMM_CHECK_STATUS_BKPT);
    oem_ready_to_check_rx_message = true;
    LABEL_DEF(IEC60730_COMM_BIST_FLAG_BKPT);
    sl_iec60730_program_counter_check |= IEC60730_COMMS_COMPLETE;
  }
}

static void oem_tx_callback(UARTDRV_Handle_t handle,
                            Ecode_t transfer_status,
                            uint8_t *data,
                            UARTDRV_Count_t transfer_count)
{
  (void) data;
  (void) handle;
  (void) transfer_count;

  if (transfer_status == ECODE_EMDRV_UARTDRV_ABORTED) {
    oem_error_code            = E_UART_ERROR_HARDWARE;
    sl_iec60730_safety_check_error_occur(SL_IEC60730_USART0_FAIL);
    sl_iec60730_safe_state(SL_IEC60730_USART0_FAIL);
  }
}

#if (_SILICON_LABS_32B_SERIES >= 3)
static void oem_gpio_pin_mode(uint8_t port, uint8_t pin, uint32_t mode, bool output_high)
{
  uint32_t shift = (uint32_t) (pin & 7U) * 4U;
  uint32_t mask = 0xFUL << shift;

#if defined(GPIO_HAS_SET_CLEAR)
  if (output_high) {
    GPIO->P_SET[port].DOUT = 1UL << pin;
  } else {
    GPIO->P_CLR[port].DOUT = 1UL << pin;
  }
  if (pin < 8U) {
    GPIO->P_CLR[port].MODEL = mask;
    GPIO->P_SET[port].MODEL = mode << shift;
  } else {
    GPIO->P_CLR[port].MODEH = mask;
    GPIO->P_SET[port].MODEH = mode << shift;
  }
#else
  if (output_high) {
    GPIO->P[port].DOUT |= (1UL << pin);
  } else {
    GPIO->P[port].DOUT &= ~(1UL << pin);
  }
  if (pin < 8U) {
    GPIO->P[port].MODEL = (GPIO->P[port].MODEL & ~mask) | (mode << shift);
  } else {
    GPIO->P[port].MODEH = (GPIO->P[port].MODEH & ~mask) | (mode << shift);
  }
#endif
}
#endif

void oem_comm_init(void)
{
#if (_SILICON_LABS_32B_SERIES >= 3)
  UARTDRV_InitEuart_t init_com = EUSART0_INIT;

  init_com.rxQueue = (UARTDRV_Buffer_FifoQueue_t *) &oem_comm_buffer_queue_rx_usart0;
  init_com.txQueue = (UARTDRV_Buffer_FifoQueue_t *) &oem_comm_buffer_queue_tx_usart0;

  UARTDRV_InitEuart(oem_comm_handle, &init_com);
  /* Pull-up on RX, then INPUTPULL. DOUT is set before MODE, same order as the GPIO driver. */
  oem_gpio_pin_mode((uint8_t) oem_comm_handle->rxPort,
                    oem_comm_handle->rxPin,
                    _GPIO_P_MODEL_MODE0_INPUTPULL,
                    true);
#ifdef HAL_VCOM_ENABLE
  oem_gpio_pin_mode((uint8_t) BSP_VCOM_ENABLE_PORT,
                    (uint8_t) BSP_VCOM_ENABLE_PIN,
                    _GPIO_P_MODEL_MODE0_PUSHPULL,
                    true);
#endif /* HAL_VCOM_ENABLE */
#else
  UARTDRV_InitUart_t init_com = USART0_INIT;

  init_com.rxQueue = (UARTDRV_Buffer_FifoQueue_t *) &oem_comm_buffer_queue_rx_usart0;
  init_com.txQueue = (UARTDRV_Buffer_FifoQueue_t *) &oem_comm_buffer_queue_tx_usart0;

  UARTDRV_InitUart(oem_comm_handle, &init_com);
  GPIO_PinModeSet(oem_comm_handle->rxPort, oem_comm_handle->rxPin, gpioModeInputPull, 1);
#ifdef HAL_VCOM_ENABLE
  GPIO_PinModeSet(BSP_VCOM_ENABLE_PORT,
                  BSP_VCOM_ENABLE_PIN,
                  gpioModePushPull,
                  1);
#endif /* HAL_VCOM_ENABLE */
#endif
  UARTDRV_Receive(oem_comm_handle,
                  (uint8_t *) (&oem_rx_buffer),
                  sizeof(oem_message_buffer_t),
                  oem_rx_callback);
}

void oem_comm_deinit(void)
{
  UARTDRV_DeInit(oem_comm_handle);
}

void oem_comm_transmit_status_message(void)
{
  if (oem_ready_to_send_tx_message) {
#ifdef TOOL_LOOPBACK
    oem_ready_to_send_tx_message = false;
#endif
    oem_comm_send_message(oem_message_byte);
    sl_iec60730_program_counter_check |= IEC60730_COMMS_COMPLETE;
  }
}

void oem_comm_send_message(uint8_t oem_message_byte)
{
  LABEL_DEF(IEC60730_TRANSMIT_DISABLE_BKPT);
  // Packet begins with transmitting device address
  oem_tx_buffer.device_address = IEC60730_COMM_DEVICE_ADDRESS;

  // Payload in this example is one byte
  oem_tx_buffer.message = oem_message_byte;

  sl_iec60730_crc_t crc_value           = (sl_iec60730_crc_t) SL_IEC60730_IMC_CRC_BUFFER_INIT_VALUE;
  sl_iec60730_update_crc_params_t update = SL_IEC60730_IMC_CRC_BUFFER_UPDATE_DEFAULT;

  // Calculate CRC using CRC generating function included in library
  if (SL_IEC60730_TEST_FAILED
      == sl_iec60730_update_crc_with_data_buffer(&update,
                                                 &crc_value,
                                                 (uint8_t *) (&oem_tx_buffer),
                                                 sizeof(oem_message_buffer_t)
                                                 - sizeof(sl_iec60730_crc_t))) {
    sl_iec60730_safety_check_error_occur(SL_IEC60730_OEM_FAIL_1);
    sl_iec60730_safe_state(SL_IEC60730_OEM_FAIL_1);
  }

  oem_tx_buffer.crc = crc_value;

  UARTDRV_Transmit(oem_comm_handle,
                   (uint8_t *) (&oem_tx_buffer),
                   sizeof(oem_message_buffer_t),
                   oem_tx_callback);
}

void oem_comm_init_receive_status_message(void)
{
  if (oem_ready_to_check_rx_message) {
    oem_ready_to_check_rx_message = false;
    //DMADRV_StopTransfer(oem_comm_handle->rxDmaCh);
    if (oem_iec60730_comm_check_status_message() == SL_IEC60730_USART0_FAIL) {
      sl_iec60730_safety_check_error_occur(SL_IEC60730_USART0_FAIL);
      sl_iec60730_safe_state(SL_IEC60730_USART0_FAIL);
    }
    UARTDRV_Receive(oem_comm_handle,
                    (uint8_t *) (&oem_rx_buffer),
                    sizeof(oem_message_buffer_t),
                    oem_rx_callback);
    oem_ready_to_send_tx_message = true;
  }
}

sl_iec60730_test_failure_t oem_iec60730_comm_check_status_message(void)
{
  // If received and expected address do not match, enter safe state
  if (oem_rx_buffer.device_address != IEC60730_COMM_DEVICE_ADDRESS) {
    oem_error_code = E_UART_ERROR_ADDRESS;
    return SL_IEC60730_USART0_FAIL;
  }

  oem_calculated_crc            = (sl_iec60730_crc_t) SL_IEC60730_IMC_CRC_BUFFER_INIT_VALUE;
  sl_iec60730_update_crc_params_t update = SL_IEC60730_IMC_CRC_BUFFER_UPDATE_DEFAULT;

  // Calculate CRC using CRC generating function included in library
  if (SL_IEC60730_TEST_FAILED
      == sl_iec60730_update_crc_with_data_buffer(&update,
                                                 &oem_calculated_crc,
                                                 (uint8_t *) (&oem_rx_buffer),
                                                 sizeof(oem_message_buffer_t)
                                                 - sizeof(sl_iec60730_crc_t))) {
    oem_error_code = E_UART_ERROR_FUNC_CRC;
    return SL_IEC60730_USART0_FAIL;
  }

#ifdef UART_CRC_CHECK
  sl_iec60730_crc_t received_crc = oem_rx_buffer.crc;

  // If CRCs don't match, enter safe state
  if (oem_calculated_crc != received_crc) {
    oem_error_code = E_UART_ERROR_RECEIVED_CRC;
    return SL_IEC60730_USART0_FAIL;
  }
#endif // UART_CRC_CHECK

#ifdef UART_PAYLOAD_CHECK
  // Also check payload to make sure that 'status' message is what is expected
  if (oem_rx_buffer.message != oem_message_byte) {
    oem_error_code = E_UART_ERROR_PAYLOAD;
    return SL_IEC60730_USART0_FAIL;
  }
#endif // UART_PAYLOAD_CHECK

  // For the purposes of this example, the status message is an incrementing value
  oem_message_byte = oem_message_byte + 1;

  return SL_IEC60730_NO_FAILURE;
}

void oem_comm_log(const uint8_t *str)
{
  if (str != NULL) {
    UARTDRV_Transmit(oem_comm_handle,
                     (uint8_t *) str,
                     strlen((char *) str),
                     oem_tx_callback);
  }
}
