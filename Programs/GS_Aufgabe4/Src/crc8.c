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

        for (int bit = 0; bit < 8; bit++) // NOLINT(readability-magic-numbers): 8 bits per byte
        {
            // Check whether the lowest bits are different.
            uint8_t mix = (uint8_t)((crc ^ current_byte) & 0x01U);

            // Shift the CRC one bit to the right.
            crc = (uint8_t)(crc >> 1U);

            // Apply the polynomial if necessary.
            if (mix != 0)
            {
                crc = (uint8_t)(crc ^ 0x8CU); // NOLINT(readability-magic-numbers): polynomial X^8+X^5+X^4+1, bit reversed (AN27)
            }

            // Move to the next bit of the received byte.
            current_byte = (uint8_t)(current_byte >> 1U);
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
