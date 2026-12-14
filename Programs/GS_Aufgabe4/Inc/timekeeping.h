/**
 ******************************************************************************
 * @file    timekeeping.h
 * @author  Tim Behrens, Nishan Khatiwada
 * @brief   Aufgabe 4
 *          Zeitmessung und Wartefunktionen auf Basis von TIM2
 *          (timer.h der ITS-Board-Bibliothek, TICKS_PER_US Ticks pro µs)
 * @date    Dezember 2026
 ******************************************************************************
 */

#ifndef TIMEKEEPING_H
#define TIMEKEEPING_H

#include <stdint.h>

/**
 * @brief Initialize TIM2 and reset the total time to 0.
 */
void time_init(void);

/**
 * @brief Add the ticks elapsed since the last call to the total time.
 *
 * @note Must be called at least once in ~47 s (2^32 ticks), otherwise the
 * 32 bit timer overflows more than once and the total time is incorrect.
 * time_now() calls this function itself.
 */
void time_update(void);

/**
 * @brief Get the current total time since time_init().
 *
 * @return Current time in timer ticks (TICKS_PER_US ticks = 1 µs)
 */
uint64_t time_now(void);

/**
 * @brief Busy wait for the given number of microseconds.
 *
 * @param micros Time to wait in µs, at most ~47 000 000 (one timer period)
 */
void time_delay_us(uint32_t micros);

/**
 * @brief Busy wait for the given number of milliseconds.
 *
 * @param millis Time to wait in ms
 */
void time_delay_ms(uint32_t millis);

#endif // TIMEKEEPING_H

// EOF
