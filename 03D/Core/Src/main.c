/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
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

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
volatile uint8_t cw,exti_c,exti_f,val,val_temp,val_temp1,led,mode,dot_mode,lock;

//cw=0=X                 cw=1=clockwise          cw=2=counterclockwise
//mode=0=display         mode=1=track1           mode=2=track2
//dot_mode=0=no display  dot_mode=1=display dot
//count(0)=up            count(1)=down

volatile uint32_t dot;
uint8_t font[11]={0xC0,0xF9,0XA4,0xB0,0x99,0x92,0x82,0xF8,0x80,0x98,0x7F};

void Delay_us(uint32_t d_us) {
	uint32_t tload=SysTick->LOAD;
	uint32_t tctrl=SysTick->CTRL;
	SysTick->LOAD = (HAL_RCC_GetHCLKFreq()/8000000)*d_us;
	SysTick->VAL = 0x00;
	SysTick->CTRL = 0x01;
	while(!(SysTick->CTRL&(1<<16)));
	SysTick->LOAD = tload;
	SysTick->CTRL = tctrl;
}

void Delay_ms(uint16_t d_ms){
	Delay_us((d_ms)*1000);
}

void count(uint8_t cval){
	if(cval<1){
		if(val_temp<9)val_temp++;else val_temp=0;
		Delay_ms(500);
		lock=1;
		dot_mode=0;
	}
	else{
		if(val_temp>0)val_temp--;else val_temp=9;
		Delay_ms(500);
		lock=1;
		dot_mode=0;
	}
	if(mode==2&&val==val_temp)val_temp1=val_temp;
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
	if(GPIO_Pin==A_Pin){
		HAL_NVIC_DisableIRQ(EXTI4_15_IRQn);
		
		if(lock==0){
			if(exti_c==0&&!(HAL_GPIO_ReadPin(GPIOC,A_Pin))){
				if(HAL_GPIO_ReadPin(GPIOC,B_Pin))exti_f=1;else exti_f=0;
				exti_c=1;
			}
			if(exti_c==1&&(HAL_GPIO_ReadPin(GPIOC,A_Pin))){
				if(exti_f==1&&!(HAL_GPIO_ReadPin(GPIOC,B_Pin)))cw=2;
				if(exti_f==0&&(HAL_GPIO_ReadPin(GPIOC,B_Pin))) cw=1;
				exti_c=0;
			}
	  }
		
		__HAL_GPIO_EXTI_CLEAR_IT(GPIO_Pin);
		HAL_NVIC_ClearPendingIRQ(EXTI4_15_IRQn);
		HAL_NVIC_EnableIRQ(EXTI4_15_IRQn);
	}
	
	if(GPIO_Pin==sw1_Pin){
		HAL_NVIC_DisableIRQ(EXTI0_1_IRQn);
		
		if(lock==0)mode=1;
		
		__HAL_GPIO_EXTI_CLEAR_IT(GPIO_Pin);
		HAL_NVIC_ClearPendingIRQ(EXTI0_1_IRQn);
		HAL_NVIC_EnableIRQ(EXTI0_1_IRQn);
	}
	if(GPIO_Pin==sw2_Pin){
		HAL_NVIC_DisableIRQ(EXTI0_1_IRQn);
		
		if(lock==0){mode=2;val_temp1=val_temp;}
		
		__HAL_GPIO_EXTI_CLEAR_IT(GPIO_Pin);
		HAL_NVIC_ClearPendingIRQ(EXTI0_1_IRQn);
		HAL_NVIC_EnableIRQ(EXTI0_1_IRQn);
	}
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
  /* USER CODE BEGIN 2 */
	GPIOB->BSRR=0xffff;
	val=5;
	val_temp=5;
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
//    3D-1/-2
//		if(cw==2){if(i<3)i++;else i=0;cw=0;}
//		if(cw==1){if(i>0)i--;else i=3;cw=0;}
//		GPIOB->BSRR=0xf;
//		GPIOB->BSRR=0x10000<<i;
		
		
//cw=0=X                 cw=1=clockwise          cw=2=counterclockwise
//mode=0=display         mode=1=track1           mode=2=track2
//dot_mode=0=no display  dot_mode=1=display dot
//count(0)=up            count(1)=down
			
		
			if(cw==2){if(val<9)val++;else val=0;cw=0;dot_mode=0;}
			if(cw==1){if(val>0)val--;else val=9;cw=0;dot_mode=0;}
			
			if(dot_mode==0)dot=0xffffffff;else dot=0xffff07ff;
			
			led=(~val_temp)&0x000F;
			
			switch(mode){
				case 0:
					GPIOB->BSRR=dot&(led|font[val]<<4)|0xffff0000;
				break;
				case 1:
					GPIOB->BSRR=dot&(led|font[val]<<4)|0xffff0000;
					if(val>val_temp){
						count(0);
					}
					else if(val<val_temp){
						count(1);
					}
					else{
						lock=0;
						dot_mode=1;
						mode=0;
					}
				break;
				case 2:
					GPIOB->BSRR=dot&(led|font[val]<<4)|0xffff0000;
					if(val_temp1>val){
						if((val_temp1-val)<=5)count(1);
						else count(0);
					}
					else if(val_temp1<val){
						if((val-val_temp1)<=5)count(0);
						else count(1);
					}
					else{
						lock=0;
						dot_mode=1;
						mode=0;
					}
				break;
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

  /** Configure the main internal regulator output voltage
  */
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLLMUL_8;
  RCC_OscInitStruct.PLL.PLLDIV = RCC_PLLDIV_2;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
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
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_10
                          |GPIO_PIN_11|GPIO_PIN_3|GPIO_PIN_4|GPIO_PIN_5
                          |GPIO_PIN_6|GPIO_PIN_7|GPIO_PIN_8|GPIO_PIN_9, GPIO_PIN_RESET);

  /*Configure GPIO pins : sw1_Pin sw2_Pin */
  GPIO_InitStruct.Pin = sw1_Pin|sw2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : PC2 PC3 B_Pin */
  GPIO_InitStruct.Pin = GPIO_PIN_2|GPIO_PIN_3|B_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : PB0 PB1 PB2 PB10
                           PB11 PB3 PB4 PB5
                           PB6 PB7 PB8 PB9 */
  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_10
                          |GPIO_PIN_11|GPIO_PIN_3|GPIO_PIN_4|GPIO_PIN_5
                          |GPIO_PIN_6|GPIO_PIN_7|GPIO_PIN_8|GPIO_PIN_9;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : A_Pin */
  GPIO_InitStruct.Pin = A_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(A_GPIO_Port, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI0_1_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI0_1_IRQn);

  HAL_NVIC_SetPriority(EXTI4_15_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI4_15_IRQn);

/* USER CODE BEGIN MX_GPIO_Init_2 */
/* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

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
