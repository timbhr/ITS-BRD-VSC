/**
 ******************************************************************************
 * @file    line_buffer.c
 * @author  Tim Behrens, Nishan Khatiwada
 * @brief   Aufgabe 3
 *          Buffer for one decoded image line
 * @date    November 2026
 ******************************************************************************
 */

#include "line_buffer.h"
#include "line_handling.h"
#include "bmp_config.h"
#include "errorhandler.h"

static RGBTRIPLE line[MAX_IMG_WIDTH];
static int width;

void line_clear(void)
{
    for (int i = 0; i < width; i++) {
        line[i].rgbtBlue  = 0;       /* background = black */
        line[i].rgbtGreen = 0;
        line[i].rgbtRed   = 0;
    }
}

void line_init(int w) // NOLINT
{
    width = w;
    line_clear();
}

int line_set_pixel(int x, RGBTRIPLE color) // NOLINT
{
    CHECK_OR_RETURN(x >= 0 && x < width, LINE_BUF_ERR);
    line[x] = color;
    return EOK;
}

int line_finish(int y) // NOLINT
{
    RETURN_ON_ERROR(scale_add_line(y, line));
    line_clear();
    return EOK;
}
// EOF
