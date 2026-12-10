/*
** EPITECH PROJECT, 2026
** antman
** File description:
** Public entry points of the itsy compression library
*/

#ifndef ITSY_H_
    #define ITSY_H_

    #include "engine.h"
    #include "models.h"

enum itsy_constants {
    EXIT_ERROR = 84,
    TYPE_LYRICS = 1,
    TYPE_HTML = 2,
    TYPE_PPM = 3,
    TRY_BOTH_LIMIT = 65536
};

enum method_id {
    METHOD_STORED = 0,
    METHOD_TEXT = 1,
    METHOD_P3 = 2,
    METHOD_LYRICS = 3,
    METHOD_HTML = 4
};

typedef struct session_s {
    logistic_t math;
    coder_t coder;
    engine_t engine;
} session_t;

typedef int (*transform_t)(const buffer_t *input, int type,
    buffer_t *output);

void clear_session(session_t *session);
int open_session(session_t *session, size_t size, buffer_t *output,
    reader_t *input);
void close_session(session_t *session);

int compress_data(const buffer_t *input, int type, buffer_t *output);
int decompress_data(const buffer_t *input, int type, buffer_t *output);
int prime_engine(engine_t *engine, int method, buffer_t *history);
int compress_p3(const buffer_t *input, buffer_t *output);
int decompress_p3(reader_t *reader, size_t size, buffer_t *output);

int run_tool(int argc, char **argv, const char *name, transform_t transform);

#endif /* !ITSY_H_ */
