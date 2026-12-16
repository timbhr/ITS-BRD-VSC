/**
 ******************************************************************************
 * @file    ds18x20.c
 * @author  Tim Behrens, Nishan Khatiwada
 * @brief   Aufgabe 4
 *          Ansteuerung der Temperatursensoren DS18B20 (Family Code
 *          0x28) und DS18S20 (Family Code 0x10): Messung starten,
 *          Scratchpad lesen, Umrechnung in Grad Celsius
 * @date    Dezember 2026
 ******************************************************************************
 */


#include "ds18x20.h"

#include <stdint.h>

#include "onewire.h"
#include "ow_gpio.h"
#include "crc8.h"
#include "timekeeping.h"

/* Convert the temperature value of a DS18B20. */
static double ds_conv_b20(const uint8_t *scratch)
{
    uint16_t raw_unsigned;
    int16_t raw_signed;

    /* LSB first: byte 0 = low byte, byte 1 = high byte */
    raw_unsigned = (uint16_t)(((uint32_t)scratch[1] << 8U) | (uint32_t)scratch[0]); // NOLINT(readability-magic-numbers): 8 bits per byte

    /* Two's complement value in 1/16 degree C (12 bit resolution) */
    raw_signed = (int16_t)raw_unsigned;

    return raw_signed / 16.0; // NOLINT(readability-magic-numbers): 16 steps per degree C (data sheet DS18B20)
}

/* Convert the temperature value of a DS18S20. */
static double ds_conv_s20(const uint8_t *scratch)
{
    uint16_t raw_unsigned;
    int16_t raw_signed;

    uint8_t count_remain;
    uint8_t count_per_c;

    double temp_read;

    /* LSB first: byte 0 = low byte, byte 1 = high byte (sign) */
    raw_unsigned = (uint16_t)(((uint32_t)scratch[1] << 8U) | (uint32_t)scratch[0]); // NOLINT(readability-magic-numbers): 8 bits per byte

    /* Data sheet: TEMP_READ = raw value with the 0.5 degree bit (bit 0)
       truncated. Clearing bit 0 before the division does exactly that,
       also for negative values (two's complement). */
    raw_signed = (int16_t)(raw_unsigned & 0xFFFEU); // NOLINT(readability-magic-numbers): mask clears bit 0 (0.5 degree bit)

    count_remain = scratch[6]; // NOLINT(readability-magic-numbers): scratchpad byte 6 = COUNT_REMAIN
    count_per_c = scratch[7];  // NOLINT(readability-magic-numbers): scratchpad byte 7 = COUNT_PER_C

    if (count_per_c == 0)
    {
        return 0.0;
    }

    temp_read = raw_signed / 2.0; // NOLINT(readability-magic-numbers): raw value in 1/2 degree C

    /* Extended resolution formula from the DS18S20 data sheet */
    return temp_read - 0.25 // NOLINT(readability-magic-numbers): constant from data sheet formula
           + ((double)(count_per_c - count_remain) / count_per_c);
}

/* Start a temperature conversion on all connected sensors. */
int ds_start_conversion_all(void)
{
    if (ow_skip_rom() != OW_OK)
    {
        return OW_ERR_NO_PRESENCE;
    }

    /* Send the Convert T command. */
    ow_write_byte(0x44); // NOLINT(readability-magic-numbers): function command Convert T

    /* Supply strong pull-up power during conversion. */
    ow_strong_pullup_enable();

    time_delay_ms(750); // NOLINT(readability-magic-numbers): max. conversion time at 12 bit (data sheet)

    /* Return the data pin to normal open-drain mode. */
    ow_strong_pullup_disable();

    return OW_OK;
}

/* Read and convert the temperature of one sensor. */
int ds_read_temp(const OwRomId *id, double *temp) // NOLINT(readability-identifier-length): 'id' is the common name for the ROM ID
{
    uint8_t scratchpad[9]; // NOLINT(readability-magic-numbers): scratchpad has 9 bytes

    if (id == 0 || temp == 0)
    {
        return DS_ERR_INVALID_ARG;
    }

    /* Select the sensor using its ROM ID. */
    int result = ow_match_rom(id);

    if (result != OW_OK)
    {
        return result;
    }

    /* Send the Read Scratchpad command. */
    ow_write_byte(0xBE); // NOLINT(readability-magic-numbers): function command Read Scratchpad

    /* Read all 9 scratchpad bytes. */
    for (int i = 0; i < 9; i++) // NOLINT(readability-magic-numbers): scratchpad has 9 bytes
    {
        scratchpad[i] = ow_read_byte();
    }

    /* Check the CRC of the received scratchpad. */
    if (!crc8_check(scratchpad, 9)) // NOLINT(readability-magic-numbers): 8 data bytes + CRC
    {
        return DS_ERR_CRC;
    }

    /* Select the correct conversion formula. */
    if (id->b[0] == DS18B20_FAMILY)
    {
        *temp = ds_conv_b20(scratchpad);
    }
    else if (id->b[0] == DS18S20_FAMILY)
    {
        /* COUNT_PER_C (byte 7) must not be 0 and COUNT_REMAIN (byte 6)
           not larger than COUNT_PER_C, otherwise the formula is invalid */
        if (scratchpad[7] == 0 ||            // NOLINT(readability-magic-numbers): byte 7 = COUNT_PER_C
            scratchpad[6] > scratchpad[7])   // NOLINT(readability-magic-numbers): byte 6 = COUNT_REMAIN
        {
            return DS_ERR_INVALID_SCRATCHPAD;
        }

        *temp = ds_conv_s20(scratchpad);
    }
    else
    {
        return DS_ERR_UNKNOWN_FAMILY;
    }

    return OW_OK;
}

// EOF
