#ifndef FIELD_PARSER_H
#define FIELD_PARSER_H
#include <stdint.h>
#include <stdio.h>

int field_parser(const unsigned char *);
int ve_ident(const unsigned char *);
int ve_type(const unsigned char *);

#endif
