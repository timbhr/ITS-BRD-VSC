/**
 ******************************************************************************
 * @file    ow_rom.h
 * @author  Tim Behrens, Nishan Khatiwada
 * @brief   Aufgabe 4
 *          1-Wire-Netzwerkschicht: ROM-Befehle zum Adressieren
 *          der Sensoren (Read ROM, Match ROM, Skip ROM, Search ROM)
 * @date    Dezember 2026
 ******************************************************************************
 */

#ifndef OW_ROM_H
#define OW_ROM_H

#include <stdint.h>

typedef struct
{
    uint8_t b[8];
} OwRomId;

#define OW_OK               0
#define OW_ERR_NO_PRESENCE -1
#define OW_ERR_CRC         -2
#define OW_ERR_INVALID_ARG -3

int ow_read_rom(OwRomId *id);

#endif // OW_ROM_H

// EOF
