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
#define OW_ERR_SEARCH_DONE -4

void ow_search_reset(void);

int ow_search_rom(OwRomId *id);

int ow_read_rom(OwRomId *id);

int ow_match_rom(const OwRomId *id);

int ow_skip_rom(void);


#endif // OW_ROM_H

// EOF
