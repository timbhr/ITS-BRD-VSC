/**
 ******************************************************************************
 * @file    ow_gpio.h
 * @author  Tim Behrens, Nishan Khatiwada
 * @brief   Aufgabe 4
 *          Hardware-Abstraktion des 1-Wire-Busses an PD0/PD1:
 *          GPIO-Konfiguration, Bus auf 0 ziehen bzw. freigeben,
 *          Buspegel lesen, starken Pull-up ein-/ausschalten
 * @date    Dezember 2026
 ******************************************************************************
 */

#ifndef OW_GPIO_H
#define OW_GPIO_H

/**
 * @brief Configure PD0 (bus, open drain) and PD1 (push-pull, always 1).
 */
void ow_gpio_init(void);

/**
 * @brief Pull the 1-Wire bus to 0 (PD0 drives LOW).
 */
void ow_pull_low(void);

/**
 * @brief Release the bus, the pull-up resistor at PD1 pulls it to 1.
 */
void ow_release(void);

/**
 * @brief Read the current level of the bus.
 *
 * @return 1 if the bus is HIGH, 0 if it is LOW
 */
int ow_read_pin(void);

/**
 * @brief Strong pull-up on: PD0 drives 1 in push-pull mode.
 *
 * Used during the temperature conversion, when the parasitically powered
 * sensors need more current than the 3.3 kOhm resistor can supply.
 * Must be switched off before the next bus access.
 */
void ow_strong_pullup_enable(void);

/**
 * @brief Strong pull-up off: PD0 back to open drain, bus released.
 */
void ow_strong_pullup_disable(void);

#endif // OW_GPIO_H
// EOF
