#ifndef READ_HEADER_H
#define READ_HEADER_H

#include <stdint.h>
#include <stdio.h>

unsigned char *read_header(FILE *);
int make_sure_endianess(const unsigned char *, size_t, size_t, uint64_t *);

#endif
