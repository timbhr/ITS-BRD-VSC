/**
 * @file    pixel_output.c
 * @brief   Pixel output to the LCD, including color conversion (subtask a).
 */

#include <stdint.h>

#include "pixel_output.h"
#include "BMP_types.h"
#include "bmp_config.h"
#include "errorhandler.h"
#include "LCD_GUI.h"        /* GUI_drawPoint, DOT_PIXEL_1X1, DOT_FILL_AROUND */

uint16_t rgb_to_565(RGBTRIPLE color)
{
    return (uint16_t)(((color.rgbtRed   >> 3) << 11) | //NOLINT
                      ((color.rgbtGreen >> 2) << 5)  | //NOLINT
                       (color.rgbtBlue  >> 3));
}

void out_pixel(int x, int y_screen, RGBTRIPLE color) //NOLINT
{
    Coordinate crd;

    CHECK_FATAL(x >= 0 && x < LCD_W && y_screen >= 0 && y_screen < LCD_H,
                INTERNAL_ERR);

    crd.x = x;               /* adjust member names to the struct definition */
    crd.y = y_screen;

    GUI_drawPoint(crd, rgb_to_565(color), DOT_PIXEL_1X1, DOT_FILL_AROUND);
}