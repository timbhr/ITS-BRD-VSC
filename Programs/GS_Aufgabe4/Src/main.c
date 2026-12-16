/**
 ******************************************************************************
 * @file    main.c
 * @author  Tim Behrens, Nishan Khatiwada
 * @brief   Aufgabe 4
 *          Hauptprogramm: sucht zyklisch alle Sensoren am 1-Wire-Bus,
 *          startet die Temperaturmessung und zeigt die Werte an
 * @date    Dezember 2026
 ******************************************************************************
 */


#include <stdbool.h>

#include "init.h"
#include "timekeeping.h"

#include "onewire.h"
#include "ow_rom.h"
#include "ds18x20.h"
#include "output.h"

#define MAX_SENSORS      4     /* maximum number of sensors on the bus   */
#define LINES_PER_SENSOR 3     /* LCD lines per sensor (ROM ID 2, temp 1) */
#define CYCLE_DELAY_MS   1000U /* pause between two measurement cycles   */

/**
 * @brief Measure the temperature of all given sensors and show the results.
 *
 * Starts one conversion on all sensors at once, then reads every sensor
 * by its ROM ID.
 *
 * @param sensors ROM IDs of the sensors
 * @param count   Number of sensors in the array
 *
 * @return true if all sensors were read, false if an error was shown
 */
static bool measure_and_show(const OwRomId sensors[], int count)
{
    bool all_ok = true;

    /* Start conversion on all sensors (takes 750 ms). */
    if (ds_start_conversion_all() != OW_OK)
    {
        out_error("Conversion failed");
        return false;
    }

    /* Read and display every sensor. */
    for (int i = 0; i < count; i++)
    {
        double temperature = 0.0;
        int result = ds_read_temp(&sensors[i], &temperature);

        if (result == OW_OK)
        {
            out_print_temp(i * LINES_PER_SENSOR, &sensors[i], temperature);
        }
        else if (result == DS_ERR_CRC)
        {
            out_error("Temperature CRC failed");
            all_ok = false;
        }
        else
        {
            out_error("Temperature read failed");
            all_ok = false;
        }
    }

    return all_ok;
}

int main(void)
{
    OwRomId sensors[MAX_SENSORS];
    int last_count = 0;        /* number of sensors in the last cycle   */
    bool error_shown = false;  /* an error message is on the display    */

    /* Initialize the board. */
    initITSboard();
    initLCDTouch();

    /* Initialize timer and OneWire communication. */
    time_init();
    ow_init();

    /* Initialize LCD output. */
    out_init();

    while (1)
    {
        /* Search the bus in every cycle, so that sensors can be added or
           removed while the program is running. */
        int sensor_count = ow_search_all(sensors, MAX_SENSORS);

        /* Clear the display if sensors were added or removed (old lines of
           a removed sensor) or if an old error message is still shown. */
        if (sensor_count != last_count || error_shown)
        {
            out_clear();
            last_count = sensor_count;
        }

        if (sensor_count < 0)
        {
            out_error("Search CRC failed");
            error_shown = true;
        }
        else if (sensor_count == 0)
        {
            out_error("No sensors found");
            error_shown = true;
        }
        else
        {
            error_shown = !measure_and_show(sensors, sensor_count);
        }

        /* Wait before starting the next measurement cycle. */
        time_delay_ms(CYCLE_DELAY_MS);
    }
}

// EOF
