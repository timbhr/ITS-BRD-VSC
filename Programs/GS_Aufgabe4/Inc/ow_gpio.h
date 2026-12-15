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

void ow_gpio_init(void);

void ow_pull_low(void);

void ow_release(void);

int ow_read_pin(void);

void ow_strong_pullup_enable(void);

void ow_strong_pullup_disable(void);

#endif
// EOF
