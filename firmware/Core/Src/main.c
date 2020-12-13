/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2020 STMicroelectronics.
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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "lcd.h"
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
ADC_HandleTypeDef hadc2;

TIM_HandleTypeDef htim1;
TIM_HandleTypeDef htim2;
TIM_HandleTypeDef htim3;
TIM_HandleTypeDef htim4;

/* USER CODE BEGIN PV */
_Bool flag_lcd=0, start = 0;

_Bool flag_B1=0, flag_B3=0, flag_B4=0, flag_B5=0;

_Bool flag_B2a=0, flag_B2b=0, flag_B2c=0, flag_B2d=0, flag_B2e=0, flag_B2f=0, flag_B2g=0, flag_B2h=0;

uint8_t  selecao=1, ciclo=100, seta=1;

uint8_t tpsubida=0, tpdescida=0, economia=0, patamar=0, protecao=0;
uint32_t freio=0;
//------------------- variaveis conversao ad ---------------------------//

_Bool flagAD=0;
uint32_t result=0;
uint32_t resultado=0, cent=0, resto=0, corrente=0, centi=0, restoi=0;
uint32_t desarme =300;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM1_Init(void);
static void MX_TIM2_Init(void);
static void MX_TIM3_Init(void);
static void MX_TIM4_Init(void);
static void MX_ADC2_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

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
  MX_TIM1_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
  MX_ADC2_Init();
  /* USER CODE BEGIN 2 */

  HAL_TIM_Base_Start_IT(&htim1);
  HAL_TIM_PWM_Start_IT(&htim1, TIM_CHANNEL_1);

  lcd_init();
  lcd_goto(0x84);
  lcd_puts("Filipe  Melo");
  lcd_goto(0xC5);
  lcd_puts("23/10/2020");
  lcd_goto(0xD7);
  lcd_puts("STM32 f103C8t6");
  HAL_Delay(2500);
  HAL_GPIO_WritePin(LCD_RS_GPIO_Port,LCD_RS_Pin,RESET);
  lcd_write(0x01);
  HAL_Delay(20);
  HAL_GPIO_WritePin(LCD_RS_GPIO_Port,LCD_RS_Pin,SET);

  HAL_ADC_Start_IT(&hadc2);   // inicia a conversao AD

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {

      	  if ( flagAD == 1 )
      	      	 		 	 	  {

      		                         resultado = result * 0.070800781; //resolucao  // 2.9 / 4096 * 100   // 100 n casas decimais
      	      	 		 	 		 cent = resultado / 100;
      	      	 		 	 		 resto = resultado%100;

      	      	 		 	 	     corrente = (result * 0.000782644) * 95; //
      	      	 		 	 	     centi = corrente / 100;
      	      	 		 	 	     restoi = corrente%100;


      	      	 		 	 		 flagAD = 0;
      	      	 		 	 		 HAL_Delay(75);
      	      	 		 	 	     HAL_ADC_Start_IT(&hadc2);



      	      	 		 	 	  } // end programa de leitura ad

//------------------------------ Botao 1 troca menus ---------------------------------------------------//


           	  if (HAL_GPIO_ReadPin(B1_GPIO_Port,B1_Pin)==0)  flag_B1 = 1;      // se botao pressionado seta flag
           	                                                                   // botao solto?
           	  if ( HAL_GPIO_ReadPin(B1_GPIO_Port,B1_Pin)==1 && flag_B1 == 1 )  // botao solto e flag setada
           	  {
           		  flag_B1 = 0; // reseta flag

           		  selecao++;   // incrementa menu
           		  lcd_clear();

           		  if ( selecao == 10 ) selecao = 1; // retorna menu 1

           	  }// end troca menus

//-------------------------------- rampa subida ------------------------------------------------------//

           	  if ( selecao == 1 )  // menu1
           	  {

           		  lcd_goto(0x83); lcd_puts("Rampa de Subida:");
           		  lcd_goto(0x99); lcd_puts("[s]");

           		  if (HAL_GPIO_ReadPin(B2_GPIO_Port,B2_Pin)==0)  flag_B2f = 1;
           		  if (HAL_GPIO_ReadPin(B2_GPIO_Port,B2_Pin)==1 && flag_B2f == 1 )

           		  {
           		        flag_B2f = 0;
           		 	    tpsubida++;
           		 	    if( tpsubida == 16 ) tpsubida =0;
           		 	    lcd_goto(0x95); lcd_printd(tpsubida);
           		 	    lcd_puts(" ");

           		  }

           	  }// end menu 1

//------------------------------------ rampa descida ------------------------------------------------//


           	  if ( selecao == 2 )  // menu2
           	 	  {

           		  lcd_goto(0x82); lcd_puts("Rampa de Descida:");
           		  lcd_goto(0x99); lcd_puts("[s]");

           		  if (HAL_GPIO_ReadPin(B2_GPIO_Port,B2_Pin)==0)  flag_B2g = 1;
           		  if (HAL_GPIO_ReadPin(B2_GPIO_Port,B2_Pin)==1 && flag_B2g == 1 )

           		  {
           		  	   flag_B2g = 0;
           		  	   tpdescida++;
           		  	   if( tpdescida == 16 ) tpdescida =0;
           		  	   lcd_goto(0x95); lcd_printd(tpdescida);
           		  	   lcd_puts(" ");

           		      }

           	 	  }// end menu 2

 //---------------------------------- economia energia ---------------------------------------------//

           	  if ( selecao == 3 )  // menu3
           	  {

           		  lcd_goto(0x80); lcd_puts("Economia de Energia:");
           		  lcd_goto(0x99); lcd_puts("[%]");

           		  if (HAL_GPIO_ReadPin(B2_GPIO_Port,B2_Pin)==0)  flag_B2a = 1;
           		  if (HAL_GPIO_ReadPin(B2_GPIO_Port,B2_Pin)==1 && flag_B2a == 1 )

           		  {
           			  flag_B2a = 0;
           			  economia+=10;
           			  if( economia > 91 ) economia =0;
           			  lcd_goto(0x95); lcd_printd(economia);

           		  }

           	  }// end menu 3

//-------------------------------- patamar inicial ----------------------------------------------//

           	  if ( selecao == 4 )  // menu4
           	  {

           		  lcd_goto(0x82); lcd_puts("Patamar Inicial:");
           		  lcd_goto(0x99); lcd_puts("[%]");

           		 if (HAL_GPIO_ReadPin(B2_GPIO_Port,B2_Pin)==0)  flag_B2b = 1;
           		 if (HAL_GPIO_ReadPin(B2_GPIO_Port,B2_Pin)==1 && flag_B2b == 1 )

           		 {
           		 	  flag_B2b = 0;
           		 	  patamar+=10;
           		 	  if( patamar > 91 ) patamar = 0;
           		 	  lcd_goto(0x95); lcd_printd(patamar);

           		 }


           	  }// end menu 4

//------------------------------- protecao corrente --------------------------------------------//

           	  if ( selecao == 5 )  // menu5
           	  {

           		  lcd_goto(0x81); lcd_puts("Protecao Corrente:");
           		  lcd_goto(0x99); lcd_puts("[%]");

           		 if (HAL_GPIO_ReadPin(B2_GPIO_Port,B2_Pin)==0)  flag_B2c = 1;
           		 if (HAL_GPIO_ReadPin(B2_GPIO_Port,B2_Pin)==1 && flag_B2c == 1 )

           		 {
           		 	 flag_B2c = 0;
           		     protecao+=10;
           		 	 if( protecao > 91 ) protecao = 0;
           		 	 lcd_goto(0x95); lcd_printd(protecao);

           		 }

           	  }// end menu 5

//------------------------------------ freio cc ------------------------------------------------//

           	  if ( selecao == 6 )  // menu6
           	  {

           		  lcd_goto(0x85); lcd_puts("Freio CC:");
           		  lcd_goto(0x9C); lcd_puts("[ms]");

           		 if (HAL_GPIO_ReadPin(B2_GPIO_Port,B2_Pin)==0)  flag_B2d = 1;
           	     if (HAL_GPIO_ReadPin(B2_GPIO_Port,B2_Pin)==1 && flag_B2d == 1 )

           		  {
           		 	 flag_B2d = 0;
           		     freio+=100;
           		 	 if( freio > 2001 ) freio = 0;
           		 	 lcd_goto(0x95); lcd_printd(freio);

           		  }

           	  }// end menu 6

//------------------------------------- seletor carga --------------------------------------------//

           	  if ( selecao == 7 )  // menu7
           	  {

           		  lcd_goto(0x81); lcd_puts("Seletor de Carga:");
           		  lcd_goto(0x94); lcd_puts("Indutiva:");
           		  lcd_goto(0xD4); lcd_puts("Resistiva:");

           		if (HAL_GPIO_ReadPin(B2_GPIO_Port,B2_Pin)==0)  flag_B2e = 1;
           		if (HAL_GPIO_ReadPin(B2_GPIO_Port,B2_Pin)==1 && flag_B2e == 1 )

           		  {
           			flag_B2e = 0;
           			seta++;

           			if( seta == 3 ) seta = 1;
           			if( seta == 1 )
           			{
           				lcd_goto(0x9F); lcd_puts("<--");
           				lcd_goto(0xDF); lcd_puts("   ");

           			}

           			if( seta == 2 )
           					{
           						lcd_goto(0x9F); lcd_puts("   ");
           						lcd_goto(0xDF); lcd_puts("<--");

           					}
           		     }

           	  }// end menu 7

//-------------------------------------- valores selecionados ----------------------------------------//

           	  if ( selecao == 8 )
           	  {
           		  lcd_goto(0x80); lcd_puts("TS:"); lcd_goto(0x84); lcd_printd(tpsubida);
           		  lcd_goto(0xC0); lcd_puts("TD:"); lcd_goto(0xC4); lcd_printd(tpdescida);
           		  lcd_goto(0x94); lcd_puts("EE:"); lcd_goto(0x98); lcd_printd(economia);
           		  lcd_goto(0x8A); lcd_puts("PI:"); lcd_goto(0x8E); lcd_printd(patamar);
           		  lcd_goto(0xCA); lcd_puts("PC:"); lcd_goto(0xCE); lcd_printd(protecao);
           		  lcd_goto(0x9E); lcd_puts("FC:"); lcd_goto(0xA2); lcd_printd(freio);


           	  }//end menu 8



 //----------------------------------- tela start --------------------------------------------------//


           	  if ( selecao == 9 )
           	  {

           		 lcd_goto(0x80); lcd_printd(ciclo); lcd_puts(" ");  // variavel pwm ciclo
                 lcd_goto(0x86); lcd_puts("[PWM]");
           		 //lcd_goto(0xC0);
           		 //lcd_printd(cent);
           		 //lcd_puts(",");             //  mostra tensao entrada adc
           		 //lcd_printd(resto);
           		 //lcd_goto(0xC6);
           		 //lcd_puts("[V]");

           		 //lcd_goto(0x94);
           		 //lcd_printd(resultado);     // retorno calculo adc

           		 lcd_goto(0xC0);
           		 lcd_printd(centi);
           	     lcd_puts(",");             //  mostra corrente
           	     lcd_printd(restoi);
                 lcd_goto(0xC6);
           		 lcd_puts("[I]");

           		 lcd_goto(0x94); lcd_puts("     Aguardando     ");
           		 lcd_goto(0xD4); lcd_puts("      START!!!      ");




 //-------------------------------logica sobrecorrente----------------------------------------------//

           		 if ( protecao != 0 )
           		 {

           			if ( resultado == 0 ) HAL_GPIO_WritePin(Sobre_corrente_GPIO_Port, Sobre_corrente_Pin, SET);

           			if ( ciclo < 50 ) desarme = 190 + ( protecao / 100 );

           			if ( resultado >= desarme )
           			{

           				HAL_GPIO_WritePin(Sobre_corrente_GPIO_Port, Sobre_corrente_Pin, RESET);
           				HAL_GPIO_WritePin(ByPass_GPIO_Port, ByPass_Pin, SET);
           				ciclo = 100;
           			 lcd_goto(0x94); lcd_puts("       ALARME       ");
           			 lcd_goto(0xD4); lcd_puts("  SOBRECORRENTE!!!  ");

           			 HAL_Delay(2500);

           			}

           		 }// end logica sobre corrente


           		  if (HAL_GPIO_ReadPin(B3_GPIO_Port,B3_Pin)==0)  flag_B3 = 1;     // botao start
           		  if (HAL_GPIO_ReadPin(B3_GPIO_Port,B3_Pin)==1 && flag_B3 == 1 )

           		  {
           			  flag_B3 =0; // reseta flag botao start
           			 lcd_goto(0x94); lcd_puts("                    ");
           			 lcd_goto(0xD4); lcd_puts("                    ");

          //---------------------------------logica patamar ---------------------------------------------------------------

           			  ciclo =ciclo-patamar;                             // logica patamar inicial

           			  if ( patamar != 0 )
           			  {

           				tpsubida = tpsubida + ( (patamar * 1.5)  / 10  );

           			  }// end logica patamar


           			  HAL_TIM_Base_Stop_IT(&htim1);
           			  TIM2-> PSC = tpsubida*1000;    // aponta prescaler para tempos de 1 segundo
           			  TIM4-> PSC = tpdescida*1000;   // aponta prescaler para tempos de 1 segundo
           			  HAL_TIM_Base_Start_IT(&htim1);

           			  HAL_TIM_Base_Start_IT(&htim2); // start rampa subida

           		  }// end botao start


           		  if (HAL_GPIO_ReadPin(B4_GPIO_Port,B4_Pin)==0)  flag_B4 = 1;     // botao stop
           		  if (HAL_GPIO_ReadPin(B4_GPIO_Port,B4_Pin)==1 && flag_B4 == 1 )
           		  {
           			  flag_B4 =0;
           			  HAL_GPIO_WritePin(ByPass_GPIO_Port, ByPass_Pin, SET);      // reseta bypass
           			  HAL_TIM_Base_Start_IT(&htim4);                             // inicia decremento

           		  }// end botao stop

//------------------------------------ logica freio cc----------------------------------------------//

           		HAL_GPIO_WritePin(Break1_GPIO_Port, Break1_Pin, SET);
           		HAL_GPIO_WritePin(Break2_GPIO_Port, Break2_Pin, SET);

           		if (HAL_GPIO_ReadPin(B5_GPIO_Port,B5_Pin)==0)  flag_B5 = 1;     // botao stop
           	    if (HAL_GPIO_ReadPin(B5_GPIO_Port,B5_Pin)==1 && flag_B5 == 1 )
           	    {

           	    	ciclo=100;                                            // zera pwm
           	    	HAL_GPIO_WritePin(ByPass_GPIO_Port, ByPass_Pin, SET); // reseta bypass

           	    	HAL_Delay(50);   // delay para acionamento dos rele

           	    	HAL_GPIO_WritePin(Break1_GPIO_Port, Break1_Pin, RESET); // CC no bobinado do motor
           	        HAL_GPIO_WritePin(Break2_GPIO_Port, Break2_Pin, RESET); // CC no bobinado do motor

           	        HAL_Delay(freio);

           	     HAL_GPIO_WritePin(Break1_GPIO_Port, Break1_Pin, SET); // AC no bobinado do motor
           	     HAL_GPIO_WritePin(Break2_GPIO_Port, Break2_Pin, SET); // AC no bobinado do motor

           	  lcd_goto(0x94); lcd_puts("      Freio CC      ");
           	  lcd_goto(0xD4); lcd_puts("     ATIVADO!!!     ");

           	  HAL_Delay(2500);

                 flag_B5 = 0;

           	    }// end press b5



           	  }// end menu 9

//------------------------------------conversao ad -----------------------------------------------//


              }// end while

           }// end main
           /**
             * @brief System Clock Configuration
             * @retval None
             */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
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

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_ADC;
  PeriphClkInit.AdcClockSelection = RCC_ADCPCLK2_DIV6;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief ADC2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC2_Init(void)
{

  /* USER CODE BEGIN ADC2_Init 0 */

  /* USER CODE END ADC2_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC2_Init 1 */

  /* USER CODE END ADC2_Init 1 */
  /** Common config
  */
  hadc2.Instance = ADC2;
  hadc2.Init.ScanConvMode = ADC_SCAN_DISABLE;
  hadc2.Init.ContinuousConvMode = DISABLE;
  hadc2.Init.DiscontinuousConvMode = DISABLE;
  hadc2.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc2.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc2.Init.NbrOfConversion = 1;
  if (HAL_ADC_Init(&hadc2) != HAL_OK)
  {
    Error_Handler();
  }
  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_2;
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLETIME_41CYCLES_5;
  if (HAL_ADC_ConfigChannel(&hadc2, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC2_Init 2 */

  /* USER CODE END ADC2_Init 2 */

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
  TIM_OC_InitTypeDef sConfigOC = {0};
  TIM_BreakDeadTimeConfigTypeDef sBreakDeadTimeConfig = {0};

  /* USER CODE BEGIN TIM1_Init 1 */

  /* USER CODE END TIM1_Init 1 */
  htim1.Instance = TIM1;
  htim1.Init.Prescaler = 5999;
  htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim1.Init.Period = 99;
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
  if (HAL_TIM_PWM_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_LOW;
  sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
  sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
  if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  sBreakDeadTimeConfig.OffStateRunMode = TIM_OSSR_DISABLE;
  sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_DISABLE;
  sBreakDeadTimeConfig.LockLevel = TIM_LOCKLEVEL_OFF;
  sBreakDeadTimeConfig.DeadTime = 0;
  sBreakDeadTimeConfig.BreakState = TIM_BREAK_DISABLE;
  sBreakDeadTimeConfig.BreakPolarity = TIM_BREAKPOLARITY_HIGH;
  sBreakDeadTimeConfig.AutomaticOutput = TIM_AUTOMATICOUTPUT_DISABLE;
  if (HAL_TIMEx_ConfigBreakDeadTime(&htim1, &sBreakDeadTimeConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM1_Init 2 */

  /* USER CODE END TIM1_Init 2 */
  HAL_TIM_MspPostInit(&htim1);

}

/**
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM2_Init(void)
{

  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 9999;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 719;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */

}

/**
  * @brief TIM3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM3_Init(void)
{

  /* USER CODE BEGIN TIM3_Init 0 */

  /* USER CODE END TIM3_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM3_Init 1 */

  /* USER CODE END TIM3_Init 1 */
  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 9999;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 2159;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim3, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM3_Init 2 */

  /* USER CODE END TIM3_Init 2 */

}

/**
  * @brief TIM4 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM4_Init(void)
{

  /* USER CODE BEGIN TIM4_Init 0 */

  /* USER CODE END TIM4_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM4_Init 1 */

  /* USER CODE END TIM4_Init 1 */
  htim4.Instance = TIM4;
  htim4.Init.Prescaler = 9999;
  htim4.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim4.Init.Period = 719;
  htim4.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim4.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim4) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim4, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim4, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM4_Init 2 */

  /* USER CODE END TIM4_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LD1_GPIO_Port, LD1_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, D4_Pin|D5_Pin|D6_Pin|D7_Pin
                          |LCD_RS_Pin|LCD_EN_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, Break2_Pin|Break1_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, Sobre_corrente_Pin|ByPass_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin : LD1_Pin */
  GPIO_InitStruct.Pin = LD1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LD1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : Det_Zero_Pin */
  GPIO_InitStruct.Pin = Det_Zero_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(Det_Zero_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : D4_Pin D5_Pin D6_Pin D7_Pin
                           Sobre_corrente_Pin ByPass_Pin LCD_RS_Pin LCD_EN_Pin */
  GPIO_InitStruct.Pin = D4_Pin|D5_Pin|D6_Pin|D7_Pin
                          |Sobre_corrente_Pin|ByPass_Pin|LCD_RS_Pin|LCD_EN_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : B3_Pin B2_Pin B1_Pin B4_Pin */
  GPIO_InitStruct.Pin = B3_Pin|B2_Pin|B1_Pin|B4_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : B5_Pin */
  GPIO_InitStruct.Pin = B5_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(B5_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : Break2_Pin Break1_Pin */
  GPIO_InitStruct.Pin = Break2_Pin|Break1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI0_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI0_IRQn);

}

/* USER CODE BEGIN 4 */

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) // int ext para detector de zero com prioridade maxima
{

	if (GPIO_Pin == Det_Zero_Pin)
	{

		HAL_TIM_Base_Stop_IT(&htim1); // primeiro pausa o timer por recomedacao da st

		TIM1 -> CNT = 99;             // inicia o contador das 100 variacoes em 0
		                              // por recomendacao colocasse igual counter period que eh 99
		HAL_TIM_Base_Start_IT(&htim1);

	}// end interrupcao det zero

}// end int externa det zero

//----------------------------------------------------------------------------------------------------------------

void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim)
{

	TIM1 -> CCR1= ciclo; // ccr1 igual a ciclo para poder alterar o ciclo de trabalho
                         // no ioc em pulse 16 iniciar em 100 ou seja maxima largura do pulso
}// end int de retorno do pwm

//----------------------------------------------------------------------------------------------------------------

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{

	if ( htim -> Instance == TIM2 )     // ouve interrupcao pwm sim?
	{
		ciclo--;                        // decrementa ciclo
		if ( ciclo == 0 )
	{

		HAL_TIM_Base_Stop_IT(&htim2);

		tpsubida = tpsubida - ( (patamar * 1.5 ) /10); //  retorna tpsubida logica patamar

		HAL_GPIO_WritePin(ByPass_GPIO_Port, ByPass_Pin, RESET); // logica bypass

	}

//---------------------------- logica economia --------------------------------//

		 if ( ciclo == economia )

		 {
			 HAL_TIM_Base_Stop_IT(&htim2);

		 }

//-------------------------end logica economia --------------------------------//

}

	if ( htim -> Instance == TIM4 )
	{
		ciclo++;
		if ( ciclo == 100 )
		{

		HAL_TIM_Base_Stop_IT(&htim4);

		}

	}// end decremento



}// end interrupcoes timers

//---------------------- conversao ad ---------------------------------

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)

{

	 result = HAL_ADC_GetValue(&hadc2);    // carrega em result o valor da conversao ad    // quando entra aqui desliga o coversor ad	                                       // cria se a flag
	 flagAD = 1;

}// end interrupcao AD

//--------------------end conversao ad ---------------------------------

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */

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
     tex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
