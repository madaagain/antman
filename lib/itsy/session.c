/*
** EPITECH PROJECT, 2026
** antman
** File description:
** Bundles the math tables, the arithmetic coder and the engine
*/

#include "itsy.h"

/*
** Must run before anything else so that close_session is always safe.
*/
void clear_session(session_t *session)
{
    session->engine.table.slots = NULL;
    session->engine.match.positions = NULL;
    session->engine.mixers[0].weights = NULL;
    session->engine.mixers[1].weights = NULL;
    session->engine.apms[0].table = NULL;
    session->engine.apms[1].table = NULL;
}

int open_session(session_t *session, size_t size, buffer_t *output,
    reader_t *input)
{
    init_logistic(&session->math);
    if (input != NULL)
        init_decoder(&session->coder, input);
    else
        init_encoder(&session->coder, output);
    return init_engine(&session->engine, &session->math, &session->coder,
        size);
}

void close_session(session_t *session)
{
    free_engine(&session->engine);
}
