/**
 ******************************************************************************
 * @file    compressedBMP.h
 * @author  Tim Behrens, Nishan Khatiwada
 * @brief   Aufgabe 3
 *          Decoder for RLE8 compressed pixel data
 * @date    November 2026
 ******************************************************************************
 */

#ifndef COMPRESSED_BMP_H
#define COMPRESSED_BMP_H

#include "BMP_types.h"

/**
 * @brief Decodes the RLE8 compressed pixel data of the current file (encoded
 * mode, absolute mode, end of line, end of bitmap and delta). The input must
 * be positioned at the beginning of the pixel data (bfOffBits). Each pixel is
 * looked up in the color table and written to the line buffer. Each finished
 * line is passed on with line_finish().
 * Pixels skipped by end of line or delta keep the background color.
 *
 * @param info Checked info header of the current file
 *
 * @retval EOK Success
 * @retval READ_ERR Unexpected end of file
 * @retval FORMAT_ERR Line longer than biWidth or more lines than biHeight
 * @retval INDEX_ERR Color index is not an entry of the color table
 * @retval LINE_BUF_ERR Error while passing on a line
 */
int decode_rle8(const BITMAPINFOHEADER *info);

#endif // COMPRESSEDBMP_H

// EOF
