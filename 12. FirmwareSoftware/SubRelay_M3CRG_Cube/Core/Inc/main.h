/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define SW_USER_Pin GPIO_PIN_2
#define SW_USER_GPIO_Port GPIOE
#define LED_USER_Pin GPIO_PIN_3
#define LED_USER_GPIO_Port GPIOE
#define MCU_CLOSE_FT_Pin GPIO_PIN_4
#define MCU_CLOSE_FT_GPIO_Port GPIOA
#define MCU_CLOSE_PCBA_Pin GPIO_PIN_5
#define MCU_CLOSE_PCBA_GPIO_Port GPIOA
#define MCU_TEST_INTERVAL_Pin GPIO_PIN_6
#define MCU_TEST_INTERVAL_GPIO_Port GPIOA
#define MCU_TEST_INTERVAL_EXTI_IRQn EXTI9_5_IRQn
#define OUT_INTERVAL_BATTERY_OK_TP63_Pin GPIO_PIN_7
#define OUT_INTERVAL_BATTERY_OK_TP63_GPIO_Port GPIOA
#define OUT_DMM_LED_Pin GPIO_PIN_4
#define OUT_DMM_LED_GPIO_Port GPIOC
#define OUT_INTERVAL_OSC_ENABLE_TP34_Pin GPIO_PIN_5
#define OUT_INTERVAL_OSC_ENABLE_TP34_GPIO_Port GPIOC
#define OUT_SPEAKER_TEST_Pin GPIO_PIN_0
#define OUT_SPEAKER_TEST_GPIO_Port GPIOB
#define OUT_OSC_ENABLE_TP34_Pin GPIO_PIN_1
#define OUT_OSC_ENABLE_TP34_GPIO_Port GPIOB
#define OUT_CRG_FAULT_B_TP27_Pin GPIO_PIN_2
#define OUT_CRG_FAULT_B_TP27_GPIO_Port GPIOB
#define OUT_CRG_FAULT_G_TP26_Pin GPIO_PIN_7
#define OUT_CRG_FAULT_G_TP26_GPIO_Port GPIOE
#define OUT_CRG_FAULT_R_TP25_Pin GPIO_PIN_8
#define OUT_CRG_FAULT_R_TP25_GPIO_Port GPIOE
#define OUT_CRG_STATUS_R_TP19_Pin GPIO_PIN_9
#define OUT_CRG_STATUS_R_TP19_GPIO_Port GPIOE
#define OUT_CRG_STATUS_G_TP20_Pin GPIO_PIN_10
#define OUT_CRG_STATUS_G_TP20_GPIO_Port GPIOE
#define OUT_CRG_STATUS_B_TP21_Pin GPIO_PIN_11
#define OUT_CRG_STATUS_B_TP21_GPIO_Port GPIOE
#define OUT_CRG_BATTERY_R_TP22_Pin GPIO_PIN_12
#define OUT_CRG_BATTERY_R_TP22_GPIO_Port GPIOE
#define OUT_CRG_BATTERY_G_TP23_Pin GPIO_PIN_13
#define OUT_CRG_BATTERY_G_TP23_GPIO_Port GPIOE
#define OUT_CRG_BATTERY_B_TP24_Pin GPIO_PIN_14
#define OUT_CRG_BATTERY_B_TP24_GPIO_Port GPIOE
#define OUT_PRO_GUI_CHARGE_Pin GPIO_PIN_15
#define OUT_PRO_GUI_CHARGE_GPIO_Port GPIOE
#define OUT_ONOFF_BUTTON_TP30_Pin GPIO_PIN_10
#define OUT_ONOFF_BUTTON_TP30_GPIO_Port GPIOB
#define OUT_START_BUTTON_TP29_Pin GPIO_PIN_11
#define OUT_START_BUTTON_TP29_GPIO_Port GPIOB
#define OUT_COIL_TEMP_MEAS_TP33_Pin GPIO_PIN_12
#define OUT_COIL_TEMP_MEAS_TP33_GPIO_Port GPIOB
#define OUT_PAUSE_BUTTON_TP28_Pin GPIO_PIN_13
#define OUT_PAUSE_BUTTON_TP28_GPIO_Port GPIOB
#define OUT_E2_LOAD_TP43_Pin GPIO_PIN_14
#define OUT_E2_LOAD_TP43_GPIO_Port GPIOB
#define OUT_RES_SPEAKER_Pin GPIO_PIN_15
#define OUT_RES_SPEAKER_GPIO_Port GPIOB
#define OUT_IPG_BATTERY_R_TP13_Pin GPIO_PIN_8
#define OUT_IPG_BATTERY_R_TP13_GPIO_Port GPIOD
#define OUT_IPG_BATTERY_G_TP14_Pin GPIO_PIN_9
#define OUT_IPG_BATTERY_G_TP14_GPIO_Port GPIOD
#define OUT_IPG_BATTERY_B_TP15_Pin GPIO_PIN_10
#define OUT_IPG_BATTERY_B_TP15_GPIO_Port GPIOD
#define OUT_IPG_FAULT_R_TP16_Pin GPIO_PIN_11
#define OUT_IPG_FAULT_R_TP16_GPIO_Port GPIOD
#define OUT_IPG_FAULT_G_TP17_Pin GPIO_PIN_12
#define OUT_IPG_FAULT_G_TP17_GPIO_Port GPIOD
#define OUT_IPG_FAULT_B_TP18_Pin GPIO_PIN_13
#define OUT_IPG_FAULT_B_TP18_GPIO_Port GPIOD
#define OUT_COUPLING_R_TP7_Pin GPIO_PIN_14
#define OUT_COUPLING_R_TP7_GPIO_Port GPIOD
#define OUT_E1_LOAD_TP45_Pin GPIO_PIN_15
#define OUT_E1_LOAD_TP45_GPIO_Port GPIOD
#define OUT_PSU_VDD_TP40_Pin GPIO_PIN_6
#define OUT_PSU_VDD_TP40_GPIO_Port GPIOC
#define OUT_IPG_STATUS_G_TP11_Pin GPIO_PIN_7
#define OUT_IPG_STATUS_G_TP11_GPIO_Port GPIOC
#define OUT_CONNECTION_B_TP3_Pin GPIO_PIN_8
#define OUT_CONNECTION_B_TP3_GPIO_Port GPIOC
#define OUT_VDD_TP40_Pin GPIO_PIN_9
#define OUT_VDD_TP40_GPIO_Port GPIOC
#define OUT_nRESET_TP41_Pin GPIO_PIN_8
#define OUT_nRESET_TP41_GPIO_Port GPIOA
#define MCU_TXD_Pin GPIO_PIN_9
#define MCU_TXD_GPIO_Port GPIOA
#define MCU_RXD_Pin GPIO_PIN_10
#define MCU_RXD_GPIO_Port GPIOA
#define OUT_COUPLING_G_TP8_Pin GPIO_PIN_12
#define OUT_COUPLING_G_TP8_GPIO_Port GPIOA
#define OUT_COUPLING_B_TP9_Pin GPIO_PIN_15
#define OUT_COUPLING_B_TP9_GPIO_Port GPIOA
#define OUT_IPG_STATUS_R_TP10_Pin GPIO_PIN_10
#define OUT_IPG_STATUS_R_TP10_GPIO_Port GPIOC
#define OUT_IPG_STATUS_B_TP12_Pin GPIO_PIN_11
#define OUT_IPG_STATUS_B_TP12_GPIO_Port GPIOC
#define OUT_CONNECTION_R_TP1_Pin GPIO_PIN_12
#define OUT_CONNECTION_R_TP1_GPIO_Port GPIOC
#define OUT_CONNECTION_G_TP2_Pin GPIO_PIN_0
#define OUT_CONNECTION_G_TP2_GPIO_Port GPIOD
#define OUT_ALARM_R_TP4_Pin GPIO_PIN_1
#define OUT_ALARM_R_TP4_GPIO_Port GPIOD
#define OUT_ALARM_G_TP5_Pin GPIO_PIN_2
#define OUT_ALARM_G_TP5_GPIO_Port GPIOD
#define OUT_ALARM_B_TP6_Pin GPIO_PIN_3
#define OUT_ALARM_B_TP6_GPIO_Port GPIOD
#define OUT_BATTERY_OK_TP63_Pin GPIO_PIN_4
#define OUT_BATTERY_OK_TP63_GPIO_Port GPIOD
#define OUT_5V_TP43_Pin GPIO_PIN_5
#define OUT_5V_TP43_GPIO_Port GPIOD
#define OUT_BAT_POS_TP36_Pin GPIO_PIN_6
#define OUT_BAT_POS_TP36_GPIO_Port GPIOD
#define OUT_VCC_AMP_TP45_Pin GPIO_PIN_7
#define OUT_VCC_AMP_TP45_GPIO_Port GPIOD
#define OUT_VBAT_TP51_Pin GPIO_PIN_3
#define OUT_VBAT_TP51_GPIO_Port GPIOB
#define OUT_SPK_POWER_TP42_Pin GPIO_PIN_4
#define OUT_SPK_POWER_TP42_GPIO_Port GPIOB
#define OUT_PRO_MCU_Pin GPIO_PIN_5
#define OUT_PRO_MCU_GPIO_Port GPIOB
#define OUT_PRO_BLE_Pin GPIO_PIN_6
#define OUT_PRO_BLE_GPIO_Port GPIOB
#define OUT_PSU_1K_PCBA_Pin GPIO_PIN_7
#define OUT_PSU_1K_PCBA_GPIO_Port GPIOB
#define OUT_CURRENT_PCBA_Pin GPIO_PIN_8
#define OUT_CURRENT_PCBA_GPIO_Port GPIOB
#define OUT_PSU_PCBA_Pin GPIO_PIN_9
#define OUT_PSU_PCBA_GPIO_Port GPIOB
#define OUT_CURRENT_OFF_Pin GPIO_PIN_0
#define OUT_CURRENT_OFF_GPIO_Port GPIOE
#define OUT_PSU_ON_Pin GPIO_PIN_1
#define OUT_PSU_ON_GPIO_Port GPIOE

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
