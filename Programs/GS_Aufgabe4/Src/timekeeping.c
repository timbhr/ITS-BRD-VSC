/**
 ******************************************************************************
 * @file    timekeeping.c
 * @author  Tim Behrens, Nishan Khatiwada
 * @brief   Aufgabe 4
 *          Zeitmessung und Wartefunktionen auf Basis von TIM2
 * @date    Dezember 2026
 ******************************************************************************
 */

#include "timekeeping.h"
#include "timer.h"

#define US_PER_MS 1000U /* Mikrosekunden pro Millisekunde */

static uint32_t last_ticks;  /* Zaehlerstand beim letzten time_update() */
static uint64_t total_ticks; /* Ticks seit time_init()                   */

void time_init(void) {
   initTimer();
   last_ticks = getTimeStamp();
   total_ticks = 0;
}

void time_update(void) {
   uint32_t current = getTimeStamp();
   uint32_t diff = current - last_ticks; /* unsigned: korrekt auch bei Ueberlauf */

   total_ticks += diff;
   last_ticks = current;
}

uint64_t time_now(void) {
   time_update();
   return total_ticks;
}

void time_delay_us(uint32_t micros) {
   uint32_t start = getTimeStamp();
   uint32_t ticks = micros * TICKS_PER_US;

   /* Differenz statt Endzeitpunkt vergleichen, damit ein Ueberlauf des
      32-Bit-Zaehlers waehrend des Wartens nicht stoert */
   while ((uint32_t)(getTimeStamp() - start) < ticks) {
      /* aktiv warten */
   }
}

void time_delay_ms(uint32_t millis) {
   /* in 1-ms-Schritten, damit millis * US_PER_MS * TICKS_PER_US nicht
      ueberlaeuft */
   for (uint32_t i = 0; i < millis; i++) {
      time_delay_us(US_PER_MS);
   }
}

// EOF
