/**
 ******************************************************************************
 * @file    colorTable.h
 * @author  Tim Behrens, Nishan Khatiwada
 * @brief   Aufgabe 3
 *          Color table (palette) of 8 bit BMP files
 * @date    November 2026
 ******************************************************************************
 */

#ifndef COLORTABLE_H
#define COLORTABLE_H

#include "BMP_types.h"
#include <stdint.h>

/**
 * @brief Reads the color table of the current file. Must be called directly
 * after the headers have been read. Reads biClrUsed entries, or
 * MAX_COLOR_TABLE_SIZE entries if biClrUsed is 0.
 *
 * @param info Checked info header of the current file
 *
 * @retval EOK Success
 * @retval READ_ERR Unexpected end of file
 * @retval COL_TAB_ERR biClrUsed is larger than MAX_COLOR_TABLE_SIZE
 */
int read_color_table(const BITMAPINFOHEADER *info);

/**
 * @brief Get the color of a color index.
 *
 * @param idx Color index from the pixel data
 * @param color Pointer to where the color will be stored
 *
 * @retval EOK Success
 * @retval INDEX_ERR idx is not an entry of the color table
 */
int get_color(uint8_t idx, RGBTRIPLE *color);

#endif // COLORTABLE_H

// EOF
