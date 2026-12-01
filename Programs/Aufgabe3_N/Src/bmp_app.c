/**
 ******************************************************************************
 * @file    bmp_app.c
 * @author  Tim Behrens, Nishan Khatiwada
 * @brief   Aufgabe 3
 *          Processing sequence for one picture
 * @date    November 2026
 ******************************************************************************
 */


#include "BMP_types.h"
#include "headers.h"
#include <stdint.h>
#include "color_table.h"
#include "errorhandler.h"
#include "input.h"
#include "compressed_BMP.h"
#include "bmp_config.h"

static BITMAPINFOHEADER info_hdr;
static BITMAPFILEHEADER file_hdr;

static int check_format(const BITMAPINFOHEADER *info)
{
    CHECK_OR_RETURN(info->biBitCount == 8, HEADER_ERR);
    CHECK_OR_RETURN(info->biCompression == BI_RLE8, HEADER_ERR);
    CHECK_OR_RETURN(info->biWidth > 0, HEADER_ERR);
    CHECK_OR_RETURN(info->biHeight > 0, HEADER_ERR);
    CHECK_OR_RETURN(info->biClrUsed <= 256, HEADER_ERR);
    CHECK_OR_RETURN(info->biWidth  <= MAX_IMG_WIDTH,  IMG_SIZE_ERR);
    CHECK_OR_RETURN(info->biHeight <= MAX_IMG_HEIGHT, IMG_SIZE_ERR);
    return EOK;
}

static int skip_to_pixel_data(DWORD offset)
{
    uint32_t consumed = sizeof(BITMAPFILEHEADER)
                      + sizeof(BITMAPINFOHEADER)
                      + (get_num_colors() * sizeof(RGBQUAD));

    CHECK_OR_RETURN(offset >= consumed, INV_HEADER_ERR);

    for (uint32_t i = consumed; i < offset; i++) {
        CHECK_OR_RETURN(nxt_chr() >= 0, READ_ERR);
    }
    return EOK;
}

int handle_picture(void)
{
    RETURN_ON_ERROR(read_hdrs());                      /* read + sanity-check both headers (provided) */
    RETURN_ON_ERROR(get_file_hdr(&file_hdr));          /* copy into the static variables */
    RETURN_ON_ERROR(get_info_hdr(&info_hdr));

    RETURN_ON_ERROR(check_format(&info_hdr));          /* only 8 bpp + RLE8 */
    RETURN_ON_ERROR(read_color_table(&info_hdr));      /* palette -> colorTable */
    RETURN_ON_ERROR(skip_to_pixel_data(file_hdr.bfOffBits));

    return decode_rle8(&info_hdr);                     /* decode and draw */
}