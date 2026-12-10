/*
** EPITECH PROJECT, 2026
** antman
** File description:
** Entry point of giantman: restores a file compressed by antman
*/

#include "itsy.h"

int main(int argc, char **argv)
{
    return run_tool(argc, argv, "giantman", &decompress_data);
}
