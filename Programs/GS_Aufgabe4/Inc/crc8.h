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

/**
 * @brief Calculate the Dallas/Maxim CRC8 over a block of bytes.
 *
 * @param data   Bytes to process
 * @param length Number of bytes
 *
 * @return Calculated CRC
 */
uint8_t crc8_calc(const uint8_t *data, size_t length);

/**
 * @brief Check a block whose last byte is the CRC of the bytes before it.
 *
 * Used for the ROM ID (8 bytes) and the scratchpad (9 bytes).
 *
 * @param data   Bytes including the CRC byte at the end
 * @param length Number of bytes including the CRC byte
 *
 * @return true if the CRC matches, false otherwise or if data is NULL
 */
bool crc8_check(const uint8_t *data, size_t length);

#endif // CRC8_H

// EOF
