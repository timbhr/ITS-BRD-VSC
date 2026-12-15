/**
 ******************************************************************************
 * @file    ow_gpio.c
 * @author  Tim Behrens, Nishan Khatiwada
 * @brief   Aufgabe 4
 *          Hardware-Abstraktion des 1-Wire-Busses an PD0/PD1:
 *          GPIO-Konfiguration, Bus auf 0 ziehen bzw. freigeben,
 *          Buspegel lesen, starken Pull-up ein-/ausschalten
 * @date    Dezember 2026
 ******************************************************************************
 */

#include "ow_gpio.h"
#include "stm32f4xx_hal.h"

/**
 * @brief Initialize the GPIO pins for 1-Wire communication.
 *
 * PD0: Open-Drain output.
 * PD1: Push-Pull output, permanently HIGH during normal operation.
 */
void ow_gpio_init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /* Enable clock for GPIO port D */
    __HAL_RCC_GPIOD_CLK_ENABLE();

    /* Set both pins HIGH before configuring their output modes */
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_0 | GPIO_PIN_1, GPIO_PIN_SET);

    /* Configure PD0 as Open-Drain output */
    GPIO_InitStruct.Pin = GPIO_PIN_0;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FAST;

    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

    /* Configure PD1 as Push-Pull output */
    GPIO_InitStruct.Pin = GPIO_PIN_1;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FAST;

    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);
}

/**
 * @brief Pull the 1-Wire bus LOW.
 */
void ow_pull_low(void)
{
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_0, GPIO_PIN_RESET);
}

/**
 * @brief Release the 1-Wire bus.
 */
void ow_release(void)
{
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_0, GPIO_PIN_SET);
}

/**
 * @brief Read the current logic level of the 1-Wire bus.
 *
 * @return GPIO_PIN_SET if HIGH, GPIO_PIN_RESET if LOW.
 */
int ow_read_pin(void)
{
    return (int)HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_0);
}

// EOF
