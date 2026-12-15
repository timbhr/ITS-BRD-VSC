/**
 ******************************************************************************
 * @file    ow_rom.c
 * @author  Tim Behrens, Nishan Khatiwada
 * @brief   Aufgabe 4
 *          1-Wire-Netzwerkschicht: ROM-Befehle zum Adressieren
 *          der Sensoren (Read ROM, Match ROM, Skip ROM, Search ROM)
 * @date    Dezember 2026
 ******************************************************************************
 */


#include "ow_rom.h"
#include "onewire.h"
#include "crc8.h"


/* State required to continue a search across function calls. */
static uint8_t last_rom[8];
static int last_discrepancy;
static int last_device;


int ow_read_rom(OwRomId *id)
{
    // Check whether the pointer is valid.
    if (id == 0)
    {
        return OW_ERR_INVALID_ARG;
    }

    // Reset the bus and check for a sensor.
    if (!ow_reset())
    {
        return OW_ERR_NO_PRESENCE;
    }

    // Send the Read ROM command.
    ow_write_byte(0x33);

    // Read all 8 bytes of the ROM ID.
    for (int i = 0; i < 8; i++)
    {
        id->b[i] = ow_read_byte();
    }

    // Check the CRC of all 8 bytes.
    if (!crc8_check(id->b, 8))
    {
        return OW_ERR_CRC;
    }

    return OW_OK;
}

int ow_match_rom(const OwRomId *id)
{
    if (id == 0)
    {
        return OW_ERR_INVALID_ARG;
    }

    if (!ow_reset())
    {
        return OW_ERR_NO_PRESENCE;
    }

    // Tell the sensor that we want to address it.
    ow_write_byte(0x55);

    // Send its complete 64-bit Registration ROM.
    for (int i = 0; i < 8; i++)
    {
        ow_write_byte(id->b[i]);
    }

    return OW_OK;
}

int ow_skip_rom(void)
{
    if (!ow_reset())
    {
        return OW_ERR_NO_PRESENCE;
    }

    // Address all sensors simultaneously.
    ow_write_byte(0xCC);

    return OW_OK;
}


void ow_search_reset(void)
{
    for (int i = 0; i < 8; i++)
    {
        last_rom[i] = 0;
    }

    last_discrepancy = 0;
    last_device = 0;
}

int ow_search_rom(OwRomId *id)
{
    uint8_t new_rom[8] = {0};

    int last_zero = 0;
    int bit_number = 1;

    if (id == 0)
    {
        return OW_ERR_INVALID_ARG;
    }

    /* The previous search already found the final sensor. */
    if (last_device)
    {
        return OW_ERR_SEARCH_DONE;
    }

    /* Start communication with all sensors. */
    if (!ow_reset())
    {
        ow_search_reset();
        return OW_ERR_NO_PRESENCE;
    }

    /* Send Search ROM command. */
    ow_write_byte(0xF0);

    /* Search through all 64 ROM bits. */
    for (int byte_index = 0; byte_index < 8; byte_index++)
    {
        for (int bit_index = 0; bit_index < 8; bit_index++)
        {
            uint8_t bit = ow_read_bit();
            uint8_t complement = ow_read_bit();
            uint8_t direction;

            /* No devices are responding. */
            if (bit == 1 && complement == 1)
            {
                ow_search_reset();
                return OW_ERR_NO_PRESENCE;
            }

            /* All remaining sensors have the same bit. */
            if (bit != complement)
            {
                direction = bit;
            }
            else
            {
                /* Sensors disagree: choose a search branch. */
                if (bit_number < last_discrepancy)
                {
                    direction =
                        (last_rom[byte_index] >> bit_index) & 0x01;
                }
                else
                {
                    direction = (bit_number == last_discrepancy);
                }

                /* Remember the last branch where we chose zero. */
                if (direction == 0)
                {
                    last_zero = bit_number;
                }
            }

            /* Store the selected bit in the new ROM ID. */
            if (direction != 0)
            {
                new_rom[byte_index] |= (uint8_t)(1U << bit_index);
            }

            /* Tell the sensors which branch to follow. */
            ow_write_bit(direction);

            bit_number++;
        }
    }

    /* Check whether the discovered ROM ID is valid. */
    if (!crc8_check(new_rom, 8))
    {
        ow_search_reset();
        return OW_ERR_CRC;
    }

    /* Save the result for the next search pass. */
    for (int i = 0; i < 8; i++)
    {
        last_rom[i] = new_rom[i];
        id->b[i] = new_rom[i];
    }

    last_discrepancy = last_zero;

    /* No more branches means this was the final sensor. */
    if (last_discrepancy == 0)
    {
        last_device = 1;
    }

    return OW_OK;
}

// EOF
