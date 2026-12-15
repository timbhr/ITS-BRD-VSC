/**
 ******************************************************************************
 * @file    onewire.c
 * @author  Tim Behrens, Nishan Khatiwada
 * @brief   Aufgabe 4
 *          1-Wire-Busschicht: Reset mit Presence-Erkennung,
 *          Senden und Empfangen von Bits und Bytes mit dem
 *          geforderten Timing, starker Pull-up fuer die Messzeit
 * @date    Dezember 2026
 ******************************************************************************
 */


#include "onewire.h"
#include "ow_gpio.h"
#include "timekeeping.h"

void ow_init(void)
{
    ow_gpio_init();
}

bool ow_reset(void)
{
    // Reset pulse: master pulls the bus LOW.
    ow_pull_low();
    time_delay_us(480);

    // Release the bus and wait for the sensor's presence pulse.
    ow_release();
    time_delay_us(70);

    // A sensor pulls the bus LOW to indicate its presence.
    bool presence = (ow_read_pin() == 0);

    // Wait until the reset sequence is complete.
    time_delay_us(410);

    return presence;
}

void ow_write_bit(uint8_t bit)
{
    ow_pull_low();

    if (bit != 0)
    {
        // Write 1: short LOW pulse.
        time_delay_us(6);
        ow_release();
        time_delay_us(64);
    }
    else
    {
        // Write 0: long LOW pulse.
        time_delay_us(60);
        ow_release();
        time_delay_us(10);
    }
}

uint8_t ow_read_bit(void)
{
    uint8_t bit;

    // Start the read time slot.
    ow_pull_low();
    time_delay_us(6);

    // Release the bus so the sensor can transmit.
    ow_release();
    time_delay_us(9);

    // Sample the bus.
    bit = (uint8_t)ow_read_pin();

    // Complete the time slot.
    time_delay_us(55);

    return bit;
}

void ow_write_byte(uint8_t byte)
{
    for (int i = 0; i < 8; i++)
    {
        // 1-Wire sends the least significant bit first.
        ow_write_bit(byte & 0x01);

        // Move the next bit into the least significant position.
        byte >>= 1;
    }
}

uint8_t ow_read_byte(void)
{
    uint8_t byte = 0;

    for (int i = 0; i < 8; i++)
    {
        // Read the next bit.
        if (ow_read_bit() != 0)
        {
            // Place it in the correct bit position.
            byte |= (1 << i);
        }
    }

    return byte;
}

// EOF
