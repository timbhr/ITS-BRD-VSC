/**
 ******************************************************************************
 * @file    LCD_buffered_output.h
 * @author  Tim Behrens, Nishan Khatiwada
 * @brief   Aufgabe 3
 *          Buffered line by line output to the LCD
 * @date    November 2026
 ******************************************************************************
 */

#ifndef LCD_BUFFERED_OUTPUT_H
#define LCD_BUFFERED_OUTPUT_H

#include "BMP_types.h"

/**
 * @brief Convert a pixel to RGB565 and store it in the display line buffer.
 * Pixels outside the display (x >= LCD_W) are ignored.
 *
 * @param x Column on the display (0 = left)
 * @param color Color of the pixel
 */
void out_set_pixel(int x, RGBTRIPLE color); // NOLINT (readability-identifier-length)

/**
 * @brief Write the buffered line to the LCD with GUI_WriteLine() and clear
 * the buffer afterwards. Rows outside the display are ignored.
 *
 * @param y Row on the display (0 = top)
 *
 * @retval EOK Success
 */
int out_flush_line(int y); // NOLINT (readability-identifier-length)

#endif // LCD_BUFFERED_OUTPUT_H

// EOF
