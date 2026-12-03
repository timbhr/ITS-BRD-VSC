/**
 ******************************************************************************
 * @file    line_buffer.h
 * @author  Tim Behrens, Nishan Khatiwada
 * @brief   Aufgabe 3
 *          Buffer for one decoded image line
 * @date    November 2026
 ******************************************************************************
 */

#ifndef LINE_BUFFER_H
#define LINE_BUFFER_H

#include "BMP_types.h"

/**
 * @brief Initialize the line buffer for a new picture and clear it.
 *
 * @param w Width of the picture in pixels (at most MAX_IMG_WIDTH)
 */
void line_init(int w); // NOLINT (readability-identifier-length)

/**
 * @brief Set all pixels of the line to the background color.
 */
void line_clear(void);

/**
 * @brief Set one pixel of the current line.
 *
 * @param x Column in the picture (0 = left)
 * @param color Color of the pixel
 *
 * @retval EOK Success
 * @retval LINE_BUF_ERR x is outside the line
 */
int line_set_pixel(int x, RGBTRIPLE color); // NOLINT (readability-identifier-length)

/**
 * @brief Pass the finished line on to the scaling (scale_add_line()) and
 * clear the buffer afterwards.
 *
 * @param y Row in the picture in file order (0 = bottom row)
 *
 * @retval EOK Success
 * @retval LINE_BUF_ERR Line could not be processed
 */
int line_finish(int y); // NOLINT (readability-identifier-length)

#endif // LINE_BUFFER_H

// EOF
