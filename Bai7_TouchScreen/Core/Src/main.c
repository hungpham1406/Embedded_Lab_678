/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2023 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "adc.h"
#include "dma.h"
#include "i2c.h"
#include "spi.h"
#include "tim.h"
#include "gpio.h"
#include "fsmc.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "software_timer.h"
#include "led_7seg.h"
#include "button.h"
#include "lcd.h"
#include "picture.h"
#include "ds3231.h"
#include "sensor.h"
#include "buzzer.h"
#include "touch.h"
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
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
#define INIT 0
#define DRAW 1
#define CLEAR 2
#define START 3
#define FOOD_BONUS 4

#define UP		10
#define DOWN	11
#define RIGHT	12
#define LEFT	13

#define HEGHT 160
#define WIDTH 240

int draw_Status = INIT;
int dir = 0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
void system_init();
void test_LedDebug();
void touchProcess();
uint8_t isButtonClear();
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
uint8_t snake_length = 0;
uint8_t snake_head_x[100] = {0};
uint8_t snake_head_y[100] = {0};
uint8_t x_cord = 0;
uint8_t y_cord = 0;
uint8_t snake[HEGHT][WIDTH];
uint8_t food_x1 = 0;
uint8_t food_y1 = 0;
uint8_t food_status = 1;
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
  MX_TIM2_Init();
  MX_SPI1_Init();
  MX_FSMC_Init();
  MX_I2C1_Init();
  MX_TIM13_Init();
  MX_DMA_Init();
  MX_ADC1_Init();
  MX_TIM1_Init();
  /* USER CODE BEGIN 2 */
  system_init();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
 touch_Adjust();
 lcd_Clear(BLACK);
// srand(time(1));
 while (1)
  {
	  //scan touch screen
	  touch_Scan();
	  //check if touch screen is touched
	  if(touch_IsTouched() && draw_Status == DRAW){
            //draw a point at the touch position
		  lcd_DrawPoint(touch_GetX(), touch_GetY(), RED);
	  }
	  // 50ms task
	  if(flag_timer2 == 1){
		  flag_timer2 = 0;
		  touchProcess();
		  test_LedDebug();
	  }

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
  RCC_OscInitStruct.PLL.PLLN = 168;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV4;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void system_init(){
	  timer_init();
	  button_init();
	  lcd_init();
	  touch_init();
	  setTimer2(50);
}

uint8_t count_led_debug = 0;

void test_LedDebug(){
	count_led_debug = (count_led_debug + 1)%20;
	if(count_led_debug == 0){
		HAL_GPIO_TogglePin(DEBUG_LED_GPIO_Port, DEBUG_LED_Pin);
	}
}

uint8_t isButtonClear(){
	if(!touch_IsTouched()) return 0;
	return touch_GetX() > 60 && touch_GetX() < 180 && touch_GetY() > 10 && touch_GetY() < 60;
}

uint8_t isButtonStart(){
	if(!touch_IsTouched()) return 0;
	return touch_GetX() > 60 && touch_GetX() < 180 && touch_GetY() > 10 && touch_GetY() < 60;
}

uint8_t isButtonUp(){
	if(!touch_IsTouched()) return 0;
	return touch_GetX() > 100 && touch_GetX() < 140 && touch_GetY() > 190 && touch_GetY() < 230;
}

uint8_t isButtonDown(){
	if(!touch_IsTouched()) return 0;
	return touch_GetX() > 100 && touch_GetX() < 140 && touch_GetY() > 270 && touch_GetY() < 310;
}

uint8_t isButtonLeft(){
	if(!touch_IsTouched()) return 0;
	return touch_GetX() > 60 && touch_GetX() < 100 && touch_GetY() > 230 && touch_GetY() < 270;
}

uint8_t isButtonRight(){
	if(!touch_IsTouched()) return 0;
	return touch_GetX() > 140 && touch_GetX() < 180 && touch_GetY() > 230 && touch_GetY() < 270;
}

void generate_random() {
	food_x1 = rand() % 230 + 2;
	food_y1 = rand() % 150 - 2;
}

void touchProcess(){
	switch (draw_Status) {
		case INIT:
                // display blue button
//			lcd_Fill(60, 10, 180, 60, GBLUE);
//			lcd_ShowStr(90, 20, "CLEAR", RED, BLACK, 24, 1);
//			draw_Status = DRAW;
			lcd_Fill(40, 10, 200, 60, GBLUE);
			lcd_ShowStr(90, 20, "START", RED, BLACK, 24, 1);
			if(isButtonStart()) {
				draw_Status = START;
				lcd_Clear(BLACK);
				lcd_DrawLine(1, 1, 239, 1, BLUE);
				lcd_DrawLine(1, 1, 1, 160, BLUE);
				lcd_DrawLine(239, 1, 239, 160, BLUE);
				lcd_DrawLine(1, 160, 239, 160, BLUE);
//				lcd_DrawRectangle(110, 230, 130, 250, GREEN);
				lcd_Fill(100, 190, 140, 230, GREEN);  // UP button
				lcd_Fill(60, 230, 100, 270, GREEN);   // RIGHT button
				lcd_Fill(100, 270, 140, 310, GREEN);  // DOWN button
				lcd_Fill(140, 230, 180, 270, GREEN);  // LEFT button
				x_cord = 120;
				y_cord = 80;
				snake_length = 10;
				for(int i = 0; i < snake_length; i++) {
					snake_head_x[i] = ++x_cord;
					snake_head_y[i] = y_cord;
					lcd_DrawPoint(snake_head_x[i], snake_head_y[i], RED);
				}
				dir = RIGHT;
			}
			break;
		case DRAW:
			if(isButtonClear()){
				draw_Status = CLEAR;
                    // clear board
				lcd_Fill(0, 60, 240, 320, BLACK);
                    // display green button
				lcd_Fill(60, 10, 180, 60, GREEN);
				lcd_ShowStr(90, 20, "CLEAR", RED, BLACK, 24, 1);
			}
			break;
		case CLEAR:
			if(!touch_IsTouched()) draw_Status = INIT;
			break;

		case START:
//			// Draw 4 button U, D, L, R
			lcd_Fill(2, 2, 238, 159, BLACK);
			if(food_status) {
				generate_random();
				food_status = 0;
			}
			if(!food_status) {
				lcd_Fill(food_x1, food_y1, food_x1+2, food_y1+2, RED);
			}
			if(isButtonRight()) {
				if(dir == LEFT) break;
				dir = RIGHT;
			}
			if(isButtonLeft()) {
				if(dir == RIGHT) break;
				dir = LEFT;
			}
			if(isButtonUp()) {
				if(dir == DOWN) break;
				dir = UP;
			}
			if(isButtonDown()) {
				if(dir == UP) break;
				dir = DOWN;
			}
			if(dir == RIGHT) {
				x_cord += 1;
				for(int i = 0; i < snake_length - 1; i++) {
					snake_head_x[i] = snake_head_x[i+1];
					snake_head_y[i] = snake_head_y[i+1];
					lcd_DrawPoint(snake_head_x[i], snake_head_y[i], RED);
				}
				snake_head_x[snake_length-1] = x_cord;
				lcd_DrawPoint(snake_head_x[snake_length-1], snake_head_y[snake_length-1], RED);
			}
			if(dir == LEFT) {
				x_cord -= 1;
				for(int i = 0; i < snake_length - 1; i++) {
					snake_head_x[i] = snake_head_x[i+1];
					snake_head_y[i] = snake_head_y[i+1];
					lcd_DrawPoint(snake_head_x[i], snake_head_y[i], RED);
				}
				snake_head_x[snake_length-1] = x_cord;
				lcd_DrawPoint(snake_head_x[snake_length-1], snake_head_y[snake_length-1], RED);
			}
			if(dir == UP) {
				y_cord -= 1;
				for(int i = 0; i < snake_length - 1; i++) {
					snake_head_x[i] = snake_head_x[i+1];
					snake_head_y[i] = snake_head_y[i+1];
					lcd_DrawPoint(snake_head_x[i], snake_head_y[i], RED);
				}
				snake_head_y[snake_length-1] = y_cord;
				lcd_DrawPoint(snake_head_x[snake_length-1], snake_head_y[snake_length-1], RED);
			}
			if(dir == DOWN) {
				y_cord += 1;
				for(int i = 0; i < snake_length - 1; i++) {
					snake_head_x[i] = snake_head_x[i+1];
					snake_head_y[i] = snake_head_y[i+1];
					lcd_DrawPoint(snake_head_x[i], snake_head_y[i], RED);
				}
				snake_head_y[snake_length-1] = y_cord;
				lcd_DrawPoint(snake_head_x[snake_length-1], snake_head_y[snake_length-1], RED);
			}
			if((snake_head_x[snake_length-1] == food_x1 && snake_head_y[snake_length-1] == food_y1)
			   || (snake_head_x[snake_length-1] == food_x1+1 && snake_head_y[snake_length-1] == food_y1+1)) {
				if(dir == RIGHT) {
					for(int i = snake_length; i < snake_length + FOOD_BONUS; i++) {
						snake_head_x[i] = ++x_cord;
						snake_head_y[i] = snake_head_y[i-1];
					}
//					snake_head_y[snake_length] = snake_head_y[snake_length-1];
//					snake_head_y[snake_length+1] = snake_head_y[snake_length];
				}
				if(dir == LEFT) {
					for(int i = snake_length; i < snake_length + FOOD_BONUS; i++) {
						snake_head_x[i] = --x_cord;
						snake_head_y[i] = snake_head_y[i-1];
					}
//					x_cord -= 1;
//					snake_head_x[snake_length] = x_cord--;
//					snake_head_x[snake_length+1] = x_cord;
//					snake_head_y[snake_length] = snake_head_y[snake_length-1];
//					snake_head_y[snake_length+1] = snake_head_y[snake_length];
				}
				if(dir == UP) {
					for(int i = snake_length; i < snake_length + FOOD_BONUS; i++) {
						snake_head_x[i] = snake_head_x[i - 1];
						snake_head_y[i] = --y_cord;
					}
//					y_cord -= 1;
//					snake_head_x[snake_length] = snake_head_x[snake_length-1];
//					snake_head_x[snake_length+1] = snake_head_x[snake_length];
//					snake_head_y[snake_length] = y_cord--;
//					snake_head_y[snake_length+1] = y_cord;
				}
				if(dir == DOWN) {
					for(int i = snake_length; i < snake_length + FOOD_BONUS; i++) {
						snake_head_x[i] = snake_head_x[i - 1];
						snake_head_y[i] = ++y_cord;
					}
//					y_cord += 1;
//					snake_head_x[snake_length] = snake_head_x[snake_length-1];
//					snake_head_x[snake_length+1] = snake_head_x[snake_length];
//					snake_head_y[snake_length] = y_cord++;
//					snake_head_y[snake_length+1] = y_cord;
				}
				food_status = 1;
                snake_length += FOOD_BONUS;


			}
			for(int i = 0; i < snake_length - 1; i++) {
				if(snake_head_x[snake_length-1] == snake_head_x[i] && snake_head_y[snake_length-1] == snake_head_y[i]) {
					lcd_Clear(BLACK);
					lcd_Fill(40, 10, 200, 60, GBLUE);
					lcd_ShowStr(50, 20, "SKILL ISSUE", RED, BLACK, 24, 1);
					HAL_Delay(3000);
					draw_Status = INIT;
					break;
				}
				if(snake_head_x[snake_length-1] == 1 || snake_head_x[snake_length-1] == 239 ||
						snake_head_y[snake_length-1] == 1 || snake_head_y[snake_length-1] == 160) {
					lcd_Clear(BLACK);
					lcd_Fill(40, 10, 200, 60, GBLUE);
					lcd_ShowStr(50, 20, "SKILL ISSUE", RED, BLACK, 24, 1);
					HAL_Delay(3000);
					draw_Status = INIT;
					break;
				}
			}
			break;
		default:
			break;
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

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
