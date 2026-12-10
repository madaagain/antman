/*
** EPITECH PROJECT, 2026
** antman
** File description:
** Command line front end shared by antman and giantman
*/

#include <unistd.h>
#include "itsy.h"

static int parse_file_type(const char *text)
{
    if (text[0] >= '1' && text[0] <= '3' && text[1] == '\0')
        return text[0] - '0';
    return -1;
}

static int print_usage(const char *name)
{
    static const char USAGE[] = " <file> <type>\n\ttype: 1 = song lyrics, "
        "2 = HTML, 3 = P3 PPM image\n";

    write_all(STDOUT_FILENO, (const uint8_t *)"USAGE: ./", 9);
    write_all(STDOUT_FILENO, (const uint8_t *)name, get_string_length(name));
    write_all(STDOUT_FILENO, (const uint8_t *)USAGE, sizeof(USAGE) - 1);
    return 1;
}

static int check_arguments(int argc, char **argv, const char *name)
{
    if (argc == 2 && argv[1][0] == '-' && argv[1][1] == 'h'
        && argv[1][2] == '\0')
        return print_usage(name);
    if (argc != 3)
        return print_error(name, "expected a file and a type (-h for help)");
    if (parse_file_type(argv[2]) < 0)
        return print_error(name, "the type must be 1, 2 or 3");
    return 0;
}

int run_tool(int argc, char **argv, const char *name, transform_t transform)
{
    buffer_t input = {0};
    buffer_t output = {0};
    int status = check_arguments(argc, argv, name);

    if (status == 0 && read_file(argv[1], &input) < 0)
        status = print_error(name, "cannot read the input file");
    if (status == 0
        && transform(&input, parse_file_type(argv[2]), &output) < 0)
        status = print_error(name, "invalid or corrupted data");
    if (status == 0
        && write_all(STDOUT_FILENO, output.data, output.size) < 0)
        status = print_error(name, "cannot write the output");
    buffer_free(&input);
    buffer_free(&output);
    if (status < 0)
        return EXIT_ERROR;
    return 0;
}
