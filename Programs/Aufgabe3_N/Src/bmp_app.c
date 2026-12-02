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
#include "color_table.h"
#include "errorhandler.h"
#include "input.h"
#include "compressed_BMP.h"
#include "bmp_config.h"

static BITMAPINFOHEADER info_hdr;
static BITMAPFILEHEADER file_hdr;

static int check_format(const BITMAPINFOHEADER *info_h)
{
    CHECK_OR_RETURN(info_h->biBitCount == 8, UNSUPPORTED_FORMAT_ERR);
    CHECK_OR_RETURN(info_h->biCompression == BI_RLE8, UNSUPPORTED_FORMAT_ERR);
    CHECK_OR_RETURN(info_h->biWidth  <= MAX_IMG_WIDTH,  IMG_SIZE_ERR);
    CHECK_OR_RETURN(info_h->biHeight <= MAX_IMG_HEIGHT, IMG_SIZE_ERR);
    return EOK;
}

static int skip_to_pixel_data(DWORD offset) //The offset claimed by the file 
{
    DWORD consumed = sizeof(BITMAPFILEHEADER) //Actual bytes till start of pixel data
                      + sizeof(BITMAPINFOHEADER)
                      + (get_num_colors() * sizeof(RGBQUAD));

    CHECK_OR_RETURN(offset >= consumed, INV_HEADER_ERR);

    for (DWORD i = consumed; i < offset; i++) 
    {
        CHECK_OR_RETURN(nxt_chr() >= 0, READ_ERR);
    }
    return EOK;
}

int handle_picture(void)
{
    RETURN_ON_ERROR(read_hdrs());                           // Error handling 
    RETURN_ON_ERROR(get_file_hdr(&file_hdr));          // copy into the static variables 
    RETURN_ON_ERROR(get_info_hdr(&info_hdr));

    RETURN_ON_ERROR(check_format(&info_hdr));          // only 8 bpp and RLE8
    RETURN_ON_ERROR(read_color_table(&info_hdr));      // palette
    RETURN_ON_ERROR(skip_to_pixel_data(file_hdr.bfOffBits));

    return decode_rle8(&info_hdr);                     // decode and draw
}