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
#include <stdio.h>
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
TIM_HandleTypeDef htim21;
TIM_HandleTypeDef htim22;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM21_Init(void);
static void MX_TIM22_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
volatile uint8_t mflag,mflag1,dip,bit,bit1,bit2,tim22,opt,mode,stop;
//opt=0 buf2;=1 buf3
//bit in detect;bit1 in code buf2;bit2 in code buf3
//mode=0 detect val;=1detect opt;
volatile uint8_t dp,lock,lv,lock0;
volatile uint16_t sw5,sw5t;
volatile uint16_t mcnt,mcnt1,stopt;
volatile int32_t rst,rst1;
//mcnt,flag=low time;mcnt1,flag1=all time
char buf[10]={0};
uint8_t com[]={0xdf,0xef,0xf7,0xfb,0xfd,0xfe};
uint8_t font[]={0xfc,0x60,0xda,0xf2,0x66,0xb6,0xbe,0xe0,0xfe,0xf6,0xfa,0x3e,0x9c,0x7a,0x9e,0x8e,0x02,0x00};
uint8_t val[]={0,0,0,0,0,0};
volatile uint8_t buf0[5]={};
volatile uint8_t buf1[5]={};
volatile uint8_t buf2[6]={};
volatile uint8_t buf3[3]={};
volatile uint8_t data[6]={0};
//buf1=valbit 5 bit;2=val 3bit;3=opt 3bit;


void seg_disp(int32_t num){
	sprintf(buf,"%06d",num);
	for(uint8_t i=0;i<6;i++){
		if(buf[i]=='-')
			data[i]=~font[16];
		else 
			data[i]=~font[buf[i]&0xf];
	}
}

void decode(void){
	if(opt<1){
		if(buf1[0]=='S'&&buf1[1]=='L'&&buf1[2]=='L'&&buf1[3]=='L'&&buf1[4]=='L')buf2[bit1]=1;
		if(buf1[0]=='S'&&buf1[1]=='S'&&buf1[2]=='L'&&buf1[3]=='L'&&buf1[4]=='L')buf2[bit1]=2;
		if(buf1[0]=='S'&&buf1[1]=='S'&&buf1[2]=='S'&&buf1[3]=='L'&&buf1[4]=='L')buf2[bit1]=3;
		if(buf1[0]=='S'&&buf1[1]=='S'&&buf1[2]=='S'&&buf1[3]=='S'&&buf1[4]=='L')buf2[bit1]=4;
		if(buf1[0]=='S'&&buf1[1]=='S'&&buf1[2]=='S'&&buf1[3]=='S'&&buf1[4]=='S')buf2[bit1]=5;
		if(buf1[0]=='L'&&buf1[1]=='S'&&buf1[2]=='S'&&buf1[3]=='S'&&buf1[4]=='S')buf2[bit1]=6;
		if(buf1[0]=='L'&&buf1[1]=='L'&&buf1[2]=='S'&&buf1[3]=='S'&&buf1[4]=='S')buf2[bit1]=7;
		if(buf1[0]=='L'&&buf1[1]=='L'&&buf1[2]=='L'&&buf1[3]=='S'&&buf1[4]=='S')buf2[bit1]=8;
		if(buf1[0]=='L'&&buf1[1]=='L'&&buf1[2]=='L'&&buf1[3]=='L'&&buf1[4]=='S')buf2[bit1]=9;
		if(buf1[0]=='L'&&buf1[1]=='L'&&buf1[2]=='L'&&buf1[3]=='L'&&buf1[4]=='L')buf2[bit1]=0;
	}
		
	if(opt>0){
		if(bit1%2==1){
			buf0[bit1-1]=0; buf0[bit1]=buf2[bit1-1];
			buf2[bit1-1]=buf0[bit1-1]; 
			buf2[bit1]=buf0[bit1];
			bit1++;
		}
		
		if(buf1[0]=='S'&&buf1[1]=='S'&&buf1[2]=='S')buf3[bit2]=5;// =
		if(buf1[0]=='L'&&buf1[1]=='L'&&buf1[2]=='S')buf3[bit2]=1;// /
		if(buf1[0]=='L'&&buf1[1]=='S'&&buf1[2]=='S')buf3[bit2]=2;// X
		if(buf1[0]=='S'&&buf1[1]=='S'&&buf1[2]=='L')buf3[bit2]=3;// -
		if(buf1[0]=='S'&&buf1[1]=='L'&&buf1[2]=='L')buf3[bit2]=4;// +
		if(bit2<2)bit2++;else bit2=0;
	}
	
	buf1[0]=0;
	buf1[1]=0;
	buf1[2]=0;
	buf1[3]=0;
	buf1[4]=0;
		
	if(opt<1){if(bit1<6)bit1++;else bit1=0;}
	
	if(opt>0){opt=0;bit=0;}
}

void detect(void){
	if(mcnt1<150)buf1[bit]='S';else buf1[bit]='L';
	bit++;
	if(opt<1&&bit>4){decode();bit=0;}
	if(opt>0&&bit>2){decode();bit=0;}
}

void ans(void){
	lock=1;
	switch(lv){
		case 1:
			if(buf3[0]==5){
				rst=(buf2[0]*10)+buf2[1];
				mode=6;
			}
		break;
		case 2:
			if(buf3[1]==5){
				if(buf3[0]==4)
					rst=((buf2[0]*10)+buf2[1])+((buf2[2]*10)+buf2[3]);
				if(buf3[0]==3)
					rst=((buf2[0]*10)+buf2[1])-((buf2[2]*10)+buf2[3]);
				if(buf3[0]==2)
					rst=((buf2[0]*10)+buf2[1])*((buf2[2]*10)+buf2[3]);
				if(buf3[0]==1)
					rst=((buf2[0]*10)+buf2[1])/((buf2[2]*10)+buf2[3]);
				mode=6;
			}
		break;
		case 3:
			if(buf3[2]==5){
				if(buf3[0]==4)
					rst1=((buf2[0]*10)+buf2[1])+((buf2[2]*10)+buf2[3]);
				if(buf3[0]==3)
					rst1=((buf2[0]*10)+buf2[1])-((buf2[2]*10)+buf2[3]);
				if(buf3[0]==2)
					rst1=((buf2[0]*10)+buf2[1])*((buf2[2]*10)+buf2[3]);
				if(buf3[0]==1)
					rst1=((buf2[0]*10)+buf2[1])/((buf2[2]*10)+buf2[3]);
				
				if(buf3[1]==4)
					rst=rst1+((buf2[4]*10)+buf2[5]);
				if(buf3[1]==3)
					rst=rst1-((buf2[4]*10)-buf2[5]);
				mode=6;
			}
		break;
		case 4:
			if(buf3[2]==5){
				if(buf3[1]<=2){
					if(buf3[1]==2)
						rst1=((buf2[2]*10)+buf2[3])*((buf2[4]*10)+buf2[5]);
					if(buf3[1]==1)
						rst1=((buf2[2]*10)+buf2[3])/((buf2[4]*10)+buf2[5]);
					
					if(buf3[0]==4)
						rst=((buf2[0]*10)+buf2[1])+rst1;
					if(buf3[0]==3)
						rst=((buf2[0]*10)+buf2[1])-rst1;
					if(buf3[0]==2)
						rst=((buf2[0]*10)+buf2[1])*rst1;
					if(buf3[0]==1)
						rst=((buf2[0]*10)+buf2[1])/rst1;
				}
				else{
					if(buf3[0]==4)
						rst1=((buf2[0]*10)+buf2[1])+((buf2[2]*10)+buf2[3]);
					if(buf3[0]==3)
						rst1=((buf2[0]*10)+buf2[1])-((buf2[2]*10)+buf2[3]);
					if(buf3[0]==2)
						rst1=((buf2[0]*10)+buf2[1])*((buf2[2]*10)+buf2[3]);
					if(buf3[0]==1)
						rst1=((buf2[0]*10)+buf2[1])/((buf2[2]*10)+buf2[3]);
					
					if(buf3[1]==4)
						rst=rst1+((buf2[4]*10)+buf2[5]);
					if(buf3[1]==3)
						rst=rst1-((buf2[4]*10)+buf2[5]);
					if(buf3[1]==2)
						rst=rst1*((buf2[4]*10)+buf2[5]);
					if(buf3[1]==1)
						rst=rst1/((buf2[4]*10)+buf2[5]);
				}
				mode=6;
			}
		break;
	}
}

void key_scan(void){
	if(HAL_GPIO_ReadPin(sw5_GPIO_Port,sw5_Pin)==0&&lock0==0)sw5t++;
	else{
		if(sw5t>50&&sw5t<1000)
			sw5=1;
		else
			sw5=0;
		sw5t=0;
	}
}
	
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim){
	if(htim->Instance == TIM21){
		key_scan();
		if(stop==1)stopt++;else stopt=0;
		if(stopt>=150&&buf1[2]!=0&&buf1[3]==0&&buf1[4]==0)opt=1;
		if(stopt>=200){stop=0;stopt=0;}
		
		if(mflag1==1)mcnt1++;
		
		if(opt>0)decode();
		
		if(dip<5)dip++;else dip=0;
		GPIOB->BSRR=0xffff0000|com[dip];
		if(dp<1)
			GPIOC->BSRR=0xffff0000|data[dip];
		else
			GPIOC->BSRR=0xffff0000|~font[val[dip]];
	}
	
	if(htim->Instance == TIM22){
		if(mflag==0&&mcnt<3)mcnt++;
		if(mflag==1&&mcnt<3)mcnt=0;
		if(mcnt>=3){
			mcnt=0;
			mflag1=0;
			stop=1;
			detect();
			mcnt1=0;
			tim22=0;
		}
	}
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
	if(GPIO_Pin==GPIO_PIN_6){
		if(mflag<1)mflag++;else mflag=0;
		stop=0;
		mflag1=1;
		tim22=1;
		__HAL_GPIO_EXTI_CLEAR_IT(GPIO_Pin);
		HAL_NVIC_ClearPendingIRQ(EXTI4_15_IRQn);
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
  MX_TIM21_Init();
  MX_TIM22_Init();
  /* USER CODE BEGIN 2 */
	HAL_TIM_Base_Start_IT(&htim21);
	mode=5;
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
//buf3 [1 2 3 4] = / * - +		
		if(stop==0)stopt=0;

		if(tim22==1)HAL_TIM_Base_Start_IT(&htim22);
		else HAL_TIM_Base_Stop_IT(&htim22);
		
		if(HAL_GPIO_ReadPin(sw5_GPIO_Port,sw5_Pin)==1)lock0=0;
		
		if(lock<1){
			if(HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_11)==0)mode=4;
			else if(HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_10)==0)mode=3;
			else if(HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_9)==0)mode=2;
			else if(HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_8)==0)mode=1;
		}
		
		if(sw5==1)mode=0;
		
//		val[0]=buf2[0];
//		val[1]=buf2[1];
//		val[2]=buf2[2];
//		val[3]=buf2[3];
//		val[4]=buf2[4];
//		val[5]=buf2[5];

		switch(mode){
			case 1 ... 4:
				mflag=0;mflag1=0;bit=0;bit1=0;bit2=0;opt=0;stop=0;rst=0;rst1=0;
				for(uint8_t a=0;a<5;a++){
					buf0[a]=0;
					buf1[a]=0;
					buf2[a]=0;
				}
				for(uint8_t a=0;a<3;a++){
					buf3[a]=0;
				}
				dp=1;
				val[5]=17;
				val[4]=17;
				val[3]=17;
				val[2]=17;
				val[1]=16;
				val[0]=mode;
				lv=mode;
			break;
			case 0:
				dp=1;
				for(uint8_t a=0;a<6;a++){
					val[a]=17;
				}
				ans();
			break;
			case 5:
				dp=1;
					for(uint8_t a=0;a<6;a++){
						val[a]=17;
					}
			break;
			case 6:
				lock=0;
				dp=0;
				seg_disp(rst);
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
  * @brief TIM21 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM21_Init(void)
{

  /* USER CODE BEGIN TIM21_Init 0 */

  /* USER CODE END TIM21_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM21_Init 1 */

  /* USER CODE END TIM21_Init 1 */
  htim21.Instance = TIM21;
  htim21.Init.Prescaler = 32-1;
  htim21.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim21.Init.Period = 1000-1;
  htim21.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim21.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim21) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim21, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim21, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM21_Init 2 */

  /* USER CODE END TIM21_Init 2 */

}

/**
  * @brief TIM22 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM22_Init(void)
{

  /* USER CODE BEGIN TIM22_Init 0 */

  /* USER CODE END TIM22_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM22_Init 1 */

  /* USER CODE END TIM22_Init 1 */
  htim22.Instance = TIM22;
  htim22.Init.Prescaler = 32-1;
  htim22.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim22.Init.Period = 1000-1;
  htim22.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim22.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim22) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim22, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim22, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM22_Init 2 */

  /* USER CODE END TIM22_Init 2 */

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
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_3
                          |GPIO_PIN_4|GPIO_PIN_5|GPIO_PIN_6|GPIO_PIN_7, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_3
                          |GPIO_PIN_4|GPIO_PIN_5, GPIO_PIN_RESET);

  /*Configure GPIO pins : PC0 PC1 PC2 PC3
                           PC4 PC5 PC6 PC7 */
  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_3
                          |GPIO_PIN_4|GPIO_PIN_5|GPIO_PIN_6|GPIO_PIN_7;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : PB0 PB1 PB2 PB3
                           PB4 PB5 */
  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_3
                          |GPIO_PIN_4|GPIO_PIN_5;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : PC8 PC9 PC10 PC11
                           sw5_Pin */
  GPIO_InitStruct.Pin = GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10|GPIO_PIN_11
                          |sw5_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pin : PB6 */
  GPIO_InitStruct.Pin = GPIO_PIN_6;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* EXTI interrupt init*/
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
