/**
 ******************************************************************************
 * @file    LCD_buffered_output.c
 * @author  Tim Behrens, Nishan Khatiwada
 * @brief   Aufgabe 3
 *          Buffered line by line output to the LCD
 * @date    November 2026
 ******************************************************************************
 */


#include <stdint.h>

#include "lcd_buffered_output.h"
#include "bmp_config.h"
#include "errorhandler.h"
#include "LCD_GUI.h"

static COLOR out_line[LCD_W];

/* 8 bit per channel -> RGB565 (5 bit red, 6 bit green, 5 bit blue) */
static COLOR rgb_to_565(RGBTRIPLE c)
{
    return (COLOR)(((c.rgbtRed   >> 3) << 11) |
                   ((c.rgbtGreen >> 2) << 5)  |
                    (c.rgbtBlue  >> 3));
}

void out_set_pixel(int x, RGBTRIPLE color)
{
    out_line[x] = rgb_to_565(color);    /* caller guarantees 0 <= x < LCD_W */
}

int out_flush_line(int y) // NOLINT
{
    CHECK_OR_RETURN(y >= 0 && y < LCD_H, LINE_BUF_ERR);

    Coordinate tl;
    tl.x = 0;                    /* check member names in LCD_general.h */
    tl.y = y;

    GUI_WriteLine(tl, LCD_W, out_line);

    for (int i = 0; i < LCD_W; i++) {   /* reset for the next line */
        out_line[i] = BLACK;
    }
    return EOK;
}

// EOF
