/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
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
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>
#include "usart.h"
#include "adc.h"
#include "ssd1306.h"
#include "i2c.h"
#include "app_flags.h"
#include "app_config.h"
#include "app_modes.h"
#include "app_thresholds.h"
#include "app_messages.h"
#include "app_debug.h"
#include "display_driver.h"
#include "sensor_driver.h"
#include "sensor_potentiometer.h"
#include "sel.h"
#include "app_log.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */


/* USER CODE END Variables */
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for SensorTask */
osThreadId_t SensorTaskHandle;
const osThreadAttr_t SensorTask_attributes = {
  .name = "SensorTask",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for ControlTask */
osThreadId_t ControlTaskHandle;
const osThreadAttr_t ControlTask_attributes = {
  .name = "ControlTask",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for OutputTask */
osThreadId_t OutputTaskHandle;
const osThreadAttr_t OutputTask_attributes = {
  .name = "OutputTask",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for DisplayTask */
osThreadId_t DisplayTaskHandle;
const osThreadAttr_t DisplayTask_attributes = {
  .name = "DisplayTask",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for SELTask */
osThreadId_t SELTaskHandle;
const osThreadAttr_t SELTask_attributes = {
  .name = "SELTask",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for LogTask */
osThreadId_t LogTaskHandle;
const osThreadAttr_t LogTask_attributes = {
  .name = "LogTask",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for SensorQueue */
osMessageQueueId_t SensorQueueHandle;
const osMessageQueueAttr_t SensorQueue_attributes = {
  .name = "SensorQueue"
};
/* Definitions for OutputQueue */
osMessageQueueId_t OutputQueueHandle;
const osMessageQueueAttr_t OutputQueue_attributes = {
  .name = "OutputQueue"
};
/* Definitions for DisplayQueue */
osMessageQueueId_t DisplayQueueHandle;
const osMessageQueueAttr_t DisplayQueue_attributes = {
  .name = "DisplayQueue"
};
/* Definitions for SELQueue */
osMessageQueueId_t SELQueueHandle;
const osMessageQueueAttr_t SELQueue_attributes = {
  .name = "SELQueue"
};
/* Definitions for LogQueue */
osMessageQueueId_t LogQueueHandle;
const osMessageQueueAttr_t LogQueue_attributes = {
  .name = "LogQueue"
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);
void StartSensorTask(void *argument);
void StartControlTask(void *argument);
void StartOutputTask(void *argument);
void StartDisplayTask(void *argument);
void StartSELTask(void *argument);
void StartLogTask(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */
  // Initialize the log mutex before any tasks start
  app_log_init();
  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* Create the queue(s) */
  /* creation of SensorQueue */
  SensorQueueHandle = osMessageQueueNew (16, sizeof(uint32_t), &SensorQueue_attributes);

  /* creation of OutputQueue */
  OutputQueueHandle = osMessageQueueNew (8, sizeof(uint32_t), &OutputQueue_attributes);

  /* creation of DisplayQueue */
  DisplayQueueHandle = osMessageQueueNew (8, 16, &DisplayQueue_attributes);

  /* creation of SELQueue */
  SELQueueHandle = osMessageQueueNew (16, 20, &SELQueue_attributes);

  /* creation of LogQueue */
  LogQueueHandle = osMessageQueueNew (32, 104, &LogQueue_attributes);

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* creation of SensorTask */
  SensorTaskHandle = osThreadNew(StartSensorTask, NULL, &SensorTask_attributes);

  /* creation of ControlTask */
  ControlTaskHandle = osThreadNew(StartControlTask, NULL, &ControlTask_attributes);

  /* creation of OutputTask */
  OutputTaskHandle = osThreadNew(StartOutputTask, NULL, &OutputTask_attributes);

  /* creation of DisplayTask */
  DisplayTaskHandle = osThreadNew(StartDisplayTask, NULL, &DisplayTask_attributes);

  /* creation of SELTask */
  SELTaskHandle = osThreadNew(StartSELTask, NULL, &SELTask_attributes);

  /* creation of LogTask */
  LogTaskHandle = osThreadNew(StartLogTask, NULL, &LogTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN StartDefaultTask */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END StartDefaultTask */
}

/* USER CODE BEGIN Header_StartSensorTask */
/**
* @brief Function implementing the SensorTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartSensorTask */
void StartSensorTask(void *argument)
{
  /* USER CODE BEGIN StartSensorTask */
  uint32_t adc_value = 0;

  /* Infinite loop */
  for(;;)
  {
	// Start single conversion
	HAL_ADC_Start(&hadc1);

	// Wait for conversion to complete
	if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK) {
		adc_value = (uint32_t)HAL_ADC_GetValue(&hadc1);
	}

	HAL_ADC_Stop(&hadc1);

	// Push raw ADC reading (0-4095) into the sensor queue
	osMessageQueuePut(SensorQueueHandle, &adc_value, 0, 0);

	// 100 Hz publish
    osDelay(10);
  }
  /* USER CODE END StartSensorTask */
}

/* USER CODE BEGIN Header_StartControlTask */
/**
* @brief Function implementing the ControlTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartControlTask */
void StartControlTask(void *argument)
{
  /* USER CODE BEGIN StartControlTask */
  static AppMode mode = MODE_POTENTIOMETER;
  static uint32_t SELSeqNum = 0;

  SELMsg SELm;
  uint32_t sampleADC = 0;
  uint32_t latestADCReading = 0;
  uint32_t tickCount = 0;


  // Create and initialize Potentiometer Context
  static PotContext pot;
  Pot_Init(&pot);


  /* Infinite loop */
  for(;;)
  {
	// Wait for TIM2 ISR tick or for EXTI interrupt to fire
	uint32_t flags = osThreadFlagsWait(CTRLFLAG_TICK | CTRLFLAG_MODE,
			                           osFlagsWaitAny, osWaitForever);

	// Handle mode flag
	if (flags & CTRLFLAG_MODE)
	{
	  mode = (AppMode)((mode + 1) % MODE_COUNT);
	  //log_printf("Mode -> %lu\r\n", (unsigned long)mode);


	  SELm.ts_ms     = HAL_GetTick();
	  SELm.seq       = SELSeqNum++;
	  SELm.raw       = (uint32_t)0;
	  SELm.source    = (uint8_t)SRC_MODE;
	  SELm.type      = (uint8_t)EVENT_MODE_CHANGE;
	  SELm.old_state = (uint8_t)STATE_NONE;
	  SELm.new_state = (uint8_t)STATE_NONE;
	  SELm.mode      = (uint32_t)mode;

	  osMessageQueuePut(SELQueueHandle, &SELm, 0, 0);
	}

	// Handle tick flag
	if (flags & CTRLFLAG_TICK)
	{
	  // Drain queue to get the most recent sensor value
	  while (osMessageQueueGet(SensorQueueHandle, &sampleADC, NULL, 0) == osOK)
	  {
	  	latestADCReading = sampleADC;
	  }
	  PotOutputs potOut = Pot_ProcessTick(&pot, latestADCReading, mode);

	  // Send LED command to OutputTask
	  osMessageQueuePut(OutputQueueHandle, &potOut.ledCmd, 0, 0);

	  // Send the display message to DisplayTask
	  osMessageQueuePut(DisplayQueueHandle, &potOut.display, 0, 0);

	  if (potOut.hasSEL) {
		// Build and enqueue the new
		SELm.ts_ms     = potOut.SEL.ts_ms;
		SELm.seq       = SELSeqNum++;
		SELm.raw       = potOut.SEL.raw;
		SELm.source    = potOut.SEL.source;
		SELm.type      = potOut.SEL.type;
		SELm.old_state = potOut.SEL.old_state;
		SELm.new_state = potOut.SEL.new_state;
		SELm.mode      = potOut.SEL.mode;

		osMessageQueuePut(SELQueueHandle, &SELm, 0, 0);
	  }

	  // UART Debug at 2 Hz
	  //tickDebug(tickCount, latestADCReading);

	  ++tickCount;
	}

  }
  /* USER CODE END StartControlTask */
}

/* USER CODE BEGIN Header_StartOutputTask */
/**
* @brief Function implementing the OutputTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartOutputTask */
void StartOutputTask(void *argument)
{
  /* USER CODE BEGIN StartOutputTask */
  uint32_t cmd = 0;

  /* Infinite loop */
  for(;;)
  {
    if (osMessageQueueGet(OutputQueueHandle, &cmd, NULL, osWaitForever) == osOK) {
    	{
    		if (cmd)
    			HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_SET);
    		else
    			HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_RESET);
    	}
    }
  }
  /* USER CODE END StartOutputTask */
}

/* USER CODE BEGIN Header_StartDisplayTask */
/**
* @brief Function implementing the DisplayTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartDisplayTask */
void StartDisplayTask(void *argument)
{
  /* USER CODE BEGIN StartDisplayTask */

  // Check I2C connection
  HAL_StatusTypeDef st3c, st3d;
  // Check the status of the I2C lines and initialize the I2C connection
  st3c = HAL_I2C_IsDeviceReady(&hi2c1, SSD_1306_I2C_ADDR_A, 2, 100);
  st3d = HAL_I2C_IsDeviceReady(&hi2c1, SSD_1306_I2C_ADDR_B, 2, 100);
  if (st3c && st3d) {
	  log_printf("I2C ERROR.\r\n");
	  log_printf("I2C probe: I2C_A=%d  I2C_B=%d\r\n", (int)st3c, (int)st3d);
  }

  // Initialize the I2C connection
  SSD1306_Init(&hi2c1);

  DisplayMsg m;
  /* Infinite loop */
  for(;;)
  {
	// Wait for at least one message
	if (osMessageQueueGet(DisplayQueueHandle, &m, NULL, osWaitForever) == osOK) {
	  // Drain any queued messages so we only keep the latest one
	  DisplayMsg tmp;
	  while (osMessageQueueGet(DisplayQueueHandle, &tmp, NULL, 0) == osOK) {
		  m = tmp;
	  }
	  // Render using the most recent m
	  SSD1306_Fill(0);
	  SSD1306_SetCursor(0, 0);
	  SSD1306_WriteString("Sensor Dashboard", &Font_5x7, 1);

	  // Print mode
	  SSD1306_SetCursor(0,16);
	  SSD1306_WriteString("MODE: ", &Font_5x7, 1);
	  SSD1306_SetCursor(36, 16);
	  const char *modeStr = "MODE?";
	  modeStr = MODE_STRING[m.mode];
	  SSD1306_WriteString(modeStr, &Font_5x7, 1);

	  // Print state
	  SSD1306_SetCursor(0, 32);
	  SSD1306_WriteString("STATE: ", &Font_5x7, 1);
	  SSD1306_SetCursor(42, 32);
	  const char *stateStr = "STATE?";
	  stateStr = STATE_STRING[m.state];
	  SSD1306_WriteString(stateStr, &Font_5x7, 1);


	  // Print latest and LED to UART
	  char line[32];
	  snprintf(line, sizeof(line), "latest=%lu", (unsigned long)m.latest);
	  SSD1306_SetCursor(0, 48);
	  SSD1306_WriteString(line, &Font_5x7, 1);


	  SSD1306_UpdateScreen();
	  osDelay(100);	// 100 ms
	}
    //osDelay(1000);
  }
  /* USER CODE END StartDisplayTask */
}

/* USER CODE BEGIN Header_StartSELTask */
/**
* @brief Function implementing the SELTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartSELTask */
void StartSELTask(void *argument)
{
  /* USER CODE BEGIN StartSELTask */
  SELMsg m;

  // Header row
  // Clear the display
  log_printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
  log_printf("SEQ#...MS.......RAW...SOURCE.........EVENT_FLAGS..OLD_STATE...NEW_STATE...DASHBOARD....\r\n");

  /* Infinite loop */
  for(;;)
  {
	// Wait for a  message
	if (osMessageQueueGet(SELQueueHandle, &m, NULL, osWaitForever) == osOK) {
		// Print SEL events to UART for now

		log_printf("%-5lu  %-7lu  %-5lu %-13s  0x%02X         %-10s  %-10s  %-10s\r\n",
		(unsigned long)m.seq,
		(unsigned long)m.ts_ms,
		(unsigned long)m.raw,
		SOURCE_STRING[(uint8_t)m.source],
		m.type,
		STATE_STRING[(uint8_t)m.old_state],
		STATE_STRING[(uint8_t)m.new_state],
		MODE_STRING[(uint8_t)m.mode]);
		// TODO: Add SEL event string to file.

	}
    //osDelay(1);
  }
  /* USER CODE END StartSELTask */
}

/* USER CODE BEGIN Header_StartLogTask */
/**
* @brief Function implementing the LogTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartLogTask */
void StartLogTask(void *argument)
{
  /* USER CODE BEGIN StartLogTask */
	LogMsg m;
  /* Infinite loop */
  for(;;)
  {
	if (osMessageQueueGet(LogQueueHandle, &m, NULL, osWaitForever) == osOK) {
		HAL_UART_Transmit(&huart2, (const uint8_t*)m.text, m.len, LOG_MSG_MAX);
	}
    //osDelay(1);
  }
  /* USER CODE END StartLogTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

