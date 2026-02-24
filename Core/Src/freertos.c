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
#include "sensor_aht2x.h"
#include "app_control.h"
#include "app_i2c.h"
#include "app_display.h"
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
osMutexId_t I2C1MutexHandle;

/* USER CODE END Variables */
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for PotentiometerTa */
osThreadId_t PotentiometerTaHandle;
const osThreadAttr_t PotentiometerTa_attributes = {
  .name = "PotentiometerTa",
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
/* Definitions for AHTTask */
osThreadId_t AHTTaskHandle;
const osThreadAttr_t AHTTask_attributes = {
  .name = "AHTTask",
  .stack_size = 256 * 4,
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
/* Definitions for AHTQueue */
osMessageQueueId_t AHTQueueHandle;
const osMessageQueueAttr_t AHTQueue_attributes = {
  .name = "AHTQueue"
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */
/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);
void StartPotentiometerTask(void *argument);
void StartControlTask(void *argument);
void StartOutputTask(void *argument);
void StartDisplayTask(void *argument);
void StartSELTask(void *argument);
void StartLogTask(void *argument);
void StartAHTTask(void *argument);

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

  // Initialize the i2c mutex.
  I2C1Mutex_Init();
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

  /* creation of AHTQueue */
  AHTQueueHandle = osMessageQueueNew (4, 12, &AHTQueue_attributes);

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* creation of PotentiometerTa */
  PotentiometerTaHandle = osThreadNew(StartPotentiometerTask, NULL, &PotentiometerTa_attributes);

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

  /* creation of AHTTask */
  AHTTaskHandle = osThreadNew(StartAHTTask, NULL, &AHTTask_attributes);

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

/* USER CODE BEGIN Header_StartPotentiometerTask */
/**
* @brief Function implementing the PotentiometerTa thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartPotentiometerTask */
void StartPotentiometerTask(void *argument)
{
  /* USER CODE BEGIN StartPotentiometerTask */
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
  /* USER CODE END StartPotentiometerTask */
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

  // Note: the scan acquires/releases the log mutex
  //i2c_scan(&hi2c1);

  // AHT items
  static Aht2xContext aht;
  Aht2x_Init(&aht);
  Aht2xReading latestAht = {0};


  /* Infinite loop */
  for(;;)
  {
	// Wait for TIM2 ISR tick or for EXTI interrupt to fire
	uint32_t flags = osThreadFlagsWait(CTRLFLAG_TICK | CTRLFLAG_MODE,
			                           osFlagsWaitAny, osWaitForever);

	// Drain AHT queue
	Aht2xReading msg;
	while (osMessageQueueGet(AHTQueueHandle, &msg, NULL, 0) == osOK) {
	        latestAht = msg;
	}


	// Debug output only for now
	//AppDebug_LogAht2xReading(&latestAht);

	// Handle mode flag
	if (flags & CTRLFLAG_MODE)
	{
		Control_HandleModeFlag(&SELSeqNum, &SELm, &mode);
	}

	// Handle tick flag
	if (flags & CTRLFLAG_TICK)
	{
	  // Drain queue to get the most recent sensor value
	  while (osMessageQueueGet(SensorQueueHandle, &sampleADC, NULL, 0) == osOK)
	  {
	  	latestADCReading = sampleADC;
	  }

      Control_HandleTickFlag(mode,
                             latestADCReading,
                             &pot,
							 &aht,
                             &latestAht,
                             &SELSeqNum,
                             &SELm);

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
  osMutexAcquire(I2C1MutexHandle, osWaitForever);
  st3c = HAL_I2C_IsDeviceReady(&hi2c1, SSD_1306_I2C_ADDR_A, 2, 100);
  st3d = HAL_I2C_IsDeviceReady(&hi2c1, SSD_1306_I2C_ADDR_B, 2, 100);
  osMutexRelease(I2C1MutexHandle);
  if (st3c && st3d) {
	  log_printf("I2C ERROR.\r\n");
	  log_printf("I2C probe: I2C_A=%d  I2C_B=%d\r\n", (int)st3c, (int)st3d);
  }

  // Initialize the SSD's I2C connection
  osMutexAcquire(I2C1MutexHandle, osWaitForever);
  SSD1306_Init(&hi2c1);
  osMutexRelease(I2C1MutexHandle);


  DisplayMsg m;
  /* Infinite loop */
  for(;;)
  {
	// Wait for at least one message
	if (osMessageQueueGet(DisplayQueueHandle, &m, NULL, osWaitForever) == osOK) {
	  DisplayMsg tmp;
	  // Drain any queued messages so we only keep the latest one
	  while (osMessageQueueGet(DisplayQueueHandle, &tmp, NULL, 0) == osOK) {
		  m = tmp;
	  }

	  // Render using the most recent display message
	  AppDisplay_RenderDashboard(&m);
	  osDelay(100);	// 100 ms
	}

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

  // Clear UART
  init_SEL_window();

  /* Infinite loop */
  for(;;)
  {
	// Wait for a  message
	if (osMessageQueueGet(SELQueueHandle, &m, NULL, osWaitForever) == osOK) {
		// Print SEL events to UART for now
		write_SEL_entry(&m);
	}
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

/* USER CODE BEGIN Header_StartAHTTask */
/**
* @brief Function implementing the AHTTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartAHTTask */
void StartAHTTask(void *argument)
{
  /* USER CODE BEGIN StartAHTTask */
	  log_printf("AhtTask starting...\r\n");

	  // One-time AHT init
	  if (AHT2x_Init_LowLevel() != HAL_OK) {
	      log_printf("AHT2x init failed (continuing anyway)...\r\n");
	  }

	  Aht2xReading reading;

	  for(;;)
	  {
	      HAL_StatusTypeDef st = AHT2x_ReadMeasurement(&reading);

	      if (st == HAL_OK && reading.valid) {
	          // Push to queue
	          osStatus_t qst = osMessageQueuePut(AHTQueueHandle,
	                                             &reading,
	                                             0,   // priority
	                                             0);  // no timeout

	          if (qst != osOK) {
	              log_printf("AHT2x: AhtQueue full, dropping reading\r\n");
	          }
	      } else {
	          log_printf("AHT2x: read failed\r\n");
	      }

	      osDelay(1000); // 1 Hz sampling
	  }
  /* USER CODE END StartAHTTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

