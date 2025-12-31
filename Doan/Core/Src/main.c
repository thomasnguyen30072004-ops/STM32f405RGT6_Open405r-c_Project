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
#include "cmsis_os.h"
#include "fatfs.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stm32f4xx_hal.h"
#include "stdio.h"
#include "LCD_Driver.h"
#include "stdbool.h"
#include "string.h"
#include "math.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */


/* THIS CODE MADE BY NTV, NTVT, NDT, LDT, THV
 *NGUYEN THE VY
 *DAY CREATE IS 15/5/2025
 *DAY END IS 1/6/2025
 *END PROJECT
 * */

#define TASK_COUNT 4
#define BUF_LEN 8192
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
ADC_HandleTypeDef hadc1;

CAN_HandleTypeDef hcan1;
CAN_HandleTypeDef hcan2;

DAC_HandleTypeDef hdac;

SD_HandleTypeDef hsd;
DMA_HandleTypeDef hdma_sdio;

SPI_HandleTypeDef hspi1;

TIM_HandleTypeDef htim6;

/* Definitions for T1 */
osThreadId_t T1Handle;
const osThreadAttr_t T1_attributes = {
  .name = "T1",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for T2 */
osThreadId_t T2Handle;
const osThreadAttr_t T2_attributes = {
  .name = "T2",
  .stack_size = 1024 * 4,
  .priority = (osPriority_t) osPriorityBelowNormal,
};
/* Definitions for T2_1 */
osThreadId_t T2_1Handle;
const osThreadAttr_t T2_1_attributes = {
  .name = "T2_1",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for T2_2 */
osThreadId_t T2_2Handle;
const osThreadAttr_t T2_2_attributes = {
  .name = "T2_2",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for T2_3 */
osThreadId_t T2_3Handle;
const osThreadAttr_t T2_3_attributes = {
  .name = "T2_3",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for T2_4 */
osThreadId_t T2_4Handle;
const osThreadAttr_t T2_4_attributes = {
  .name = "T2_4",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* USER CODE BEGIN PV */
void display(void);
void draw_task(uint8_t index, uint16_t fill_color, uint16_t text_color);
void highlight_task(uint8_t selected_index);
void reset_screen(void);
void handle_joystick_input(GPIO_PinState state, uint8_t task_index, GPIO_TypeDef* port, uint16_t pin);
void select_task(uint8_t new_index);
static void playAudio(char* name);
typedef struct {
    uint16_t x;
    uint16_t y;
    const char *label;
} TaskInfo;

TaskInfo tasks[TASK_COUNT] = {
    {30,  60,  "Task 02-1"},
    {130, 60,  "Task 02-2"},
    {30,  120, "Task 02-3"},
    {130, 120, "Task 02-4"}
};

int8_t current_selected_task = -1;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_SPI1_Init(void);
static void MX_ADC1_Init(void);
static void MX_CAN1_Init(void);
static void MX_CAN2_Init(void);
static void MX_SDIO_SD_Init(void);
static void MX_TIM6_Init(void);
static void MX_DAC_Init(void);
void ST1(void *argument);
void ST2(void *argument);
void ST2_1(void *argument);
void ST2_2(void *argument);
void ST2_3(void *argument);
void ST2_4(void *argument);

/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */


//==== TASK 1, TASK 2 -> display and control = joystick ======
void display(void)
{
    lcd_clear_screen(GBLUE);
    lcd_fill_rect(90, 20, 140, 30, WHITE);
    lcd_draw_rect(90, 20, 140, 30, BLACK);
    lcd_display_string(100, 28, (uint8_t*) "Nhom: [nhom 05]", FONT_1206, RED);

    lcd_fill_rect(30, 60, 80, 50, WHITE);
    lcd_draw_rect(30, 60, 80, 50, BLACK);
    lcd_display_string(40, 78, (uint8_t*) "Task 02-1", FONT_1206, BLACK);

    lcd_fill_rect(130, 60, 80, 50, WHITE);
    lcd_draw_rect(130, 60, 80, 50, BLACK);
    lcd_display_string(140, 78, (uint8_t*) "Task 02-2", FONT_1206, BLACK);

    lcd_fill_rect(30, 120, 80, 50, WHITE);
    lcd_draw_rect(30, 120, 80, 50, BLACK);
    lcd_display_string(40, 138, (uint8_t*) "Task 02-3", FONT_1206, BLACK);

    lcd_fill_rect(130, 120, 80, 50, WHITE);
    lcd_draw_rect(130, 120, 80, 50, BLACK);
    lcd_display_string(140, 138, (uint8_t*) "Task 02-4", FONT_1206, BLACK);

    lcd_display_string(140, 180, (uint8_t*) "<<Back", FONT_1608, BLACK);
}

void draw_task(uint8_t index, uint16_t fill_color, uint16_t text_color)
{
    lcd_fill_rect(tasks[index].x, tasks[index].y, 80, 50, fill_color);
    lcd_draw_rect(tasks[index].x, tasks[index].y, 80, 50, BLACK);
    lcd_display_string(tasks[index].x + 10, tasks[index].y + 18, (uint8_t*)tasks[index].label, FONT_1206, text_color);
}

void highlight_task(uint8_t selected_index)
{
    for (uint8_t i = 0; i < TASK_COUNT; i++) {
        if (i == selected_index) {
            draw_task(i, RED, BLACK);
        } else {
            draw_task(i, WHITE, BLACK);
        }
    }
}

void reset_screen(void)
{
    lcd_clear_screen(GBLUE);
    lcd_fill_rect(90, 20, 140, 30, WHITE);
    lcd_draw_rect(90, 20, 140, 30, BLACK);
    lcd_display_string(100, 28, (uint8_t*) "Nhom: [nhom 05]", FONT_1206, RED);

    for (uint8_t i = 0; i < TASK_COUNT; i++) {
        draw_task(i, WHITE, BLACK);
    }

    lcd_display_string(140, 180, (uint8_t*) "<<Back", FONT_1608, BLACK);
    current_selected_task = -1;
    HAL_Delay(200);
}

void handle_joystick_input(GPIO_PinState state, uint8_t task_index, GPIO_TypeDef* port, uint16_t pin)
{
    if (state == GPIO_PIN_RESET)
    {
        HAL_Delay(50);
        if (HAL_GPIO_ReadPin(port, pin) == GPIO_PIN_RESET)
        {
            while (HAL_GPIO_ReadPin(port, pin) == GPIO_PIN_RESET)
            {
                HAL_Delay(10);
            }
            select_task(task_index);
            HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_0);
        }
    }
}

void select_task(uint8_t new_index)
{
    if (new_index == current_selected_task) return;

    if (current_selected_task >= 0 && current_selected_task < TASK_COUNT)
    {
        draw_task(current_selected_task, WHITE, BLACK);
    }

    draw_task(new_index, RED, BLACK);
    current_selected_task = new_index;
    HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_0);
}




//====== TASK 2_2, 2_4 -> read temperature in chip by CAN1, CAN2 and display in lcd

uint8_t Read_Temperature(void)
{
  uint32_t raw_adc = 0;
  float temperature = 0;

  // Configure ADC channel
  ADC_ChannelConfTypeDef sConfig = {0};
  sConfig.Channel = ADC_CHANNEL_TEMPSENSOR;
  sConfig.Rank = 1;
  sConfig.SamplingTime = ADC_SAMPLETIME_480CYCLES;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_0); // Debug: ADC config error
    return 0;
  }

  // Enable temperature sensor
  if (!(ADC->CCR & ADC_CCR_TSVREFE))
  {
    ADC->CCR |= ADC_CCR_TSVREFE;
    HAL_Delay(10); // Stabilization delay
  }

  // Start ADC conversion
  if (HAL_ADC_Start(&hadc1) != HAL_OK)
  {
    HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_0); // Debug: ADC start error
    return 0;
  }

  // Poll for conversion
  if (HAL_ADC_PollForConversion(&hadc1, 100) != HAL_OK)
  {
    HAL_ADC_Stop(&hadc1);
    HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_0); // Debug: Timeout
    return 0;
  }

  raw_adc = HAL_ADC_GetValue(&hadc1);
  HAL_ADC_Stop(&hadc1);

  // Calibration values
  uint16_t TS_CAL1 = *((uint16_t *)0x1FFF7A2C); // 30°C
  uint16_t TS_CAL2 = *((uint16_t *)0x1FFF7A2E); // 110°C



  if (TS_CAL1 == TS_CAL2 || TS_CAL1 == 0 || TS_CAL2 == 0)
  {
    HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_0);
    return 0;
  }

  // Calculate temperature
  temperature = ((110.0f - 30.0f) * (raw_adc - TS_CAL1)) / (TS_CAL2 - TS_CAL1)-20.0f;
  if (temperature < 0.0f)
    temperature = 0.0f;
  else if (temperature > 100.0f)
     temperature = 100.0f;

  return (uint8_t)roundf(temperature);
}
/* USER CODE END Read_Temperature */

/* USER CODE BEGIN Can1WriteData */
/**
 * @brief Transmits data over CAN1.
 * @param ID: CAN message ID
 * @param TxData: Data to transmit (8 bytes)
 * @retval None
 */
HAL_StatusTypeDef Can1WriteData(uint32_t can_id)
{
    CAN_TxHeaderTypeDef txHeader;
    uint32_t txMailbox;
    uint8_t data[8] = {0};

    // Đọc nhiệt độ
    uint8_t temperature = Read_Temperature();
    if (temperature == 0)
        return HAL_ERROR;


    data[0] = 'N';
    data[1] = '5';
    data[2] = '+';
    data[3] = 'T';
    data[4] = (temperature / 10) + '0';  // Chữ số hàng chục
    data[5] = (temperature % 10) + '0';  // Chữ số hàng đơn vị
    data[6] = 'C';
    data[7] = '\0';

    txHeader.StdId = can_id;
    txHeader.RTR = CAN_RTR_DATA;
    txHeader.IDE = CAN_ID_STD;
    txHeader.DLC = 8;
    txHeader.TransmitGlobalTime = DISABLE;

    if (HAL_CAN_GetTxMailboxesFreeLevel(&hcan1) == 0)
        return HAL_BUSY;

    return HAL_CAN_AddTxMessage(&hcan1, &txHeader, data, &txMailbox);
}
int16_t CAN2_ReceivePolling(void)
{
    CAN_RxHeaderTypeDef rxHeader;
    uint8_t rxData[8];

    if (HAL_CAN_GetRxFifoFillLevel(&hcan2, CAN_RX_FIFO0) > 0)
    {
        if (HAL_CAN_GetRxMessage(&hcan2, CAN_RX_FIFO0, &rxHeader, rxData) == HAL_OK)
        {
            // Trích xuất nhiệt độ (giả định rxData là "N5+TxxC")
            if (rxData[0] == 'N' && rxData[1] == '5' && rxData[2] == '+' && rxData[3] == 'T' && rxData[6] == 'C')
            {
                int temperature = (rxData[4] - '0') * 10 + (rxData[5] - '0');
                return (int16_t)temperature;
            }
        }
    }
    return -1; // Không nhận được dữ liệu hoặc sai định dạng
}


//===============TASK 2_3: read file vaw from sd card and play ==============

static void playAudio(char* name)
{
	FATFS fatfs;
	FIL myFile;
	UINT br;
	uint16_t bufSize = 0; // kich thuoc du lieu doc ra
	uint32_t addStep = 0; // vi tri du lieu dang doc ra tren toan bo kich thuoc cua tep
	uint8_t buf[BUF_LEN] = {0};
	//mount the SD
	f_mount(&fatfs, SDPath, 0);
	//mở file
	if(f_open(&myFile, name, FA_READ) != FR_OK) HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_SET);
	else
	{
		//lấy kích thước của file
		uint32_t file_size = f_size(&myFile);
		memset(buf, 0, BUF_LEN);
		do
		{
			/* nếu tệp âm thanh của bạn nhỏ hơn kích thước bộ đệm thì cho bufSize = f_size ngược lại bằng BUF_LEN. Chú ý bufSize là số lượng byte mà bạn đọc ra */
			if(file_size < BUF_LEN) bufSize = file_size;
			else bufSize = BUF_LEN;
			// di chuyển vị trí con trỏ đọc đến đầu vị trí cần đọc dữ liệu
			f_lseek(&myFile, addStep);
			f_read(&myFile, buf, bufSize, (UINT *)&br);
			//bật timer và bắt đầu truyền dữ liệu qua DAC
			HAL_TIM_Base_Start(&htim6);
			HAL_DAC_Start_DMA(&hdac, DAC_CHANNEL_1, (uint32_t *) buf, bufSize, DAC_ALIGN_8B_R);
			while(HAL_DAC_GetState(&hdac) != HAL_DAC_STATE_READY);
			file_size -= bufSize;
			addStep += bufSize;
		}
		while(file_size > 0);
		addStep = 0; // reset vị trí con trỏ đọc
		f_lseek(&myFile, addStep); // đặt lại vị trí con trỏ đọc về 0
		//dừng timer và DAC
		HAL_TIM_Base_Stop(&htim6);
		HAL_DAC_Stop_DMA(&hdac, DAC_CHANNEL_1);
		//đóng file
		f_close(&myFile);
	}
	f_mount(&fatfs, "", 1);
	return;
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
  MX_SPI1_Init();
  MX_FATFS_Init();
  MX_ADC1_Init();
  MX_CAN1_Init();
  MX_CAN2_Init();
  MX_SDIO_SD_Init();
  MX_TIM6_Init();
  MX_DAC_Init();
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of T1 */
  T1Handle = osThreadNew(ST1, NULL, &T1_attributes);

  /* creation of T2 */
  T2Handle = osThreadNew(ST2, NULL, &T2_attributes);

  /* creation of T2_1 */
  T2_1Handle = osThreadNew(ST2_1, NULL, &T2_1_attributes);

  /* creation of T2_2 */
  T2_2Handle = osThreadNew(ST2_2, NULL, &T2_2_attributes);

  /* creation of T2_3 */
  T2_3Handle = osThreadNew(ST2_3, NULL, &T2_3_attributes);

  /* creation of T2_4 */
  T2_4Handle = osThreadNew(ST2_4, NULL, &T2_4_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

  /* Start scheduler */
  osKernelStart();

  /* We should never get here as control is now taken by the scheduler */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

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

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 72;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 3;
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

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief ADC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC1_Init(void)
{

  /* USER CODE BEGIN ADC1_Init 0 */

  /* USER CODE END ADC1_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC1_Init 1 */

  /* USER CODE END ADC1_Init 1 */

  /** Configure the global features of the ADC (Clock, Resolution, Data Alignment and number of conversion)
  */
  hadc1.Instance = ADC1;
  hadc1.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV2;
  hadc1.Init.Resolution = ADC_RESOLUTION_12B;
  hadc1.Init.ScanConvMode = DISABLE;
  hadc1.Init.ContinuousConvMode = DISABLE;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.NbrOfConversion = 1;
  hadc1.Init.DMAContinuousRequests = DISABLE;
  hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
  */
  sConfig.Channel = ADC_CHANNEL_TEMPSENSOR;
  sConfig.Rank = 1;
  sConfig.SamplingTime = ADC_SAMPLETIME_3CYCLES;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC1_Init 2 */

  /* USER CODE END ADC1_Init 2 */

}

/**
  * @brief CAN1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_CAN1_Init(void)
{

  /* USER CODE BEGIN CAN1_Init 0 */

  /* USER CODE END CAN1_Init 0 */

  /* USER CODE BEGIN CAN1_Init 1 */

  /* USER CODE END CAN1_Init 1 */
  hcan1.Instance = CAN1;
  hcan1.Init.Prescaler = 16;
  hcan1.Init.Mode = CAN_MODE_NORMAL;
  hcan1.Init.SyncJumpWidth = CAN_SJW_1TQ;
  hcan1.Init.TimeSeg1 = CAN_BS1_1TQ;
  hcan1.Init.TimeSeg2 = CAN_BS2_1TQ;
  hcan1.Init.TimeTriggeredMode = DISABLE;
  hcan1.Init.AutoBusOff = DISABLE;
  hcan1.Init.AutoWakeUp = DISABLE;
  hcan1.Init.AutoRetransmission = ENABLE;
  hcan1.Init.ReceiveFifoLocked = DISABLE;
  hcan1.Init.TransmitFifoPriority = DISABLE;
  if (HAL_CAN_Init(&hcan1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN CAN1_Init 2 */

  /* USER CODE END CAN1_Init 2 */

}

/**
  * @brief CAN2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_CAN2_Init(void)
{

  /* USER CODE BEGIN CAN2_Init 0 */

  /* USER CODE END CAN2_Init 0 */

  /* USER CODE BEGIN CAN2_Init 1 */

  /* USER CODE END CAN2_Init 1 */
  hcan2.Instance = CAN2;
  hcan2.Init.Prescaler = 16;
  hcan2.Init.Mode = CAN_MODE_NORMAL;
  hcan2.Init.SyncJumpWidth = CAN_SJW_1TQ;
  hcan2.Init.TimeSeg1 = CAN_BS1_1TQ;
  hcan2.Init.TimeSeg2 = CAN_BS2_1TQ;
  hcan2.Init.TimeTriggeredMode = ENABLE;
  hcan2.Init.AutoBusOff = ENABLE;
  hcan2.Init.AutoWakeUp = ENABLE;
  hcan2.Init.AutoRetransmission = ENABLE;
  hcan2.Init.ReceiveFifoLocked = ENABLE;
  hcan2.Init.TransmitFifoPriority = ENABLE;
  if (HAL_CAN_Init(&hcan2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN CAN2_Init 2 */

  /* USER CODE END CAN2_Init 2 */

}

/**
  * @brief DAC Initialization Function
  * @param None
  * @retval None
  */
static void MX_DAC_Init(void)
{

  /* USER CODE BEGIN DAC_Init 0 */

  /* USER CODE END DAC_Init 0 */

  DAC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN DAC_Init 1 */

  /* USER CODE END DAC_Init 1 */

  /** DAC Initialization
  */
  hdac.Instance = DAC;
  if (HAL_DAC_Init(&hdac) != HAL_OK)
  {
    Error_Handler();
  }

  /** DAC channel OUT1 config
  */
  sConfig.DAC_Trigger = DAC_TRIGGER_T6_TRGO;
  sConfig.DAC_OutputBuffer = DAC_OUTPUTBUFFER_ENABLE;
  if (HAL_DAC_ConfigChannel(&hdac, &sConfig, DAC_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN DAC_Init 2 */

  /* USER CODE END DAC_Init 2 */

}

/**
  * @brief SDIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_SDIO_SD_Init(void)
{

  /* USER CODE BEGIN SDIO_Init 0 */

  /* USER CODE END SDIO_Init 0 */

  /* USER CODE BEGIN SDIO_Init 1 */

  /* USER CODE END SDIO_Init 1 */
  hsd.Instance = SDIO;
  hsd.Init.ClockEdge = SDIO_CLOCK_EDGE_RISING;
  hsd.Init.ClockBypass = SDIO_CLOCK_BYPASS_DISABLE;
  hsd.Init.ClockPowerSave = SDIO_CLOCK_POWER_SAVE_DISABLE;
  hsd.Init.BusWide = SDIO_BUS_WIDE_1B;
  hsd.Init.HardwareFlowControl = SDIO_HARDWARE_FLOW_CONTROL_DISABLE;
  hsd.Init.ClockDiv = 0;
  /* USER CODE BEGIN SDIO_Init 2 */

  /* USER CODE END SDIO_Init 2 */

}

/**
  * @brief SPI1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI1_Init(void)
{

  /* USER CODE BEGIN SPI1_Init 0 */

  /* USER CODE END SPI1_Init 0 */

  /* USER CODE BEGIN SPI1_Init 1 */

  /* USER CODE END SPI1_Init 1 */
  /* SPI1 parameter configuration*/
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_16;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 10;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */

  /* USER CODE END SPI1_Init 2 */

}

/**
  * @brief TIM6 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM6_Init(void)
{

  /* USER CODE BEGIN TIM6_Init 0 */

  /* USER CODE END TIM6_Init 0 */

  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM6_Init 1 */

  /* USER CODE END TIM6_Init 1 */
  htim6.Instance = TIM6;
  htim6.Init.Prescaler = 36-1;
  htim6.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim6.Init.Period = 128-1;
  htim6.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim6) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_UPDATE;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim6, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM6_Init 2 */

  /* USER CODE END TIM6_Init 2 */

}

/**
  * Enable DMA controller clock
  */
static void MX_DMA_Init(void)
{

  /* DMA controller clock enable */
  __HAL_RCC_DMA2_CLK_ENABLE();

  /* DMA interrupt init */
  /* DMA2_Stream3_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA2_Stream3_IRQn, 5, 0);
  HAL_NVIC_EnableIRQ(DMA2_Stream3_IRQn);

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
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0|LCD_RST_Pin|LCD_CS_Pin|LCD_DC_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LCD_BL_GPIO_Port, LCD_BL_Pin, GPIO_PIN_SET);

  /*Configure GPIO pins : JOY_CTR_Pin JOY_A_Pin JOY_B_Pin JOY_C_Pin
                           JOY_D_Pin */
  GPIO_InitStruct.Pin = JOY_CTR_Pin|JOY_A_Pin|JOY_B_Pin|JOY_C_Pin
                          |JOY_D_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : PB0 LCD_RST_Pin LCD_BL_Pin LCD_CS_Pin
                           LCD_DC_Pin */
  GPIO_InitStruct.Pin = GPIO_PIN_0|LCD_RST_Pin|LCD_BL_Pin|LCD_CS_Pin
                          |LCD_DC_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/* USER CODE BEGIN Header_ST1 */
/**
  * @brief  Function implementing the T1 thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_ST1 */
void ST1(void *argument)
{
  /* USER CODE BEGIN 5 */
  /* Infinite loop */
	  lcd_init();
	  lcd_clear_screen(GBLUE);
	  HAL_Delay(200);
  for(;;)
  {
    osDelay(1000);
  }
  /* USER CODE END 5 */
}

/* USER CODE BEGIN Header_ST2 */
/**
* @brief Function implementing the T2 thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_ST2 */
void ST2(void *argument)
{
  /* USER CODE BEGIN ST2 */
  /* Infinite loop */
	 display();
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END ST2 */
}

/* USER CODE BEGIN Header_ST2_1 */
/**
* @brief Function implementing the T2_1 thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_ST2_1 */
void ST2_1(void *argument)
{
  /* USER CODE BEGIN ST2_1 */
	//blink led in 2s ==> task 2_1
  /* Infinite loop */
  for(;;)
  {
	  uint8_t state_A = HAL_GPIO_ReadPin(JOY_A_GPIO_Port, JOY_A_Pin);
	      uint8_t state_B = HAL_GPIO_ReadPin(JOY_B_GPIO_Port, JOY_B_Pin);

	      // Handle JOY_A
	      if (state_A == GPIO_PIN_RESET)
	      {
	        HAL_Delay(50); // Increased debounce
	        if (HAL_GPIO_ReadPin(JOY_A_GPIO_Port, JOY_A_Pin) == GPIO_PIN_RESET)
	        {
	          while (HAL_GPIO_ReadPin(JOY_A_GPIO_Port, JOY_A_Pin) == GPIO_PIN_RESET)
	          {
	            HAL_Delay(10); // Wait for release
	          }
	          select_task(0);
	          HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_0); // Debug: Confirm JOY_A
	        }
	      }

	      // Handle JOY_B
	      if (state_B == GPIO_PIN_RESET)
	      {
	        HAL_Delay(50); // Increased debounce
	        if (HAL_GPIO_ReadPin(JOY_B_GPIO_Port, JOY_B_Pin) == GPIO_PIN_RESET)
	        {
	          while (HAL_GPIO_ReadPin(JOY_B_GPIO_Port, JOY_B_Pin) == GPIO_PIN_RESET)
	          {
	            HAL_Delay(10); // Wait for release
	          }
	          select_task(1); // Select Task 02-2
	          HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_0); // Debug: Confirm JOY_B
	          // Debug_Print("JOY_B Pressed, Task 02-2 Selected");
	        }
	      }

	      // Task 02-1 LED blinking
	      if (current_selected_task == 0)
	      {
	        HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_0);
	        osDelay(2000);
	      }
	      else
	      {
	        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_RESET);
	        osDelay(100);
	      }

	      osDelay(10); // Reduce CPU load
  }
  /* USER CODE END ST2_1 */
}

/* USER CODE BEGIN Header_ST2_2 */
/**
* @brief Function implementing the T2_2 thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_ST2_2 */
void ST2_2(void *argument)
{
  /* USER CODE BEGIN ST2_2 */
	uint8_t last_temperature = 0xFF;
	  char last_temp_str[16] = {0};
	  bool screen_cleared = false;
  /* Infinite loop */
  for(;;)
  {
	  if (current_selected_task == 1)
	      {
	        if (!screen_cleared)
	        {
	          lcd_clear_screen(GBLUE);
	          screen_cleared = true;
	        }
	        char can_status_str[32];


	        uint8_t temperature = Read_Temperature();
	        char temp_str[16];

	        if (temperature == 0)
	        {
	          lcd_clear_screen(GBLUE);
	          lcd_display_string(80, 120, (uint8_t*)"Temp Error", FONT_1608, RED);
	      //    HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_0);
	        }
	        else
	        {
	        //  snprintf(lcd_str, sizeof(lcd_str), "Nhom: 5 + Temp: %d C", temperature);
	        //  lcd_display_string(10, 10, (uint8_t*)lcd_str, FONT_1608, RED);


	            // Gửi dữ liệu qua CAN1 bus
	          	HAL_StatusTypeDef can_status = Can1WriteData(0x123);
	          	if (can_status == HAL_OK)
	          	{
	          	    snprintf(can_status_str, sizeof(can_status_str), "CAN1 Sent: N5+T%dC", temperature);
	          	    osDelay(500);
	          	}
	          	else
	          	{
	          		 snprintf(can_status_str, sizeof(can_status_str), "CAN1 Sent: N5+T%dC", temperature);
	          		   osDelay(500);

	          	}

	            // Cập nhật màn hình LCD
	            lcd_clear_screen(GBLUE);

	            lcd_display_string(60, 100, (uint8_t*)can_status_str, FONT_1608, can_status == HAL_OK ? RED : RED);

	            last_temperature = temperature;
	            strncpy(last_temp_str, temp_str, sizeof(last_temp_str));

	          }

	        }
  }
  /* USER CODE END ST2_2 */
}

/* USER CODE BEGIN Header_ST2_3 */
/**
* @brief Function implementing the T2_3 thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_ST2_3 */
void ST2_3(void *argument)
{
  /* USER CODE BEGIN ST2_3 */
  /* Infinite loop */
  for(;;)
  {
	  uint8_t state_C = HAL_GPIO_ReadPin(JOY_C_GPIO_Port, JOY_C_Pin);
	     uint8_t state_CTR = HAL_GPIO_ReadPin(JOY_CTR_GPIO_Port, JOY_CTR_Pin);

	     // Handle JOY_C
	     if (state_C == GPIO_PIN_RESET)
	     {
	       HAL_Delay(50); // Increased debounce
	       if (HAL_GPIO_ReadPin(JOY_C_GPIO_Port, JOY_C_Pin) == GPIO_PIN_RESET)
	       {
	         while (HAL_GPIO_ReadPin(JOY_C_GPIO_Port, JOY_C_Pin) == GPIO_PIN_RESET)
	         {
	           HAL_Delay(10);
	         }
	         select_task(2);
	         HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_0); // Debug: Confirm JOY_C
	         // Debug_Print("JOY_C Pressed, Task 02-3 Selected");
	       }
	     }

	     // Handle JOY_CTR (Back button)
	     if (state_CTR == GPIO_PIN_RESET)
	     {
	       HAL_Delay(50); // Increased debounce
	       if (HAL_GPIO_ReadPin(JOY_CTR_GPIO_Port, JOY_CTR_Pin) == GPIO_PIN_RESET)
	       {
	         while (HAL_GPIO_ReadPin(JOY_CTR_GPIO_Port, JOY_CTR_Pin) == GPIO_PIN_RESET)
	         {
	           HAL_Delay(10);
	         }
	         reset_screen();

	         // Debug_Print("JOY_CTR Pressed, Screen Reset");
	       }
	     }


	     if(current_selected_task == 2)
	     {
	    	  playAudio("test.wav");
	    	  HAL_Delay(2000);
	     }
	     else
	     {
	    	 Error_Handler();
	     }
  }
  /* USER CODE END ST2_3 */
}

/* USER CODE BEGIN Header_ST2_4 */
/**
* @brief Function implementing the T2_4 thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_ST2_4 */
void ST2_4(void *argument)
{
  /* USER CODE BEGIN ST2_4 */
	bool screen_cleared = false;
	  uint32_t display_start_time = 0;
  /* Infinite loop */
  for(;;)
  {
	  // Kiểm tra nút JOY_D
	     uint8_t state_D = HAL_GPIO_ReadPin(JOY_D_GPIO_Port, JOY_D_Pin);
	     handle_joystick_input(state_D, 3, JOY_D_GPIO_Port, JOY_D_Pin);

	     if (current_selected_task == 3)
	     {
	       if (!screen_cleared)
	       {
	         lcd_clear_screen(GBLUE);
	         int16_t temperature = Read_Temperature();
	         char temp_str[32];
	         snprintf(temp_str, sizeof(temp_str), "Temp: %d C", temperature);
	         lcd_display_string(10, 30, (uint8_t*)temp_str, FONT_1608, RED);
	         screen_cleared = true;
	         display_start_time = osKernelGetTickCount();
	       }
	       else
	       {
	         // Reset sau 3 giây
	         if (osKernelGetTickCount() - display_start_time >= 3000)
	         {
	           display();
	           screen_cleared = false;
	           current_selected_task = -1;
	         }
	       }
	     }
	     else
	     {
	       if (screen_cleared)
	       {
	         display();
	         screen_cleared = false;
	       }
	     }

	     osDelay(5);
  }
  /* USER CODE END ST2_4 */
}

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM7 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM7)
  {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
}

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
