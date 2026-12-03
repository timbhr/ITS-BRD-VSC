/**
 ******************************************************************************
 * @file    color_table.c
 * @author  Tim Behrens, Nishan Khatiwada
 * @brief   Aufgabe 3
 *          Color table (palette) of 8 bit BMP files
 * @date    November 2026
 ******************************************************************************
 */

#include "color_table.h"
#include "errorhandler.h"
#include "input.h"
#include "BMP_types.h"

int read_color_table(const BITMAPINFOHEADER *info)
{
    num_colors = 0;   // number of colors(indexes) reset

    DWORD n = (info->biClrUsed == 0) ? 256 : info->biClrUsed; //NOLINT
    CHECK_OR_RETURN(n <= MAX_COLOR_TABLE_SIZE, COL_TAB_ERR);

    int got = read_file((char *)palette, sizeof(RGBQUAD), n);
    CHECK_OR_RETURN(got == (int)n, READ_ERR);

    num_colors = n;
    return EOK;
}

int get_color(BYTE idx, RGBTRIPLE *color)
{
    CHECK_OR_RETURN(idx < num_colors, INDEX_ERR);

    color->rgbtBlue  = palette[idx].rgbBlue;
    color->rgbtGreen = palette[idx].rgbGreen;
    color->rgbtRed   = palette[idx].rgbRed;

    return EOK;
}

DWORD get_num_colors(void)
{
    return num_colors;
}