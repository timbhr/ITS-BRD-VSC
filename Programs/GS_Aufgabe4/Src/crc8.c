/**
 ******************************************************************************
 * @file    crc8.c
 * @author  Tim Behrens, Nishan Khatiwada
 * @brief   Aufgabe 4
 *          Berechnung und Pruefung der 8-Bit-CRC (Dallas/Maxim,
 *          X^8 + X^5 + X^4 + 1, s. AN27)
 * @date    Dezember 2026
 ******************************************************************************
 */


#include "crc8.h"

uint8_t crc8_calc(const uint8_t *data, size_t length)
{
    uint8_t crc = 0;

    for (size_t i = 0; i < length; i++)
    {
        uint8_t current_byte = data[i];

        for (int bit = 0; bit < 8; bit++)
        {
            // Check whether the lowest bits are different.
            uint8_t mix = (crc ^ current_byte) & 0x01;

            // Shift the CRC one bit to the right.
            crc >>= 1;

            // Apply the polynomial if necessary.
            if (mix != 0)
            {
                crc ^= 0x8C;
            }

            // Move to the next bit of the received byte.
            current_byte >>= 1;
        }
    }

    return crc;
}

bool crc8_check(const uint8_t *data, size_t length)
{
    if (data == 0 || length < 1)
    {
        return false;
    }

    // Calculate CRC using all bytes except the last one.
    uint8_t calculated_crc = crc8_calc(data, length - 1);

    // Compare it with the CRC byte received from the sensor.
    return calculated_crc == data[length - 1];
}


// EOF
