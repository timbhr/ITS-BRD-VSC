/**
 ******************************************************************************
 * @file    ds18x20.h
 * @author  Tim Behrens, Nishan Khatiwada
 * @brief   Aufgabe 4
 *          Ansteuerung der Temperatursensoren DS18B20 (Family Code
 *          0x28) und DS18S20 (Family Code 0x10): Messung starten,
 *          Scratchpad lesen, Umrechnung in Grad Celsius
 * @date    Dezember 2026
 ******************************************************************************
 */


#ifndef DS18X20_H
#define DS18X20_H

#include "ow_rom.h"

#define DS18B20_FAMILY 0x28
#define DS18S20_FAMILY 0x10

#define DS_ERR_INVALID_ARG       -10
#define DS_ERR_CRC               -11
#define DS_ERR_UNKNOWN_FAMILY    -12
#define DS_ERR_INVALID_SCRATCHPAD -13

int ds_start_conversion_all(void);
int ds_read_temp(const OwRomId *id, double *temp);

#endif

#endif // DS18X20_H

// EOF
