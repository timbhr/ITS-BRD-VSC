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

void out_init(void);

void out_print_rom(int row, const OwRomId *id);

void out_print_temp(int row, const OwRomId *id, double temp);

void out_error(const char *msg);

#endif // OUTPUT_H

// EOF
