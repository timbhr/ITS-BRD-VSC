/**
 ******************************************************************************
 * @file    LCD_buffered_output.c
 * @author  Tim Behrens, Nishan Khatiwada
 * @brief   Aufgabe 3
 *          Buffered line by line output to the LCD
 * @date    November 2026
 ******************************************************************************
 */



#include "lcd_buffered_output.h"
#include "bmp_config.h"
#include "errorhandler.h"
#include "LCD_GUI.h"

static COLOR out_line[LCD_W];

/* 8 bit per channel -> RGB565 (5 bit red, 6 bit green, 5 bit blue) */
static COLOR rgb_to_565(RGBTRIPLE c) //NOLINT
{
    return (COLOR)(((c.rgbtRed   >> 3) << 11) | //NOLINT
                   ((c.rgbtGreen >> 2) << 5)  | //NOLINT
                    (c.rgbtBlue  >> 3));
}

void out_set_pixel(int x, RGBTRIPLE color) //NOLINT
{
    out_line[x] = rgb_to_565(color);   
}

int out_flush_line(int y) // NOLINT
{
    CHECK_OR_RETURN(y >= 0 && y < LCD_H, LINE_BUF_ERR);

    Coordinate coor;  //NOLINT
    coor.x = 0;                 
    coor.y = y;

    GUI_WriteLine(coor, LCD_W, out_line);

    for (int i = 0; i < LCD_W; i++) {   /* reset for the next line */
        out_line[i] = BLACK;
    }
    return EOK;
}

// EOF
