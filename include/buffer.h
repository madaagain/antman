/*
** EPITECH PROJECT, 2026
** antman
** File description:
** Growable byte buffers, readers and raw input/output helpers
*/

#ifndef BUFFER_H_
    #define BUFFER_H_

    #include <stddef.h>
    #include <stdint.h>

enum buffer_constants {
    MIN_CAPACITY = 4096,
    READ_CHUNK = 65536,
    VARINT_BITS = 7,
    VARINT_MASK = 127,
    VARINT_MORE = 128,
    VARINT_MAX_SHIFT = 63,
    PADDING_BYTE = 255
};

typedef struct buffer_s {
    uint8_t *data;
    size_t size;
    size_t capacity;
} buffer_t;

typedef struct reader_s {
    const uint8_t *data;
    size_t size;
    size_t position;
} reader_t;

int buffer_reserve(buffer_t *buffer, size_t needed);
int buffer_push(buffer_t *buffer, uint8_t byte);
int buffer_append(buffer_t *buffer, const uint8_t *source, size_t length);
void buffer_free(buffer_t *buffer);
int are_buffers_equal(const buffer_t *first, const buffer_t *second);

void copy_bytes(uint8_t *destination, const uint8_t *source, size_t length);
void fill_words(uint32_t *words, size_t count, uint32_t value);
uint32_t *allocate_words(size_t count, uint32_t value);
int32_t *allocate_ints(size_t count, int32_t value);
uint16_t *allocate_halves(size_t count);

int read_file(const char *path, buffer_t *buffer);
int write_all(int fd, const uint8_t *data, size_t size);
size_t get_string_length(const char *string);
int print_error(const char *program, const char *message);

int write_varint(buffer_t *buffer, uint64_t value);
int read_varint(reader_t *reader, uint64_t *value);
int read_byte(reader_t *reader);
int read_padded_byte(reader_t *reader);

#endif /* !BUFFER_H_ */
