/**
 ******************************************************************************
 * @file    output.h
 * @author  Tim Behrens, Nishan Khatiwada
 * @brief   Aufgabe 4
 *          Ausgabe auf dem LCD: ROM-IDs, Temperaturen und
 *          Fehlermeldungen
 * @date    Dezember 2026
 ******************************************************************************
 */

#ifndef OUTPUT_H
#define OUTPUT_H

#include "ow_rom.h"

/**
 * @brief Initialize the LCD output (font size) and clear the display.
 */
void out_init(void);

/**
 * @brief Clear the whole display (background color of the text output).
 *
 * Called when the number of sensors changes or after an error, so that
 * no old lines remain on the display.
 */
void out_clear(void);

/**
 * @brief Show a ROM ID as hex bytes in two lines.
 *
 * @param row First LCD line to use (uses row and row + 1)
 * @param id  ROM ID to show
 */
void out_print_rom(int row, const OwRomId *id);

/**
 * @brief Show the ROM ID and the temperature of one sensor.
 *
 * @param row  First LCD line to use (uses row .. row + 2)
 * @param id   ROM ID of the sensor
 * @param temp Temperature in degree Celsius
 */
void out_print_temp(int row, const OwRomId *id, double temp);

/**
 * @brief Show an error message in a separate line below the sensors.
 *
 * @param msg Error text
 */
void out_error(const char *msg);

#endif // OUTPUT_H

// EOF
