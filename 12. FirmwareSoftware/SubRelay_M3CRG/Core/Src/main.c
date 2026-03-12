/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define 	ON              GPIO_PIN_SET
#define 	OFF        	    GPIO_PIN_RESET

#define 	SizeOfBuff		  9
#define 	debounceDelay 	20

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
// #define   RELAY_OUT(x, y, z)    HAL_GPIO_WritePin(OUT_STEP1_GPIO_Port, OUT_STEP1_Pin, y);

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
TIM_HandleTypeDef htim1;

UART_HandleTypeDef huart1;
DMA_HandleTypeDef hdma_usart1_rx;

/* USER CODE BEGIN PV */
uint8_t RX_Data[SizeOfBuff] = {0};
uint8_t TX_Data[SizeOfBuff] = {0};
uint8_t isReceived = 0x00;
uint8_t outputState = 0;
uint8_t numberRL = 0;

uint8_t lenOftempChar = 0;
char tempChar[50] = {0};

uint8_t check_PCBA;
uint8_t state_PCBA;
uint8_t old_PCBA;
uint32_t debounceTime = 20;
uint16_t timer_interval = 0;
float interval = 0;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_TIM1_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void Init_All_Channel(void) {
  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOE, LED_USER_Pin|OUT_CRG_FAULT_G_TP26_Pin|OUT_CRG_FAULT_R_TP25_Pin|OUT_CRG_STATUS_R_TP19_Pin
                          |OUT_CRG_STATUS_G_TP20_Pin|OUT_CRG_STATUS_B_TP21_Pin|OUT_CRG_BATTERY_R_TP22_Pin|OUT_CRG_BATTERY_G_TP23_Pin
                          |OUT_CRG_BATTERY_B_TP24_Pin|OUT_PRO_GUI_CHARGE_Pin|OUT_CURRENT_OFF_Pin|OUT_PSU_ON_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, OUT_INTERVAL_BATTERY_OK_TP63_Pin|OUT_nRESET_TP41_Pin|OUT_COUPLING_G_TP8_Pin|OUT_COUPLING_B_TP9_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, OUT_DMM_LED_Pin|OUT_INTERVAL_OSC_ENABLE_TP34_Pin|OUT_PSU_VDD_TP40_Pin|OUT_IPG_STATUS_G_TP11_Pin
                          |OUT_CONNECTION_B_TP3_Pin|OUT_VDD_TP40_Pin|OUT_IPG_STATUS_R_TP10_Pin|OUT_IPG_STATUS_B_TP12_Pin
                          |OUT_CONNECTION_R_TP1_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, OUT_SPEAKER_TEST_Pin|OUT_OSC_ENABLE_TP34_Pin|OUT_CRG_FAULT_B_TP27_Pin|OUT_ONOFF_BUTTON_TP30_Pin
                          |OUT_START_BUTTON_TP29_Pin|OUT_COIL_TEMP_MEAS_TP33_Pin|OUT_PAUSE_BUTTON_TP28_Pin|OUT_E2_LOAD_TP43_Pin
                          |OUT_RES_SPEAKER_Pin|OUT_VBAT_TP51_Pin|OUT_SPK_POWER_TP42_Pin|OUT_PRO_MCU_Pin
                          |OUT_PRO_BLE_Pin|OUT_PSU_1K_PCBA_Pin|OUT_CURRENT_PCBA_Pin|OUT_PSU_PCBA_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, OUT_IPG_BATTERY_R_TP13_Pin|OUT_IPG_BATTERY_G_TP14_Pin|OUT_IPG_BATTERY_B_TP15_Pin|OUT_IPG_FAULT_R_TP16_Pin
                          |OUT_IPG_FAULT_G_TP17_Pin|OUT_IPG_FAULT_B_TP18_Pin|OUT_COUPLING_R_TP7_Pin|OUT_E1_LOAD_TP45_Pin
                          |OUT_CONNECTION_G_TP2_Pin|OUT_ALARM_R_TP4_Pin|OUT_ALARM_G_TP5_Pin|OUT_ALARM_B_TP6_Pin
                          |OUT_BATTERY_OK_TP63_Pin|OUT_5V_TP43_Pin|OUT_BAT_POS_TP36_Pin|OUT_VCC_AMP_TP45_Pin, GPIO_PIN_RESET);
}
//--------Test LED---Testpoint TP01 ---> TP27----------------
uint8_t TestLED(uint8_t channel, uint8_t state) {
  //------Process data Received------------------------------
  switch (channel) {
    case 1: HAL_GPIO_WritePin(OUT_CONNECTION_R_TP1_GPIO_Port, OUT_CONNECTION_R_TP1_Pin, state);
			  	  break;
    case 2: HAL_GPIO_WritePin(OUT_CONNECTION_G_TP2_GPIO_Port, OUT_CONNECTION_G_TP2_Pin, state);
			  		break;
    case 3: HAL_GPIO_WritePin(OUT_CONNECTION_B_TP3_GPIO_Port, OUT_CONNECTION_B_TP3_Pin, state);
			  		break;
    case 4: HAL_GPIO_WritePin(OUT_ALARM_R_TP4_GPIO_Port, OUT_ALARM_R_TP4_Pin, state);
			  		break;
    case 5: HAL_GPIO_WritePin(OUT_ALARM_G_TP5_GPIO_Port, OUT_ALARM_G_TP5_Pin, state);
			  		break;
    case 6: HAL_GPIO_WritePin(OUT_ALARM_B_TP6_GPIO_Port, OUT_ALARM_B_TP6_Pin, state);
			  		break;
    case 7: HAL_GPIO_WritePin(OUT_COUPLING_R_TP7_GPIO_Port, OUT_COUPLING_R_TP7_Pin, state);
			  		break;
    case 8: HAL_GPIO_WritePin(OUT_COUPLING_G_TP8_GPIO_Port, OUT_COUPLING_G_TP8_Pin, state);
			  		break;
    case 9: HAL_GPIO_WritePin(OUT_COUPLING_B_TP9_GPIO_Port, OUT_COUPLING_B_TP9_Pin, state);
			  		break;
    case 10:HAL_GPIO_WritePin(OUT_IPG_STATUS_R_TP10_GPIO_Port, OUT_IPG_STATUS_R_TP10_Pin, state);
			  		break;
    case 11:HAL_GPIO_WritePin(OUT_IPG_STATUS_G_TP11_GPIO_Port, OUT_IPG_STATUS_G_TP11_Pin, state);
			  		break;
    case 12:HAL_GPIO_WritePin(OUT_IPG_STATUS_B_TP12_GPIO_Port, OUT_IPG_STATUS_B_TP12_Pin, state);
			  		break;
    case 13:HAL_GPIO_WritePin(OUT_IPG_BATTERY_R_TP13_GPIO_Port, OUT_IPG_BATTERY_R_TP13_Pin, state);
			  		break;
    case 14:HAL_GPIO_WritePin(OUT_IPG_BATTERY_G_TP14_GPIO_Port, OUT_IPG_BATTERY_G_TP14_Pin, state);
			  		break;
    case 15:HAL_GPIO_WritePin(OUT_IPG_BATTERY_B_TP15_GPIO_Port, OUT_IPG_BATTERY_B_TP15_Pin, state);
			  		break;
    case 16:HAL_GPIO_WritePin(OUT_IPG_FAULT_R_TP16_GPIO_Port, OUT_IPG_FAULT_R_TP16_Pin, state);
			  		break;
    case 17:HAL_GPIO_WritePin(OUT_IPG_FAULT_G_TP17_GPIO_Port, OUT_IPG_FAULT_G_TP17_Pin, state);
			  		break;
    case 18:HAL_GPIO_WritePin(OUT_IPG_FAULT_B_TP18_GPIO_Port, OUT_IPG_FAULT_B_TP18_Pin, state);
			  		break;
    case 19:HAL_GPIO_WritePin(OUT_CRG_STATUS_R_TP19_GPIO_Port, OUT_CRG_STATUS_R_TP19_Pin, state);
			  		break;
    case 20:HAL_GPIO_WritePin(OUT_CRG_STATUS_G_TP20_GPIO_Port, OUT_CRG_STATUS_G_TP20_Pin, state);
			  		break;
    case 21:HAL_GPIO_WritePin(OUT_CRG_STATUS_B_TP21_GPIO_Port, OUT_CRG_STATUS_B_TP21_Pin, state);
			  		break;
    case 22:HAL_GPIO_WritePin(OUT_CRG_BATTERY_R_TP22_GPIO_Port, OUT_CRG_BATTERY_R_TP22_Pin, state);
			  		break;
    case 23:HAL_GPIO_WritePin(OUT_CRG_BATTERY_G_TP23_GPIO_Port, OUT_CRG_BATTERY_G_TP23_Pin, state);
			  		break;
    case 24:HAL_GPIO_WritePin(OUT_CRG_BATTERY_B_TP24_GPIO_Port, OUT_CRG_BATTERY_B_TP24_Pin, state);
			  		break;
    case 25:HAL_GPIO_WritePin(OUT_CRG_FAULT_R_TP25_GPIO_Port, OUT_CRG_FAULT_R_TP25_Pin, state);
			  		break;
    case 26:HAL_GPIO_WritePin(OUT_CRG_FAULT_G_TP26_GPIO_Port, OUT_CRG_FAULT_G_TP26_Pin, state);
			  		break;
    case 27:HAL_GPIO_WritePin(OUT_CRG_FAULT_B_TP27_GPIO_Port, OUT_CRG_FAULT_B_TP27_Pin, state);
			  		break;
    default: return HAL_ERROR;
            break;
  }
  return HAL_OK;
}
//--------TestPoint------------------------------------------
uint8_t TestPoint(uint8_t channel, uint8_t state) {
  //------Process data Received------------------------------
  switch (channel) {
		case 28:HAL_GPIO_WritePin(OUT_PAUSE_BUTTON_TP28_GPIO_Port, OUT_PAUSE_BUTTON_TP28_Pin, state);
			  		break;
		case 29:HAL_GPIO_WritePin(OUT_START_BUTTON_TP29_GPIO_Port, OUT_START_BUTTON_TP29_Pin, state);
			  		break;
    case 30:HAL_GPIO_WritePin(OUT_ONOFF_BUTTON_TP30_GPIO_Port, OUT_ONOFF_BUTTON_TP30_Pin, state);
			  		break;
    case 33:HAL_GPIO_WritePin(OUT_COIL_TEMP_MEAS_TP33_GPIO_Port, OUT_COIL_TEMP_MEAS_TP33_Pin, state);
			  	  break;
    case 40:HAL_GPIO_WritePin(OUT_VDD_TP40_GPIO_Port, OUT_VDD_TP40_Pin, state);
			  		break;
    case 41:HAL_GPIO_WritePin(OUT_nRESET_TP41_GPIO_Port, OUT_nRESET_TP41_Pin, state);
			  		break;
    case 43:HAL_GPIO_WritePin(OUT_5V_TP43_GPIO_Port, OUT_5V_TP43_Pin, state);
			  		break;
    case 63:HAL_GPIO_WritePin(OUT_BATTERY_OK_TP63_GPIO_Port, OUT_BATTERY_OK_TP63_Pin, state);
			  		break;
    case 36:HAL_GPIO_WritePin(OUT_BAT_POS_TP36_GPIO_Port, OUT_BAT_POS_TP36_Pin, state);
			  		break;
    case 51:HAL_GPIO_WritePin(OUT_VBAT_TP51_GPIO_Port, OUT_VBAT_TP51_Pin, state);
			  		break;
    case 45:HAL_GPIO_WritePin(OUT_VCC_AMP_TP45_GPIO_Port, OUT_VCC_AMP_TP45_Pin, state);
			  		break;
    case 42:HAL_GPIO_WritePin(OUT_SPK_POWER_TP42_GPIO_Port, OUT_SPK_POWER_TP42_Pin, state);
			  		break;
    case 34:HAL_GPIO_WritePin(OUT_OSC_ENABLE_TP34_GPIO_Port, OUT_OSC_ENABLE_TP34_Pin, state);
			  		break;
    default: return HAL_ERROR;
            break;
  }
  return HAL_OK;
}
//--------RelayOut------------------------------------------
uint8_t RelayOut(uint8_t channel, uint8_t state) {
  //------Process data Received------------------------------
  switch (channel) {
		case 1: HAL_GPIO_WritePin(OUT_PSU_PCBA_GPIO_Port, OUT_PSU_PCBA_Pin, state);
			  		break;
		case 2: HAL_GPIO_WritePin(OUT_PSU_1K_PCBA_GPIO_Port, OUT_PSU_1K_PCBA_Pin, state);
			  		break;
    case 4: HAL_GPIO_WritePin(OUT_CURRENT_PCBA_GPIO_Port, OUT_CURRENT_PCBA_Pin, state);
			  		break;
    case 5: HAL_GPIO_WritePin(OUT_CURRENT_OFF_GPIO_Port, OUT_CURRENT_OFF_Pin, state);
			  	  break;
    case 6: HAL_GPIO_WritePin(OUT_PSU_ON_GPIO_Port, OUT_PSU_ON_Pin, state);
			  		break;
    case 11:HAL_GPIO_WritePin(OUT_PSU_VDD_TP40_GPIO_Port, OUT_PSU_VDD_TP40_Pin, state);
			  		break;
    case 12:HAL_GPIO_WritePin(OUT_E1_LOAD_TP45_GPIO_Port, OUT_E1_LOAD_TP45_Pin, state);
			  		break;
    case 13:HAL_GPIO_WritePin(OUT_E2_LOAD_TP43_GPIO_Port, OUT_E2_LOAD_TP43_Pin, state);
			  		break;
    case 14:HAL_GPIO_WritePin(OUT_RES_SPEAKER_GPIO_Port, OUT_RES_SPEAKER_Pin, state);
			  		break;
    case 34:HAL_GPIO_WritePin(OUT_INTERVAL_OSC_ENABLE_TP34_GPIO_Port, OUT_INTERVAL_OSC_ENABLE_TP34_Pin, state);
			  		break;
    case 35:HAL_GPIO_WritePin(OUT_INTERVAL_BATTERY_OK_TP63_GPIO_Port, OUT_INTERVAL_BATTERY_OK_TP63_Pin, state);
			  		break;
    case 36:HAL_GPIO_WritePin(OUT_SPEAKER_TEST_GPIO_Port, OUT_SPEAKER_TEST_Pin, state);
			  		break;
    case 46:HAL_GPIO_WritePin(OUT_DMM_LED_GPIO_Port, OUT_DMM_LED_Pin, state);
			  		break;
    default: return HAL_ERROR;
            break;
  }
  return HAL_OK;
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_USART1_UART_Init();
  MX_TIM1_Init();
  /* USER CODE BEGIN 2 */
  check_PCBA = HAL_GPIO_ReadPin(MCU_CLOSE_PCBA_GPIO_Port, MCU_CLOSE_PCBA_Pin);
  state_PCBA = check_PCBA;
  old_PCBA = state_PCBA;
  //----------------------------------------------------------
  HAL_UARTEx_ReceiveToIdle_DMA(&huart1, RX_Data, SizeOfBuff);
  //__HAL_DMA_DISABLE_IT(&hdma_usart1_rx, DMA_IT_HT);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    //-------------Check PCBA-----------------------------------------
	  check_PCBA = HAL_GPIO_ReadPin(MCU_CLOSE_PCBA_GPIO_Port, MCU_CLOSE_PCBA_Pin);
	  if (check_PCBA != old_PCBA) {
		  old_PCBA = check_PCBA;
		  debounceTime = HAL_GetTick();
	  }
	  if ((HAL_GetTick() - debounceTime) > debounceDelay) {
		  if (check_PCBA != state_PCBA) {  
			  if (check_PCBA == GPIO_PIN_SET) {
				  NVIC_SystemReset();
			  }
        state_PCBA = check_PCBA;
        isReceived = 0x00;
		  }
	  }
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    //-------------------------------------------------------------
    if (isReceived == 0xFF) {
      //---  INIT_ALL\n  -----------------
      if ((RX_Data[0] == 'I')&&(RX_Data[1] == 'N')&&(RX_Data[2] == 'I')&&(RX_Data[3] == 'T')) {			
			  Init_All_Channel();
			  lenOftempChar = sprintf(tempChar, "%s", "INIT_ALL_OK\n");
		  }  
      else if ((RX_Data[0] == 'S')&&(RX_Data[1] == 'T')) {	
        //---  ST_PCBA?\n  --->  PCBA_CLOSE\n     --->  PCBA_OPEN\n			 	
        if ((RX_Data[3] == 'P')&&(RX_Data[4] == 'C')&&(RX_Data[5] == 'B')&&(RX_Data[6] == 'A')) {		 
          if (GPIO_PIN_RESET == state_PCBA) {
            lenOftempChar = sprintf(tempChar, "%s", "PCBA_CLOSE\n");
          }
          else {
            lenOftempChar = sprintf(tempChar, "%s", "PCBA_OPEN\n");
          }
        }
        //---  ST_FIXT?\n  --->  FIXTURE_CLOSE\n  --->  FIXTURE_OPEN\n
        else if ((RX_Data[3] == 'F')&&(RX_Data[4] == 'I')&&(RX_Data[5] == 'X')&&(RX_Data[6] == 'T')) {		
          if (GPIO_PIN_RESET == HAL_GPIO_ReadPin(MCU_CLOSE_FT_GPIO_Port, MCU_CLOSE_FT_Pin)) {
            lenOftempChar = sprintf(tempChar, "%s", "FIXTURE_CLOSE\n");
          }
          else {
            lenOftempChar = sprintf(tempChar, "%s", "FIXTURE_OPEN\n");
          }
        }
      } 
      else if ((RX_Data[0] == 'P')&&(RX_Data[1] == 'R')&&(RX_Data[2] == 'O')&&(RX_Data[3] == 'G')) {	
        //------PROG_GUI\n--------------------------------------------
        if ((RX_Data[5] == 'G')&&(RX_Data[6] == 'U')&&(RX_Data[7] == 'I')) {	
          HAL_GPIO_WritePin(OUT_PRO_GUI_CHARGE_GPIO_Port, OUT_PRO_GUI_CHARGE_Pin, GPIO_PIN_SET);
          HAL_GPIO_WritePin(OUT_PRO_MCU_GPIO_Port, OUT_PRO_MCU_Pin, GPIO_PIN_SET);    
        }
        //------PROG_CHA\n--------------------------------------------
        else if ((RX_Data[5] == 'C')&&(RX_Data[6] == 'H')&&(RX_Data[7] == 'A')) {	
          HAL_GPIO_WritePin(OUT_PRO_GUI_CHARGE_GPIO_Port, OUT_PRO_GUI_CHARGE_Pin, GPIO_PIN_RESET);
          HAL_GPIO_WritePin(OUT_PRO_MCU_GPIO_Port, OUT_PRO_MCU_Pin, GPIO_PIN_SET);
        }
        //------PROG_NRF\n--------------------------------------------
        else if ((RX_Data[5] == 'N')&&(RX_Data[6] == 'R')&&(RX_Data[7] == 'F')) {	
          HAL_GPIO_WritePin(OUT_PRO_BLE_GPIO_Port, OUT_PRO_BLE_Pin, GPIO_PIN_SET);
        }
        //------PROG_OFF\n--------------------------------------------
        else if ((RX_Data[5] == 'O')&&(RX_Data[6] == 'F')&&(RX_Data[7] == 'F')) {	
          HAL_GPIO_WritePin(OUT_PRO_BLE_GPIO_Port, OUT_PRO_BLE_Pin, GPIO_PIN_RESET);
          HAL_GPIO_WritePin(OUT_PRO_MCU_GPIO_Port, OUT_PRO_MCU_Pin, GPIO_PIN_RESET);
          HAL_GPIO_WritePin(OUT_PRO_GUI_CHARGE_GPIO_Port, OUT_PRO_GUI_CHARGE_Pin, GPIO_PIN_RESET);
        }
        lenOftempChar = sprintf(tempChar, "%s", "Programing_xx_OK\n");
      }
      //------INTERVAL\n--------------------------------------------
      else if ((RX_Data[0] == 'I')&&(RX_Data[1] == 'N')&&(RX_Data[2] == 'T')&&(RX_Data[3] == 'E')&&(RX_Data[4] == 'R')&&
               (RX_Data[5] == 'V')&&(RX_Data[6] == 'A')&&(RX_Data[7] == 'L')) {	
        interval = (float)timer_interval/100.0f;
        lenOftempChar = sprintf(tempChar, "%.2f\n", interval);     
      }
      else {
        //------Identify State Output------------------------------
        if ((RX_Data[6] == 'O')&&(RX_Data[7] == 'N')) {				     // ON
          outputState = GPIO_PIN_SET;
        }
        else if ((RX_Data[6] == 'O')&&(RX_Data[7] == 'F')) {			 // OF
          outputState = GPIO_PIN_RESET;
        }	
        //------Identify Relays------------------------------------
        numberRL = 0;
			  for (uint8_t i = 3; i < 5; i++) {
				  numberRL = numberRL*10 + RX_Data[i] - 48;
			  }
        //---  TP_xx_ON\n  ---  TP_xx_OF\n
        if ((RX_Data[0] == 'T')&&(RX_Data[1] == 'P')) {				       // TP_xx		    
          if (HAL_OK == TestPoint(numberRL, outputState)) {
            lenOftempChar = sprintf(tempChar, "%s", "TestPoint_xx_OK\n");
          }
          else {
            lenOftempChar = sprintf(tempChar, "%s", "Wrong Command\n"); 
          }
        }
        //---  TL_xx_ON\n  ---  TL_xx_OF\n
        else if ((RX_Data[0] == 'T')&&(RX_Data[1] == 'L')) {				 // TL_xx		
          if (HAL_OK == TestLED(numberRL, outputState)) {
            lenOftempChar = sprintf(tempChar, "%s", "TestLED_xx_OK\n");
          }
          else {
            lenOftempChar = sprintf(tempChar, "%s", "Wrong Command\n"); 
          }
        }
        //---  RL_xx_ON\n  ---  RL_xx_OF\n
        else if ((RX_Data[0] == 'R')&&(RX_Data[1] == 'L')) {				 // RL_xx		
          if (HAL_OK == RelayOut(numberRL, outputState)) {  
            lenOftempChar = sprintf(tempChar, "%s", "RelayOut_xx_OK\n");
          }
          else {
            lenOftempChar = sprintf(tempChar, "%s", "Wrong Command\n"); 
          }
        }
      }
      HAL_UART_Transmit_IT(&huart1, (uint8_t *) tempChar, lenOftempChar);
      isReceived = 0x00;
    }   
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI_DIV2;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief TIM1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM1_Init(void)
{

  /* USER CODE BEGIN TIM1_Init 0 */

  /* USER CODE END TIM1_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM1_Init 1 */

  /* USER CODE END TIM1_Init 1 */
  htim1.Instance = TIM1;
  htim1.Init.Prescaler = 360-1;
  htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim1.Init.Period = 65535;
  htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim1.Init.RepetitionCounter = 0;
  htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim1, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM1_Init 2 */

  /* USER CODE END TIM1_Init 2 */

}

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}

/**
  * Enable DMA controller clock
  */
static void MX_DMA_Init(void)
{

  /* DMA controller clock enable */
  __HAL_RCC_DMA1_CLK_ENABLE();

  /* DMA interrupt init */
  /* DMA1_Channel5_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Channel5_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Channel5_IRQn);

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOE, LED_USER_Pin|OUT_CRG_FAULT_G_TP26_Pin|OUT_CRG_FAULT_R_TP25_Pin|OUT_CRG_STATUS_R_TP19_Pin
                          |OUT_CRG_STATUS_G_TP20_Pin|OUT_CRG_STATUS_B_TP21_Pin|OUT_CRG_BATTERY_R_TP22_Pin|OUT_CRG_BATTERY_G_TP23_Pin
                          |OUT_CRG_BATTERY_B_TP24_Pin|OUT_PRO_GUI_CHARGE_Pin|OUT_CURRENT_OFF_Pin|OUT_PSU_ON_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, OUT_INTERVAL_BATTERY_OK_TP63_Pin|OUT_nRESET_TP41_Pin|OUT_COUPLING_G_TP8_Pin|OUT_COUPLING_B_TP9_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, OUT_DMM_LED_Pin|OUT_INTERVAL_OSC_ENABLE_TP34_Pin|OUT_PSU_VDD_TP40_Pin|OUT_IPG_STATUS_G_TP11_Pin
                          |OUT_CONNECTION_B_TP3_Pin|OUT_VDD_TP40_Pin|OUT_IPG_STATUS_R_TP10_Pin|OUT_IPG_STATUS_B_TP12_Pin
                          |OUT_CONNECTION_R_TP1_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, OUT_SPEAKER_TEST_Pin|OUT_OSC_ENABLE_TP34_Pin|OUT_CRG_FAULT_B_TP27_Pin|OUT_ONOFF_BUTTON_TP30_Pin
                          |OUT_START_BUTTON_TP29_Pin|OUT_COIL_TEMP_MEAS_TP33_Pin|OUT_PAUSE_BUTTON_TP28_Pin|OUT_E2_LOAD_TP43_Pin
                          |OUT_RES_SPEAKER_Pin|OUT_VBAT_TP51_Pin|OUT_SPK_POWER_TP42_Pin|OUT_PRO_MCU_Pin
                          |OUT_PRO_BLE_Pin|OUT_PSU_1K_PCBA_Pin|OUT_CURRENT_PCBA_Pin|OUT_PSU_PCBA_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, OUT_IPG_BATTERY_R_TP13_Pin|OUT_IPG_BATTERY_G_TP14_Pin|OUT_IPG_BATTERY_B_TP15_Pin|OUT_IPG_FAULT_R_TP16_Pin
                          |OUT_IPG_FAULT_G_TP17_Pin|OUT_IPG_FAULT_B_TP18_Pin|OUT_COUPLING_R_TP7_Pin|OUT_E1_LOAD_TP45_Pin
                          |OUT_CONNECTION_G_TP2_Pin|OUT_ALARM_R_TP4_Pin|OUT_ALARM_G_TP5_Pin|OUT_ALARM_B_TP6_Pin
                          |OUT_BATTERY_OK_TP63_Pin|OUT_5V_TP43_Pin|OUT_BAT_POS_TP36_Pin|OUT_VCC_AMP_TP45_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : SW_USER_Pin */
  GPIO_InitStruct.Pin = SW_USER_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(SW_USER_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : LED_USER_Pin OUT_CRG_FAULT_G_TP26_Pin OUT_CRG_FAULT_R_TP25_Pin OUT_CRG_STATUS_R_TP19_Pin
                           OUT_CRG_STATUS_G_TP20_Pin OUT_CRG_STATUS_B_TP21_Pin OUT_CRG_BATTERY_R_TP22_Pin OUT_CRG_BATTERY_G_TP23_Pin
                           OUT_CRG_BATTERY_B_TP24_Pin OUT_PRO_GUI_CHARGE_Pin OUT_CURRENT_OFF_Pin OUT_PSU_ON_Pin */
  GPIO_InitStruct.Pin = LED_USER_Pin|OUT_CRG_FAULT_G_TP26_Pin|OUT_CRG_FAULT_R_TP25_Pin|OUT_CRG_STATUS_R_TP19_Pin
                          |OUT_CRG_STATUS_G_TP20_Pin|OUT_CRG_STATUS_B_TP21_Pin|OUT_CRG_BATTERY_R_TP22_Pin|OUT_CRG_BATTERY_G_TP23_Pin
                          |OUT_CRG_BATTERY_B_TP24_Pin|OUT_PRO_GUI_CHARGE_Pin|OUT_CURRENT_OFF_Pin|OUT_PSU_ON_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /*Configure GPIO pins : MCU_CLOSE_FT_Pin MCU_CLOSE_PCBA_Pin */
  GPIO_InitStruct.Pin = MCU_CLOSE_FT_Pin|MCU_CLOSE_PCBA_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : MCU_TEST_INTERVAL_Pin */
  GPIO_InitStruct.Pin = MCU_TEST_INTERVAL_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(MCU_TEST_INTERVAL_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : OUT_INTERVAL_BATTERY_OK_TP63_Pin OUT_nRESET_TP41_Pin OUT_COUPLING_G_TP8_Pin OUT_COUPLING_B_TP9_Pin */
  GPIO_InitStruct.Pin = OUT_INTERVAL_BATTERY_OK_TP63_Pin|OUT_nRESET_TP41_Pin|OUT_COUPLING_G_TP8_Pin|OUT_COUPLING_B_TP9_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : OUT_DMM_LED_Pin OUT_INTERVAL_OSC_ENABLE_TP34_Pin OUT_PSU_VDD_TP40_Pin OUT_IPG_STATUS_G_TP11_Pin
                           OUT_CONNECTION_B_TP3_Pin OUT_VDD_TP40_Pin OUT_IPG_STATUS_R_TP10_Pin OUT_IPG_STATUS_B_TP12_Pin
                           OUT_CONNECTION_R_TP1_Pin */
  GPIO_InitStruct.Pin = OUT_DMM_LED_Pin|OUT_INTERVAL_OSC_ENABLE_TP34_Pin|OUT_PSU_VDD_TP40_Pin|OUT_IPG_STATUS_G_TP11_Pin
                          |OUT_CONNECTION_B_TP3_Pin|OUT_VDD_TP40_Pin|OUT_IPG_STATUS_R_TP10_Pin|OUT_IPG_STATUS_B_TP12_Pin
                          |OUT_CONNECTION_R_TP1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : OUT_SPEAKER_TEST_Pin OUT_OSC_ENABLE_TP34_Pin OUT_CRG_FAULT_B_TP27_Pin OUT_ONOFF_BUTTON_TP30_Pin
                           OUT_START_BUTTON_TP29_Pin OUT_COIL_TEMP_MEAS_TP33_Pin OUT_PAUSE_BUTTON_TP28_Pin OUT_E2_LOAD_TP43_Pin
                           OUT_RES_SPEAKER_Pin OUT_VBAT_TP51_Pin OUT_SPK_POWER_TP42_Pin OUT_PRO_MCU_Pin
                           OUT_PRO_BLE_Pin OUT_PSU_1K_PCBA_Pin OUT_CURRENT_PCBA_Pin OUT_PSU_PCBA_Pin */
  GPIO_InitStruct.Pin = OUT_SPEAKER_TEST_Pin|OUT_OSC_ENABLE_TP34_Pin|OUT_CRG_FAULT_B_TP27_Pin|OUT_ONOFF_BUTTON_TP30_Pin
                          |OUT_START_BUTTON_TP29_Pin|OUT_COIL_TEMP_MEAS_TP33_Pin|OUT_PAUSE_BUTTON_TP28_Pin|OUT_E2_LOAD_TP43_Pin
                          |OUT_RES_SPEAKER_Pin|OUT_VBAT_TP51_Pin|OUT_SPK_POWER_TP42_Pin|OUT_PRO_MCU_Pin
                          |OUT_PRO_BLE_Pin|OUT_PSU_1K_PCBA_Pin|OUT_CURRENT_PCBA_Pin|OUT_PSU_PCBA_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : OUT_IPG_BATTERY_R_TP13_Pin OUT_IPG_BATTERY_G_TP14_Pin OUT_IPG_BATTERY_B_TP15_Pin OUT_IPG_FAULT_R_TP16_Pin
                           OUT_IPG_FAULT_G_TP17_Pin OUT_IPG_FAULT_B_TP18_Pin OUT_COUPLING_R_TP7_Pin OUT_E1_LOAD_TP45_Pin
                           OUT_CONNECTION_G_TP2_Pin OUT_ALARM_R_TP4_Pin OUT_ALARM_G_TP5_Pin OUT_ALARM_B_TP6_Pin
                           OUT_BATTERY_OK_TP63_Pin OUT_5V_TP43_Pin OUT_BAT_POS_TP36_Pin OUT_VCC_AMP_TP45_Pin */
  GPIO_InitStruct.Pin = OUT_IPG_BATTERY_R_TP13_Pin|OUT_IPG_BATTERY_G_TP14_Pin|OUT_IPG_BATTERY_B_TP15_Pin|OUT_IPG_FAULT_R_TP16_Pin
                          |OUT_IPG_FAULT_G_TP17_Pin|OUT_IPG_FAULT_B_TP18_Pin|OUT_COUPLING_R_TP7_Pin|OUT_E1_LOAD_TP45_Pin
                          |OUT_CONNECTION_G_TP2_Pin|OUT_ALARM_R_TP4_Pin|OUT_ALARM_G_TP5_Pin|OUT_ALARM_B_TP6_Pin
                          |OUT_BATTERY_OK_TP63_Pin|OUT_5V_TP43_Pin|OUT_BAT_POS_TP36_Pin|OUT_VCC_AMP_TP45_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI9_5_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size) {
  if (huart->Instance == huart1.Instance) {
		if (Size == SizeOfBuff) {
			isReceived = 0xFF;
		}
		HAL_UARTEx_ReceiveToIdle_DMA(huart, RX_Data, SizeOfBuff);
		//__HAL_DMA_DISABLE_IT(&hdma_usart1_rx, DMA_IT_HT);
	}
}
//------------------------------------------------
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
  if (GPIO_Pin == MCU_TEST_INTERVAL_Pin) {
    timer_interval = 0;
    if (GPIO_PIN_SET == HAL_GPIO_ReadPin(MCU_TEST_INTERVAL_GPIO_Port, MCU_TEST_INTERVAL_Pin)) {
      //-----Rising EDGE------------------
      HAL_TIM_Base_Stop(&htim1);
      timer_interval = __HAL_TIM_GET_COUNTER(&htim1);
    }
    else {
      //-----Falling EDGE------------------
      HAL_TIM_Base_Stop(&htim1);
      __HAL_TIM_SET_COUNTER(&htim1, 0);
      HAL_TIM_Base_Start(&htim1);
    }
  }
}


/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
