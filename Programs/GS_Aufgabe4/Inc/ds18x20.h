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

#define DS18B20_FAMILY 0x28 /* Family Code DS18B20 (12 Bit, 1/16 Grad C) */
#define DS18S20_FAMILY 0x10 /* Family Code DS18S20 (9 Bit, 1/2 Grad C)   */

/* Error codes of this module (OW_OK = success, see ow_rom.h) */
#define DS_ERR_INVALID_ARG        -10 /* NULL pointer passed                */
#define DS_ERR_CRC                -11 /* scratchpad CRC does not match      */
#define DS_ERR_UNKNOWN_FAMILY     -12 /* ROM ID is no DS18B20 / DS18S20     */
#define DS_ERR_INVALID_SCRATCHPAD -13 /* DS18S20 count values not plausible */

/**
 * @brief Start a temperature conversion on all sensors at once.
 *
 * Sends Skip ROM and Convert T (0x44), then powers the sensors through
 * the strong pull-up for 750 ms (maximum conversion time at 12 bit).
 *
 * @retval OW_OK              Conversion finished
 * @retval OW_ERR_NO_PRESENCE No sensor answered the reset
 */
int ds_start_conversion_all(void);

/**
 * @brief Read the scratchpad of one sensor and convert it to degree Celsius.
 *
 * Addresses the sensor with Match ROM, sends Read Scratchpad (0xBE),
 * reads 9 bytes, checks the CRC and selects the conversion formula
 * by the family code in id->b[0].
 *
 * @param id   ROM ID of the sensor
 * @param temp Output: temperature in degree Celsius
 *
 * @retval OW_OK                     Success, *temp is valid
 * @retval OW_ERR_NO_PRESENCE        No sensor answered the reset
 * @retval DS_ERR_INVALID_ARG        id or temp is NULL
 * @retval DS_ERR_CRC                CRC of the scratchpad is wrong
 * @retval DS_ERR_UNKNOWN_FAMILY     Unsupported family code
 * @retval DS_ERR_INVALID_SCRATCHPAD DS18S20 count values not plausible
 */
int ds_read_temp(const OwRomId *id, double *temp);

#endif // DS18X20_H

// EOF
