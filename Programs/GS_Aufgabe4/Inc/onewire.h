/**
 ******************************************************************************
 * @file    onewire.h
 * @author  Tim Behrens, Nishan Khatiwada
 * @brief   Aufgabe 4
 *          1-Wire-Busschicht: Reset mit Presence-Erkennung,
 *          Senden und Empfangen von Bits und Bytes mit dem
 *          geforderten Timing, starker Pull-up fuer die Messzeit
 * @date    Dezember 2026
 ******************************************************************************
 */

#ifndef ONEWIRE_H
#define ONEWIRE_H

#include <stdint.h>
#include <stdbool.h>

void ow_init(void);

bool ow_reset(void);

void ow_write_bit(uint8_t bit);
uint8_t ow_read_bit(void);

void ow_write_byte(uint8_t byte);
uint8_t ow_read_byte(void);

#endif // ONEWIRE_H

// EOF
