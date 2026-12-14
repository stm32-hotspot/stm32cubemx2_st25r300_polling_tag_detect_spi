/**
  ******************************************************************************
  * @file           : nfc_conf.c
  * @brief          : This file contains definitions for the NFC6/8 components bus interfaces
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

#include "stm32_hal.h"
#include "nfc_conf.h"
#include "timer.h"
#include "rfal_platform.h"

/* Private variables ---------------------------------------------------------*/


/* Private user code ---------------------------------------------------------*/
/**
  * @brief  Handles NFC-related errors.
  *
  * @details This function is called when an error occurs in the NFC application.
  *          User code can be added to report the error state or take additional
  *          recovery actions.
  *
  * @param[in]  file  Source file where the error occurred.
  * @param[in]  line  Line number where the error occurred.
  */
void NFC_Error_Handler(char *file, int32_t line)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

