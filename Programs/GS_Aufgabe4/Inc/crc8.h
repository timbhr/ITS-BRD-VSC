/**
 ******************************************************************************
 * @file    crc8.h
 * @author  Tim Behrens, Nishan Khatiwada
 * @brief   Aufgabe 4
 *          Berechnung und Pruefung der 8-Bit-CRC (Dallas/Maxim,
 *          X^8 + X^5 + X^4 + 1, s. AN27)
 * @date    Dezember 2026
 ******************************************************************************
 */

#ifndef CRC8_H
#define CRC8_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

uint8_t crc8_calc(const uint8_t *data, size_t length);

bool crc8_check(const uint8_t *data, size_t length);

#endif // CRC8_H

// EOF
