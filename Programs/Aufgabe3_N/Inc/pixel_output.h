/**
 ******************************************************************************
 * @file    pixel_output.h
 * @author  Tim Behrens, Nishan Khatiwada
 * @brief   Aufgabe 3
 * @date    November 2026
 ******************************************************************************
 */

#ifndef PIXEL_OUTPUT_H
#define PIXEL_OUTPUT_H

#include "BMP_types.h"

/**
 * @brief  Draws one pixel on the LCD (subtask a, uses GUI_drawPoint).
 * @param  x         screen column, 0..LCD_W-1
 * @param  y_screen  screen row, 0..LCD_H-1 (0 = top)
 * @param  color     pixel color as 24 bit B, G, R
 */
void out_pixel(int x, int y_screen, RGBTRIPLE color); //NOLINT

/**
 * @brief  Converts a 24 bit color to the 16 bit LCD format (RGB565).
 */
uint16_t rgb_to_565(RGBTRIPLE color);

#endif //PIXEL_OUTPUT_H

//EOF