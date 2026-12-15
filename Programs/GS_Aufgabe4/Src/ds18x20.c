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
static double ds_conv_b20(const uint8_t *sp)
{
    uint16_t raw_unsigned;
    int16_t raw_signed;

    raw_unsigned = ((uint16_t)sp[1] << 8) | sp[0];
    raw_signed = (int16_t)raw_unsigned;

    return raw_signed / 16.0;
}

/* Convert the temperature value of a DS18S20. */
static double ds_conv_s20(const uint8_t *sp)
{
    uint16_t raw_unsigned;
    int16_t raw_signed;

    uint8_t count_remain;
    uint8_t count_per_c;

    double temp_read;

    raw_unsigned = ((uint16_t)sp[1] << 8) | sp[0];
    raw_signed = (int16_t)raw_unsigned;

    count_remain = sp[6];
    count_per_c = sp[7];

    if (count_per_c == 0)
    {
        return 0.0;
    }

    temp_read = raw_signed / 2.0;

    return temp_read - 0.25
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
    ow_write_byte(0x44);

    /* Supply strong pull-up power during conversion. */
    ow_strong_pullup_enable();

    time_delay_ms(750);

    /* Return the data pin to normal open-drain mode. */
    ow_strong_pullup_disable();

    return OW_OK;
}

/* Read and convert the temperature of one sensor. */
int ds_read_temp(const OwRomId *id, double *temp)
{
    uint8_t scratchpad[9];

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
    ow_write_byte(0xBE);

    /* Read all 9 scratchpad bytes. */
    for (int i = 0; i < 9; i++)
    {
        scratchpad[i] = ow_read_byte();
    }

    /* Check the CRC of the received scratchpad. */
    if (!crc8_check(scratchpad, 9))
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
        if (scratchpad[7] == 0 ||
            scratchpad[6] > scratchpad[7])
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
