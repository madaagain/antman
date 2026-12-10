/*
** EPITECH PROJECT, 2026
** antman
** File description:
** Entry point of antman: compresses a file to the standard output
*/

#include "itsy.h"

int main(int argc, char **argv)
{
    return run_tool(argc, argv, "antman", &compress_data);
}
