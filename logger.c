/**
  ******************************************************************************
  * @file    logger.c
  * @brief   Debug log output utility implementation.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "logger.h"
#include "st_errno.h"
#include <string.h>
#include <stdarg.h>
#include <stdio.h>

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/** @defgroup PTD_Logger_Private_Define
  * @{
  */
#if (USE_LOGGER == LOGGER_ON)
#define MAX_HEX_STR         4
#define MAX_HEX_STR_LENGTH  128
char hexStr[MAX_HEX_STR][MAX_HEX_STR_LENGTH];
uint8_t hexStrIdx = 0;
#endif /* #if USE_LOGGER == LOGGER_ON */

#if (USE_LOGGER == LOGGER_OFF && !defined(HAL_UART_MODULE_ENABLED))
#define LOGGER_UART_TYPE void
#endif /* USE_LOGGER == LOGGER_OFF*/

#define USART_TIMEOUT          1000

LOGGER_UART_TYPE *pLogUsart = 0;
uint8_t logUsartTx(uint8_t *data, uint16_t dataLen);

/**
  * @brief  This function initialize the UART handle.
  * @param  husart : already initialized handle to USART HW
  * @retval none :
  */
void logUsartInit(LOGGER_UART_TYPE *husart)
{
  pLogUsart = husart;
}

/**
  * @brief  This function Transmit data via USART.
  * @param  data : data to be transmitted
  * @param  dataLen : length of data to be transmitted
  * @retval HAL_ERROR : in case the SPI HW is not initialized yet
  * @retval others : HAL status
  */
uint8_t logUsartTx(uint8_t *data, uint16_t dataLen)
{
  if (pLogUsart == 0)
  {
    return -1;
  }
#if (USE_LOGGER == LOGGER_ON)
  {
    return HAL_UART_Transmit(pLogUsart, data, dataLen, USART_TIMEOUT);
  }
#else
  {
    return HAL_OK;
  }
#endif /* #if USE_LOGGER == LOGGER_ON */
}

/**
  * @brief  Formats a string and sends it through USART for logging.
  *
  * @details When logging is enabled, the function formats the input string into
  *          a local buffer and transmits it using the USART logging backend.
  *
  * @param[in]  format  Format string.
  * @param[in]  ...     Variable arguments used by the format string.
  *
  * @retval cnt         Number of characters that would have been written,
  *                      excluding the terminating null byte.
  * @retval 0           Logging is disabled.
  */
int32_t logUsart(const char *format, ...)
{
#if (USE_LOGGER == LOGGER_ON)
  {
#define LOG_BUFFER_SIZE 256
    char buf[LOG_BUFFER_SIZE];
    va_list argptr;
    va_start(argptr, format);
    int32_t cnt = vsnprintf(buf, LOG_BUFFER_SIZE, format, argptr);
    va_end(argptr);

    /* */
    logUsartTx((uint8_t *)buf, strlen(buf));
    return cnt;
  }
#else
  {
    return 0;
  }
#endif /* #if USE_LOGGER == LOGGER_ON */
}

/**
  * @brief  Converts a binary buffer into a hexadecimal string.
  *
  * @details The returned string is stored in an internal buffer selected by the
  *          function. The caller need to use the result before the next call to
  *          this function overwrites the same buffer slot.
  *
  * @param[in]  data     Pointer to the input binary buffer.
  * @param[in]  dataLen  Number of bytes to convert.
  *
  * @retval char *       Pointer to the hexadecimal string.
  * @retval NULL         Logging is disabled.
  */
char *hex2Str(unsigned char *data, size_t dataLen)
{
#if (USE_LOGGER == LOGGER_ON)
  const char *hex = "0123456789ABCDEF";

  unsigned char *pin  = data;
  char           *pout = hexStr[hexStrIdx];

  uint8_t idx = hexStrIdx;

  if (dataLen > (MAX_HEX_STR_LENGTH / 2))
  {
    dataLen = (MAX_HEX_STR_LENGTH / 2) - 1;
  }

  for (uint32_t i = 0; i < dataLen; i++)
  {
    *pout++ = hex[(*pin >> 4) & 0x0F];
    *pout++ = hex[(*pin++)  & 0x0F];
  }
  *pout = 0;

  hexStrIdx++;
  hexStrIdx %= MAX_HEX_STR;

  return hexStr[idx];
#else
  return NULL;
#endif /* #if USE_LOGGER == LOGGER_ON */
}

/**
  * @brief  Sends a buffer through ITM for logging.
  *
  * @details Transmits each byte of the provided data buffer using ITM_SendChar()
  *          when logging is enabled and the target MCU family supports ITM.
  *
  * @param[in]  data     Pointer to the data buffer to be transmitted.
  * @param[in]  dataLen  Number of bytes to transmit.
  */
void logITMTx(uint8_t *data, uint16_t dataLen)
{
#if (USE_LOGGER == LOGGER_ON)
#if defined (STM32L4) || defined (STM32F4) || defined (STM32F7) || defined(STM32H7) || defined(STM32U5)

  while (dataLen != 0)
  {
    ITM_SendChar(*data);
    data++;
    dataLen--;
  }
#endif /* STM32L4 || STM32F4 || STM32F7 */
#endif /* #if USE_LOGGER == LOGGER_ON */
  return;
}

/**
  * @brief  Formats a string and sends it through ITM for logging.
  *
  * @details When logging is enabled, the function formats the input string into
  *          a local buffer, transmits it using ITM, and inserts a short delay to
  *          reduce the risk of ITM overflow.
  *
  * @param[in]  format  Format string.
  * @param[in]  ...     Variable arguments used by the format string.
  *
  * @retval cnt         Number of characters that would have been written,
  *                      excluding the terminating null byte.
  * @retval 0           Logging is disabled.
  */
int32_t logITM(const char *format, ...)
{
#if (USE_LOGGER == LOGGER_ON)
  {
#define LOG_BUFFER_SIZE 256
    char buf[LOG_BUFFER_SIZE];
    va_list argptr;
    va_start(argptr, format);
    int32_t cnt = vsnprintf(buf, LOG_BUFFER_SIZE, format, argptr);
    va_end(argptr);

    /* */
    logITMTx((uint8_t *)buf, strlen(buf));
    HAL_Delay((cnt + 9) / 10); /* WA to avoid ITM overflow */
    return cnt;
  }
#else
  {
    return 0;
  }
#endif /* #if USE_LOGGER == LOGGER_ON */
}


