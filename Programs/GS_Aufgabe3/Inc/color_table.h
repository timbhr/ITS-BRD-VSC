#ifndef COLORTABLE_H
#define COLORTABLE_H

#include "BMP_types.h"
#include <stdint.h>

static RGBQUAD palette[MAX_COLOR_TABLE_SIZE];
static uint32_t num_colors;

int read_color_table(const BITMAPINFOHEADER *info);

int get_color(uint8_t idx, RGBTRIPLE *color);

uint32_t get_num_colors(void);

#endif //COLORTABLE_H
//EOF