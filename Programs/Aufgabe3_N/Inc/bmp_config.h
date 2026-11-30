/**
 ******************************************************************************
 * @file    bmp_config.h
 * @author  Tim Behrens, Nishan Khatiwada
 * @brief   Aufgabe 3
 *          Central configuration constants for the BMP application
 * @date    November 2026
 ******************************************************************************
 */

#ifndef BMP_CONFIG_H
#define BMP_CONFIG_H

#define LCD_W 480 // display width in pixels
#define LCD_H 320 // display height in pixels

#define MAX_SCALE 5 // maximum reduction factor (task c: down to 1/5)

#define MAX_IMG_WIDTH (MAX_SCALE * LCD_W)  // 2400 pixels
#define MAX_IMG_HEIGHT (MAX_SCALE * LCD_H) // 1600 pixels

#endif // BMP_CONFIG_H

// EOF
