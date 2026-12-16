/**
 ******************************************************************************
 * @file    onewire.h
 * @author  Tim Behrens, Nishan Khatiwada
 * @brief   Aufgabe 4
 *          1-Wire-Busschicht: Reset mit Presence-Erkennung,
 *          Senden und Empfangen von Bits und Bytes mit dem
 *          geforderten Timing, starker Pull-up fuer die Messzeit
 * @date    Dezember 2026
 ******************************************************************************
 */

#ifndef ONEWIRE_H
#define ONEWIRE_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Initialize the bus hardware (calls ow_gpio_init()).
 *
 * @note time_init() must have been called before.
 */
void ow_init(void);

/**
 * @brief Send a reset pulse (480 us LOW) and check for a presence pulse.
 *
 * @return true if at least one sensor answered, false otherwise
 */
bool ow_reset(void);

/**
 * @brief Send one bit in a write time slot.
 *
 * @param bit 0 = long LOW pulse (60 us), any other value = short pulse
 */
void ow_write_bit(uint8_t bit);

/**
 * @brief Read one bit in a read time slot.
 *
 * @return Bit sent by the sensor (0 or 1)
 */
uint8_t ow_read_bit(void);

/**
 * @brief Send one byte, least significant bit first.
 *
 * @param byte Byte to send
 */
void ow_write_byte(uint8_t byte);

/**
 * @brief Read one byte, least significant bit first.
 *
 * @return Received byte
 */
uint8_t ow_read_byte(void);

#endif // ONEWIRE_H

// EOF
