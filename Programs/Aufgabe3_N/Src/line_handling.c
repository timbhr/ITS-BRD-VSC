/**
 ******************************************************************************
 * @file    lineHandling.c
 * @author  Tim Behrens, Nishan Khatiwada
 * @brief   Aufgabe 3
 *          Scaling of image lines to the display size (box algorithm)
 * @date    November 2026
 ******************************************************************************
 */

#include "line_handling.h"
#include <stdint.h>
#include "lcd_buffered_output.h"
#include "bmp_config.h"
#include "errorhandler.h"

/* One accumulator per OUTPUT column (at most LCD_W). */
static uint32_t sum_r[LCD_W];
static uint32_t sum_g[LCD_W];
static uint32_t sum_b[LCD_W];

static int src_w, src_h;   /* image size                        */
static int f;              /* box size = scale factor (1..5)    */
static int out_w, out_h;   /* size of the shown image           */
static int rows_in_box;    /* source rows accumulated so far    */

static void reset_sums(void)
{
    for (int i = 0; i < LCD_W; i++) {
        sum_r[i] = 0;
        sum_g[i] = 0;
        sum_b[i] = 0;
    }
    rows_in_box = 0;
}

int scale_init(int w, int h)
{
    CHECK_OR_RETURN(w > 0 && h > 0 && w <= MAX_IMG_WIDTH && h <= MAX_IMG_HEIGHT,
                    IMG_SIZE_ERR);

    src_w = w;
    src_h = h;

    int fx = (w + LCD_W - 1) / LCD_W;       /* ceil(w / 480) */
    int fy = (h + LCD_H - 1) / LCD_H;       /* ceil(h / 320) */
    f = (fx > fy) ? fx : fy;                /* same factor in x and y: no distortion */
    CHECK_OR_RETURN(f >= 1 && f <= MAX_SCALE, IMG_SIZE_ERR);

    out_w = (w + f - 1) / f;                /* partial box at the edge counts */
    out_h = (h + f - 1) / f;

    reset_sums();
    return EOK;
}

/* Averages the accumulated box row and sends it to the LCD. */
static int build_output_line(int y)
{
    int group = y / f;                       /* 0 = bottom group */

    for (int xo = 0; xo < out_w; xo++) {
        int x0 = xo * f;
        int x1 = (x0 + f < src_w) ? x0 + f : src_w;     /* partial box at right edge */
        uint32_t cnt = (uint32_t)(x1 - x0) * (uint32_t)rows_in_box;  /* partial box at top */

        RGBTRIPLE avg;
        avg.rgbtBlue  = (uint8_t)(sum_b[xo] / cnt);
        avg.rgbtGreen = (uint8_t)(sum_g[xo] / cnt);
        avg.rgbtRed   = (uint8_t)(sum_r[xo] / cnt);
        out_set_pixel(xo, avg);
    }

    int result = out_flush_line(out_h - 1 - group);   /* bottom-up -> top-down */
    reset_sums();
    return result;
}

int scale_add_line(int y, const RGBTRIPLE *line)
{
    for (int xo = 0; xo < out_w; xo++) {
        int x0 = xo * f;
        int x1 = (x0 + f < src_w) ? x0 + f : src_w;
        for (int x = x0; x < x1; x++) {
            sum_r[xo] += line[x].rgbtRed;
            sum_g[xo] += line[x].rgbtGreen;
            sum_b[xo] += line[x].rgbtBlue;
        }
    }
    rows_in_box++;

    if (rows_in_box == f || y == src_h - 1) {     /* box full, or last (partial) box */
        return build_output_line(y);
    }
    return EOK;
}
// EOF
