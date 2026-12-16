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

/**
 * @brief 64 bit Registration ROM of a sensor.
 *
 * b[0] = family code, b[1..6] = serial number, b[7] = CRC.
 */
typedef struct
{
    uint8_t b[8];
} OwRomId;

/* Error codes of the 1-Wire modules */
#define OW_OK               0  /* success                                */
#define OW_ERR_NO_PRESENCE -1  /* no presence pulse / no sensor answers  */
#define OW_ERR_CRC         -2  /* CRC of the ROM ID does not match       */
#define OW_ERR_INVALID_ARG -3  /* NULL pointer passed                    */
#define OW_ERR_SEARCH_DONE -4  /* search finished, no further sensor     */

/**
 * @brief Reset the state of the ROM search, so that the next call of
 * ow_search_rom() starts with the first sensor again.
 */
void ow_search_reset(void);

/**
 * @brief Find the next sensor on the bus (Search ROM, 0xF0).
 *
 * Call ow_search_reset() first, then repeatedly until OW_ERR_SEARCH_DONE.
 *
 * @param id Output: ROM ID of the sensor found
 *
 * @retval OW_OK              Next sensor found
 * @retval OW_ERR_SEARCH_DONE All sensors have been found before
 * @retval OW_ERR_NO_PRESENCE No sensor answers
 * @retval OW_ERR_CRC         CRC of the found ROM ID is wrong
 * @retval OW_ERR_INVALID_ARG id is NULL
 */
int ow_search_rom(OwRomId *id);

/**
 * @brief Find all sensors on the bus (complete Search ROM run).
 *
 * Resets the search state and calls ow_search_rom() until all sensors
 * have been found or the array is full.
 *
 * @param ids       Output: array for the ROM IDs found
 * @param max_count Size of the array
 *
 * @return Number of sensors found (0 = no sensor connected), or
 * @retval OW_ERR_CRC         CRC of a found ROM ID is wrong
 * @retval OW_ERR_INVALID_ARG ids is NULL or max_count < 1
 */
int ow_search_all(OwRomId ids[], int max_count);

/**
 * @brief Read the ROM ID with Read ROM (0x33). Only valid if exactly one
 * sensor is connected.
 *
 * @param id Output: ROM ID of the sensor
 *
 * @retval OW_OK              Success
 * @retval OW_ERR_NO_PRESENCE No sensor answers
 * @retval OW_ERR_CRC         CRC of the ROM ID is wrong
 * @retval OW_ERR_INVALID_ARG id is NULL
 */
int ow_read_rom(OwRomId *id);

/**
 * @brief Reset and address one sensor with Match ROM (0x55).
 *
 * @param id ROM ID of the sensor
 *
 * @retval OW_OK              Sensor addressed, next command may follow
 * @retval OW_ERR_NO_PRESENCE No sensor answers
 * @retval OW_ERR_INVALID_ARG id is NULL
 */
int ow_match_rom(const OwRomId *id);

/**
 * @brief Reset and address all sensors with Skip ROM (0xCC).
 *
 * @retval OW_OK              Sensors addressed, next command may follow
 * @retval OW_ERR_NO_PRESENCE No sensor answers
 */
int ow_skip_rom(void);


#endif // OW_ROM_H

// EOF
