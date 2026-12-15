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

#include <stdio.h>

void out_init(void)
{
    // Select the font size.
    lcdSetFont(16);
}

void out_print_rom(int row, const OwRomId *id)
{
    char line[32];

    if (id == 0)
    {
        return;
    }

    // Display the first four ROM bytes.
    snprintf(line, sizeof(line),
             "%02X %02X %02X %02X",
             id->b[0], id->b[1], id->b[2], id->b[3]);

    lcdGotoXY(0, row);
    lcdPrintReplS(line);

    // Display the remaining four ROM bytes.
    snprintf(line, sizeof(line),
             "%02X %02X %02X %02X",
             id->b[4], id->b[5], id->b[6], id->b[7]);

    lcdGotoXY(0, row + 1);
    lcdPrintReplS(line);
}

void out_error(const char *msg)
{
    char line[64];

    if (msg == 0)
    {
        return;
    }

    snprintf(line, sizeof(line), "Error: %s", msg);

    lcdGotoXY(0, 0);
    lcdPrintReplS(line);
}


void out_print_temp(int row, const OwRomId *id, double temp)
{
    char line[32];

    if (id == 0)
    {
        return;
    }

    /* Display the first four ROM bytes. */
    snprintf(line, sizeof(line),
             "%02X %02X %02X %02X",
             id->b[0], id->b[1], id->b[2], id->b[3]);

    lcdGotoXY(0, row);
    lcdPrintReplS(line);

    /* Display the remaining four ROM bytes. */
    snprintf(line, sizeof(line),
             "%02X %02X %02X %02X",
             id->b[4], id->b[5], id->b[6], id->b[7]);

    lcdGotoXY(0, row + 1);
    lcdPrintReplS(line);

    /* Display the temperature. */
    snprintf(line, sizeof(line), "Temp: %.2f C", temp);

    lcdGotoXY(0, row + 2);
    lcdPrintReplS(line);
}


// EOF
