/*
** EPITECH PROJECT, 2026
** antman
** File description:
** Prediction residuals: zigzag mapping and quantization
*/

#include "models.h"

int get_signed_error(int code)
{
    if (code & 1)
        return -((code + 1) >> 1);
    return code >> 1;
}

/*
** Maps the wrapped difference value - prediction to 0..255 so that
** small errors (positive or negative) become small codes.
*/
int map_residual(int value, int prediction)
{
    int error = (value - prediction) & MAX_SAMPLE;

    if (error > MAX_SAMPLE / 2)
        error -= MAX_SAMPLE + 1;
    if (error >= 0)
        return error * 2;
    return -error * 2 - 1;
}

int unmap_residual(int code, int prediction)
{
    return (prediction + get_signed_error(code)) & MAX_SAMPLE;
}

/*
** Signed logarithmic bucket of a difference, in -7..7.
*/
int quantize_difference(int difference)
{
    int magnitude = difference < 0 ? -difference : difference;
    int level = 0;

    while (magnitude > 0 && level < 7) {
        magnitude >>= 1;
        level++;
    }
    return difference < 0 ? -level : level;
}

int get_distance(int first, int second)
{
    return first > second ? first - second : second - first;
}
