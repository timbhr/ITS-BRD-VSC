/**
 ******************************************************************************
 * @file    main.c
 * @author  Tim Behrens, Nishan Khatiwada
 * @brief   Aufgabe 4
 *          Main Funktion
 * @date    Dezember 2026
 ******************************************************************************
 */


#include "init.h"
#include "timekeeping.h"

#include "onewire.h"
#include "ow_rom.h"
#include "ds18x20.h"
#include "output.h"

#define MAX_SENSORS 4

int main(void)
{
    /* Initialize the board. */
    initITSboard();
    initLCDTouch();

    /* Initialize timer and OneWire communication. */
    time_init();
    ow_init();

    /* Initialize LCD output. */
    out_init();

    OwRomId sensors[MAX_SENSORS];
    int sensor_count = 0;

    /* Discover all connected sensors. */
    ow_search_reset();

    while (sensor_count < MAX_SENSORS)
    {
        int result = ow_search_rom(&sensors[sensor_count]);

        if (result == OW_OK)
        {
            sensor_count++;
        }
        else if (result == OW_ERR_SEARCH_DONE)
        {
            break;
        }
        else if (result == OW_ERR_NO_PRESENCE)
        {
            break;
        }
        else if (result == OW_ERR_CRC)
        {
            out_error("Search CRC failed");
            break;
        }
        else
        {
            out_error("Search error");
            break;
        }
    }

    /* Main measurement loop. */
    while (1)
    {
        if (sensor_count == 0)
        {
            out_error("No sensors found");

            /* Try discovering sensors again after one second. */
            time_delay_ms(1000);

            ow_search_reset();
            sensor_count = 0;

            while (sensor_count < MAX_SENSORS)
            {
                int result = ow_search_rom(&sensors[sensor_count]);

                if (result == OW_OK)
                {
                    sensor_count++;
                }
                else
                {
                    break;
                }
            }

            continue;
        }

        /* Start conversion on all sensors. */
        int result = ds_start_conversion_all();

        if (result != OW_OK)
        {
            out_error("Conversion failed");
            time_delay_ms(1000);
            continue;
        }

        /* Read and display every sensor. */
        for (int i = 0; i < sensor_count; i++)
        {
            double temperature;

            result = ds_read_temp(&sensors[i], &temperature);

            if (result == OW_OK)
            {
                out_print_temp(i * 3, &sensors[i], temperature);
            }
            else if (result == DS_ERR_CRC)
            {
                out_error("Temperature CRC failed");
            }
            else
            {
                out_error("Temperature read failed");
            }
        }

        /* Wait before starting the next measurement cycle. */
        time_delay_ms(1000);
    }
}
