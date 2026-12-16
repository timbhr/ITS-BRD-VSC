/**
 ******************************************************************************
 * @file    output.c
 * @author  Tim Behrens, Nishan Khatiwada
 * @brief   Aufgabe 4
 *          Ausgabe auf dem LCD: ROM-IDs, Temperaturen und
 *          Fehlermeldungen
 * @date    Dezember 2026
 ******************************************************************************
 */


#include "output.h"
#include "lcd.h"
#include "LCD_GUI.h" /* GUI_clear, LCD_BACKGROUND */

#include <stdio.h>

#define FONT_SIZE  16 /* font height in pixels (lcdSetFont)              */
#define LINE_LEN   40 /* buffer size for one LCD line incl. '\0'         */
#define ERROR_ROW  15 /* error line below the sensors (4 sensors * 3)     */

void out_init(void)
{
    // Select the font size.
    lcdSetFont(FONT_SIZE);
    out_clear();
}

void out_clear(void)
{
    // Fill the whole display with the background color of the text output.
    GUI_clear(LCD_BACKGROUND);
}

void out_print_rom(int row, const OwRomId *id) // NOLINT(readability-identifier-length): 'id' is the common name for the ROM ID
{
    char line[LINE_LEN];

    if (id == 0)
    {
        return;
    }

    // Display the first four ROM bytes (family code + serial number).
    snprintf(line, sizeof(line), "%02X %02X %02X %02X", // NOLINT(clang-analyzer-security.insecureAPI.DeprecatedOrUnsafeBufferHandling): snprintf is bounded by sizeof(line), snprintf_s is not available
             id->b[0], id->b[1], id->b[2], id->b[3]);

    lcdGotoXY(0, row);
    lcdPrintReplS(line);

    // Display the remaining four ROM bytes (serial number + CRC).
    snprintf(line, sizeof(line), "%02X %02X %02X %02X", // NOLINT(clang-analyzer-security.insecureAPI.DeprecatedOrUnsafeBufferHandling): snprintf is bounded by sizeof(line), snprintf_s is not available
             id->b[4], id->b[5], id->b[6], id->b[7]); // NOLINT(readability-magic-numbers): indices of the ROM bytes

    lcdGotoXY(0, row + 1);
    lcdPrintReplS(line);
}

void out_print_temp(int row, const OwRomId *id, double temp) // NOLINT(readability-identifier-length): 'id' is the common name for the ROM ID
{
    char line[LINE_LEN];

    if (id == 0)
    {
        return;
    }

    // ROM ID in the first two lines.
    out_print_rom(row, id);

    // Temperature with fixed width, so that a shorter value completely
    // overwrites a longer one (lcdPrintReplS only replaces written chars).
    snprintf(line, sizeof(line), "Temp: %7.2f C", temp); // NOLINT(clang-analyzer-security.insecureAPI.DeprecatedOrUnsafeBufferHandling): snprintf is bounded by sizeof(line), snprintf_s is not available

    lcdGotoXY(0, row + 2);
    lcdPrintReplS(line);
}

void out_error(const char *msg)
{
    char line[LINE_LEN];

    if (msg == 0)
    {
        return;
    }

    snprintf(line, sizeof(line), "Error: %s", msg); // NOLINT(clang-analyzer-security.insecureAPI.DeprecatedOrUnsafeBufferHandling): snprintf is bounded by sizeof(line), snprintf_s is not available

    // Separate line below the sensors, so no sensor value is overwritten.
    lcdGotoXY(0, ERROR_ROW);
    lcdPrintReplS(line);
}

// EOF
