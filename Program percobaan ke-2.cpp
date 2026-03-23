/**
 * @file main.c
 * @brief Kontrol 2 LED dengan 2 pushbutton pada STM32F103 clone.
 *
 * Pair 1 (eksternal 1):
 * - PA0 ---- pushbutton ---- GND (input pull-up internal)
 * - PA3 ---- resistor 220R ---- anoda LED ---- katoda ke GND (active-high)
 *
 * Pair 2 (eksternal 2):
 * - PA1 ---- pushbutton ---- GND (input pull-up internal)
 * - PA2 ---- resistor 220R ---- anoda LED ---- katoda ke GND (active-high)
 *
 * Perilaku kedua pair sama:
 * - Tiap tombol ditekan: LED pasangannya toggle ON/OFF. 
 */

#include "stm32f1xx_hal.h"
#include <string.h>

#define LED1_PORT GPIOA
#define LED1_PIN GPIO_PIN_3

#define BTN_INT_PORT GPIOA
#define BTN_INT_PIN GPIO_PIN_0

#define LED2_PORT GPIOA
#define LED2_PIN GPIO_PIN_2

#define BTN_EXT_PORT GPIOA
#define BTN_EXT_PIN GPIO_PIN_1

UART_HandleTypeDef huart1;

void SystemClock_Config(void);
static void GPIO_Init(void);
static void UART1_Init(void);
static void UART_SendText(const char *text);

static void LED1_Set(uint8_t on)
{
    HAL_GPIO_WritePin(LED1_PORT, LED1_PIN, on ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

static void LED2_Set(uint8_t on)
{
    HAL_GPIO_WritePin(LED2_PORT, LED2_PIN, on ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

static void UART_SendText(const char *text)
{
    HAL_UART_Transmit(&huart1, (uint8_t *)text, (uint16_t)strlen(text), 100);
}

int main(void)
{
    uint8_t led1_on = 0;
    uint8_t led2_on = 0;

    HAL_Init();
    SystemClock_Config();
    GPIO_Init();
    UART1_Init();

    LED1_Set(led1_on);
    LED2_Set(led2_on);
    UART_SendText("System ready. FTDI logger active.\r\n");
    UART_SendText("Button1(PA0) -> LED External1(PA3), Button2(PA1) -> LED External2(PA2).\r\n");
    UART_SendText("LED External1 OFF\r\n");
    UART_SendText("LED External2 OFF\r\n");

    while (1)
    {
        if (HAL_GPIO_ReadPin(BTN_INT_PORT, BTN_INT_PIN) == GPIO_PIN_RESET)
        {
            HAL_Delay(25);

            if (HAL_GPIO_ReadPin(BTN_INT_PORT, BTN_INT_PIN) == GPIO_PIN_RESET)
            {
                led1_on = (uint8_t)!led1_on;
                LED1_Set(led1_on);
                UART_SendText(led1_on ? "BTN1 pressed: LED External1 ON\r\n"
                                      : "BTN1 pressed: LED External1 OFF\r\n");

                while (HAL_GPIO_ReadPin(BTN_INT_PORT, BTN_INT_PIN) == GPIO_PIN_RESET)
                {
                    HAL_Delay(5);
                }
            }
        }

        if (HAL_GPIO_ReadPin(BTN_EXT_PORT, BTN_EXT_PIN) == GPIO_PIN_RESET)
        {
            HAL_Delay(25);

            if (HAL_GPIO_ReadPin(BTN_EXT_PORT, BTN_EXT_PIN) == GPIO_PIN_RESET)
            {
                led2_on = (uint8_t)!led2_on;
                LED2_Set(led2_on);
                UART_SendText(led2_on ? "BTN2 pressed: LED External2 ON\r\n"
                                      : "BTN2 pressed: LED External2 OFF\r\n");

                while (HAL_GPIO_ReadPin(BTN_EXT_PORT, BTN_EXT_PIN) == GPIO_PIN_RESET)
                {
                    HAL_Delay(5);
                }
            }
        }
    }
}

static void GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();
    HAL_GPIO_WritePin(LED1_PORT, LED1_PIN, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LED2_PORT, LED2_PIN, GPIO_PIN_RESET);

    GPIO_InitStruct.Pin = LED1_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(LED1_PORT, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = LED2_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(LED2_PORT, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = BTN_INT_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(BTN_INT_PORT, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = BTN_EXT_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(BTN_EXT_PORT, &GPIO_InitStruct);
}

static void UART1_Init(void)
{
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
        while (1)
        {
        }
    }
}

void HAL_UART_MspInit(UART_HandleTypeDef *uartHandle)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    if (uartHandle->Instance == USART1)
    {
        __HAL_RCC_USART1_CLK_ENABLE();
        __HAL_RCC_GPIOA_CLK_ENABLE();

        GPIO_InitStruct.Pin = GPIO_PIN_9;
        GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
        HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

        GPIO_InitStruct.Pin = GPIO_PIN_10;
        GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
        GPIO_InitStruct.Pull = GPIO_NOPULL;
        HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    }
}

void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI_DIV2;
    RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL16;
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        while (1)
        {
        }
    }

    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK |
                                  RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
    {
        while (1)
        {
        }
    }
}

void SysTick_Handler(void)
{
    HAL_IncTick();
}