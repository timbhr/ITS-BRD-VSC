/**
 ******************************************************************************
 * @file    compressed_BMP.c
 * @author  Tim Behrens, Nishan Khatiwada
 * @brief   Aufgabe 3
 *          Decoder for RLE8 compressed pixel data
 * @date    November 2026
 ******************************************************************************
 */


#include <stdint.h>

#include "compressed_BMP.h"
#include "bmp_config.h"
#include "BMP_types.h"
#include "color_table.h"
#include "errorhandler.h"
#include "input.h"
#include "pixel_output.h"   /* out_pixel(int x, int y_screen, RGBTRIPLE color) */
#include "line_buffer.h"        /* replaces pixel_output.h */
#include "line_handling.h"      /* scale_init */

static int x;        /* cursor, file coordinates (0,0 = bottom left) */ //NOLINT
static int y; //NOLINT
static int width;    /* image size, set in decode_rle8 */
static int height;

static void put_pixel(int px, int py, RGBTRIPLE color); //NOLINT
static int  encoded_run(uint8_t count, uint8_t idx);
static int  absolute_run(uint8_t count);
static int  end_of_line(void);
static int  delta(uint8_t dx, uint8_t dy); //NOLINT
static int advance_to_row(int new_y);

/* ---------------------------------------------------------------- */
/* Public function                                                  */
/* ---------------------------------------------------------------- */

int decode_rle8(const BITMAPINFOHEADER *info) //NOLINT
{
    width  = (int)info->biWidth;
    height = (int)info->biHeight;
    x = 0;                          /* reset for every image */
    y = 0;
    RETURN_ON_ERROR(scale_init(width, height));
    line_init(width);
    
    for (;;) {
        int count = nxt_chr();
        int value = nxt_chr();
        CHECK_OR_RETURN(count >= 0 && value >= 0, READ_ERR);   /* EOF or read error */

        if (count > 0) {
            /* encoded mode: count pixels with color index value */
            RETURN_ON_ERROR(encoded_run((uint8_t)count, (uint8_t)value));
        } else {
            switch (value) {
            case 0:                 /* end of line */
                RETURN_ON_ERROR(end_of_line());
                break;
            case 1:                 /* end of bitmap */
                return advance_to_row(height);
            case 2: {               /* delta */
                int dx = nxt_chr(); //NOLINT
                int dy = nxt_chr(); //NOLINT
                CHECK_OR_RETURN(dx >= 0 && dy >= 0, READ_ERR);
                RETURN_ON_ERROR(delta((uint8_t)dx, (uint8_t)dy));
                break;
            }
            default:                /* 3..255: absolute mode */
                RETURN_ON_ERROR(absolute_run((uint8_t)value));
                break;
            }
        }
    }
}

/**
 * @brief Draws one pixel. Flips the vertical axis (file is bottom-up)
 *        and clips everything outside the display.
 */
static void put_pixel(int px, int py, RGBTRIPLE color) //NOLINT
{
    int y_screen = height - 1 - py;

    if (px < LCD_W && y_screen >= 0 && y_screen < LCD_H) {
        out_pixel(px, y_screen, color);
    }
}

/**
 * @brief Encoded mode: count pixels with the same palette index.
 */
static int encoded_run(uint8_t count, uint8_t idx) //NOLINT
{
    RGBTRIPLE color;

    CHECK_OR_RETURN(x + count <= width, FORMAT_ERR);   /* run must stay in the line */
    CHECK_OR_RETURN(y < height, FORMAT_ERR);           /* too many lines */
    RETURN_ON_ERROR(get_color(idx, &color));           /* look up once */

    for (int i = 0; i < count; i++) {
        line_set_pixel(x + i, color);
    }
    x += count;
    return EOK;
}

/**
 * @brief Absolute mode: count literal palette indices follow.
 *        An odd count is followed by one pad byte (word alignment).
 */
static int absolute_run(uint8_t count)
{
    RGBTRIPLE color;

    CHECK_OR_RETURN(x + count <= width, FORMAT_ERR);
    CHECK_OR_RETURN(y < height, FORMAT_ERR);

    for (int i = 0; i < count; i++) {
        int idx = nxt_chr();
        CHECK_OR_RETURN(idx >= 0, READ_ERR);
        RETURN_ON_ERROR(get_color((uint8_t)idx, &color));
        line_set_pixel(x + i, color);
    }
    x += count;

    if (count % 2 != 0) {                              /* read and discard pad byte */
        CHECK_OR_RETURN(nxt_chr() >= 0, READ_ERR);
    }
    return EOK;
}

/**
 * @brief Finishes rows until the cursor is in row new_y. Every row in
 *        between is delivered (rows skipped by a delta are empty/black),
 *        so the scaler sees every row exactly once and in order.
 */
static int advance_to_row(int new_y)
{
    while (y < new_y) {
        RETURN_ON_ERROR(line_finish(y));
        y++;
    }
    return EOK;
}

static int end_of_line(void)
{
    CHECK_OR_RETURN(y < height, FORMAT_ERR);   /* extra end-of-line after the last row */
    x = 0;
    return advance_to_row(y + 1);
}

static int delta(uint8_t dx, uint8_t dy) //NOLINT
{
    x += dx;
    CHECK_OR_RETURN(x <= width, FORMAT_ERR);
    CHECK_OR_RETURN(y + dy <= height, FORMAT_ERR);
    return advance_to_row(y + dy);             /* x stays, unlike end of line */
}