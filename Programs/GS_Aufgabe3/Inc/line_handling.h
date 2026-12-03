/**
 ******************************************************************************
 * @file    lineHandling.h
 * @author  Tim Behrens, Nishan Khatiwada
 * @brief   Aufgabe 3
 *          Scaling of image lines to the display size (box algorithm)
 * @date    November 2026
 ******************************************************************************
 */

#ifndef LINE_HANDLING_H
#define LINE_HANDLING_H

#include "BMP_types.h"

/**
 * @brief Prepare the scaling for a new picture: calculates the scale factor
 * and the box size and resets the internal buffers. Pictures that fit on the
 * display are not scaled.
 *
 * @param w Width of the picture in pixels
 * @param h Height of the picture in pixels
 *
 * @retval EOK Success
 * @retval IMG_SIZE_ERR Picture larger than MAX_IMG_WIDTH x MAX_IMG_HEIGHT
 */
int scale_init(int w, int h); // NOLINT (readability-identifier-length)

/**
 * @brief Add one image line. The line is stored until all lines of a box are
 * available. Then the average color of each box is calculated and the
 * resulting display line is written with LCDbufferedOutput.
 *
 * @param y Row in the picture in file order (0 = bottom row)
 * @param line Pixels of the line (width as set in scale_init())
 *
 * @retval EOK Success
 * @retval LINE_BUF_ERR y is outside the picture or not in file order
 */
int scale_add_line(int y, const RGBTRIPLE *line); // NOLINT (readability-identifier-length)

#endif // LINE_HANDLING_H

// EOF
