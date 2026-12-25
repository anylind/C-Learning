#ifndef FIELD_PARSER_H
#define FIELD_PARSER_H
#include "read_header.h"
#include <stdint.h>
#include <stdio.h>

int field_parser(const unsigned char *);
int ve_ident(const unsigned char *);
int ve_type(const unsigned char *);
int ve_machine(const unsigned char *);

#endif
