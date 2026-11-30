/**
 ******************************************************************************
 * @file    bmp_app.h
 * @author  Tim Behrens, Nishan Khatiwada
 * @brief   Aufgabe 3
 *          Processing sequence for one picture
 * @date    November 2026
 ******************************************************************************
 */

#ifndef BMP_APP_H
#define BMP_APP_H

/**
 * @brief Processes the next picture: requests the next file from the PC, reads
 * and checks the headers (input_file_header()), checks whether the format is
 * supported, reads the color table, skips to the pixel data (bfOffBits) and
 * starts the decoder that writes the picture to the LCD.
 *
 * @retval EOK Success
 * @retval READ_ERR Unexpected end of file
 * @retval HEADER_ERR Invalid BITMAP headers
 * @retval INV_HEADER_ERR Headers requested although they are not valid
 * @retval UNSUPPORTED_FORMAT_ERR Encoding other than 8 bit RLE8 with palette
 * @retval IMG_SIZE_ERR Picture larger than MAX_IMG_WIDTH x MAX_IMG_HEIGHT
 * @retval COL_TAB_ERR Invalid color table
 * @retval FORMAT_ERR Error in the pixel data
 */
int handle_picture_error(void);

#endif // BMPAPP_H

// EOF
