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
#include "stm32f4xx_hal.h" /* __get_PRIMASK, __disable_irq, __set_PRIMASK */

/**
 * @brief Lock interrupts for a timing critical time slot.
 *
 * An interrupt (e.g. SysTick of the HAL every 1 ms) inside a time slot
 * would stretch the LOW pulse, e.g. a written 1 would be read as 0.
 *
 * @return Previous interrupt state, to be passed to irq_unlock()
 */
static uint32_t irq_lock(void)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    return primask;
}

/**
 * @brief Restore the interrupt state saved by irq_lock().
 *
 * @param primask Value returned by irq_lock()
 */
static void irq_unlock(uint32_t primask)
{
    __set_PRIMASK(primask);
}

void ow_init(void)
{
    ow_gpio_init();
}

bool ow_reset(void)
{
    /* ~960 us without interrupts: less than one SysTick period (1 ms),
       so no tick of the HAL is lost */
    uint32_t primask = irq_lock();

    // Reset pulse: master pulls the bus LOW.
    ow_pull_low();
    time_delay_us(480); // NOLINT(readability-magic-numbers): reset pulse >= 480 us (data sheet)

    // Release the bus and wait for the sensor's presence pulse.
    ow_release();
    time_delay_us(70); // NOLINT(readability-magic-numbers): presence pulse is sampled 70 us after release

    // A sensor pulls the bus LOW to indicate its presence.
    bool presence = (ow_read_pin() == 0);

    // Wait until the reset sequence is complete.
    time_delay_us(410); // NOLINT(readability-magic-numbers): rest of the 480 us presence phase + recovery

    irq_unlock(primask);

    return presence;
}

void ow_write_bit(uint8_t bit)
{
    uint32_t primask = irq_lock();

    ow_pull_low();

    if (bit != 0)
    {
        // Write 1: short LOW pulse.
        time_delay_us(6);  // NOLINT(readability-magic-numbers): LOW time write 1 (1..15 us)
        ow_release();
        time_delay_us(64); // NOLINT(readability-magic-numbers): rest of the 60 us slot + recovery
    }
    else
    {
        // Write 0: long LOW pulse.
        time_delay_us(60); // NOLINT(readability-magic-numbers): LOW time write 0 (60..120 us)
        ow_release();
        time_delay_us(10); // NOLINT(readability-magic-numbers): recovery time between slots
    }

    irq_unlock(primask);
}

uint8_t ow_read_bit(void)
{
    uint8_t bit;
    uint32_t primask = irq_lock();

    // Start the read time slot (LOW pulse of at least 1 us).
    ow_pull_low();
    time_delay_us(3); // NOLINT(readability-magic-numbers): short start pulse, leaves time for sampling

    // Release the bus so the sensor can transmit.
    ow_release();
    time_delay_us(7); // NOLINT(readability-magic-numbers): sample ~10 us after slot start, data valid < 15 us

    // Sample the bus.
    bit = (uint8_t)ow_read_pin();

    // Complete the time slot.
    time_delay_us(55); // NOLINT(readability-magic-numbers): rest of the 60 us slot + recovery

    irq_unlock(primask);

    return bit;
}

void ow_write_byte(uint8_t byte)
{
    for (int i = 0; i < 8; i++) // NOLINT(readability-magic-numbers): 8 bits per byte
    {
        // 1-Wire sends the least significant bit first.
        ow_write_bit((uint8_t)(byte & 0x01U));

        // Move the next bit into the least significant position.
        byte = (uint8_t)(byte >> 1U);
    }
}

uint8_t ow_read_byte(void)
{
    uint8_t byte = 0;

    for (unsigned int i = 0; i < 8U; i++) // NOLINT(readability-magic-numbers): 8 bits per byte
    {
        // Read the next bit.
        if (ow_read_bit() != 0)
        {
            // Place it in the correct bit position (LSB first).
            byte = (uint8_t)(byte | (1U << i));
        }
    }

    return byte;
}

// EOF
