
/**
 ******************************************************************************
 * @file    line_handling.c
 * @author  Tim Behrens, Nishan Khatiwada
 * @brief   Aufgabe 3
 *          Scaling of image lines to the display size (box algorithm)
 * @date    November 2026
 ******************************************************************************
 */

#include "line_handling.h"
#include "lcd_buffered_output.h"
#include "bmp_config.h"
#include "errorhandler.h"

// One accumulator per OUTPUT column (at most LCD_W).
static DWORD sum_r[LCD_W];
static DWORD sum_g[LCD_W];
static DWORD sum_b[LCD_W];

static int src_w, src_h;   // image size
static int f;              // box size = scale factor (1..5)   //NOLINT
static int out_w, out_h;   // size of the shown image
static int rows_in_box;    // source rows accumulated so far for output

static void reset_sums(void)
{
    for (int i = 0; i < LCD_W; i++)
    {
        sum_r[i] = 0;
        sum_g[i] = 0;
        sum_b[i] = 0;
    }
    rows_in_box = 0;
}

int scale_init(int w, int h)        //NOLINT
{
    reset_sums();

    CHECK_OR_RETURN(w > 0 && h > 0 && w <= MAX_IMG_WIDTH && h <= MAX_IMG_HEIGHT,
                    IMG_SIZE_ERR);

    src_w = w;
    src_h = h;

    int fx = (w + LCD_W - 1) / LCD_W;       // ceiling division //NOLINT
    int fy = (h + LCD_H - 1) / LCD_H;       // ceiling division //NOLINT
    f = (fx > fy) ? fx : fy;                // same factor in x and y: no distortion
    CHECK_OR_RETURN(f >= 1 && f <= MAX_SCALE, IMG_SIZE_ERR);

    out_w = (w + f - 1) / f;                // partial box at the edge counts
    out_h = (h + f - 1) / f;

    return EOK;
}

// Averages the accumulated box row and sends it to the LCD.
static int build_output_line(int y) //NOLINT
{
    int group = y / f;     // source row group; e.g. rows 0 and 1 belong to group 0 when f = 2

    for (int output_x = 0; output_x < out_w; output_x++)
    {
        int source_start = output_x * f;
        int source_end = source_start + f;

        // Make sure we don't exceed the original image width.
        if (source_end > src_w)
        {
            source_end = src_w;
        }

        // Number of source pixels contributing to this output pixel.
        DWORD cnt = (DWORD)(source_end - source_start)
                     * (DWORD)rows_in_box;

        RGBTRIPLE avg;
        avg.rgbtBlue  = (BYTE)(sum_b[output_x] / cnt);
        avg.rgbtGreen = (BYTE)(sum_g[output_x] / cnt);
        avg.rgbtRed   = (BYTE)(sum_r[output_x] / cnt);

        out_set_pixel(output_x, avg);
    }

    int result = out_flush_line(out_h - 1 - group);   // bottom-up -> top-down
    reset_sums();

    return result;
}

int scale_add_line(int y, const RGBTRIPLE *line) //NOLINT
{
    for (int output_x = 0; output_x < out_w; output_x++)
    {
        int source_start = output_x * f;
        int source_end = source_start + f;

        // Make sure we don't exceed the original image width.
        if (source_end > src_w)
        {
            source_end = src_w;
        }

        for (int x = source_start; x < source_end; x++) //NOLINT
        {
            sum_r[output_x] += line[x].rgbtRed;
            sum_g[output_x] += line[x].rgbtGreen;
            sum_b[output_x] += line[x].rgbtBlue;
        }
    }

    rows_in_box++;

    if (rows_in_box == f || y == src_h - 1)  // box full, or last (partial) box
    {
        return build_output_line(y);
    }

    return EOK;
}
// EOF
