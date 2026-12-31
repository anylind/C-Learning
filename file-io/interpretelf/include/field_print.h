
#ifndef  FIELD_PRINT_H
#define  FIELD_PRINT_H
#include "read_header.h"
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

int field_print(const unsigned char *);
void pe_ident(const unsigned char *);
void pe_type(const unsigned char *);
void pe_machine(const unsigned char *);
void pe_version(const unsigned char *);
void pe_entry(const unsigned char *);
void pe_phoff(const unsigned char *);
void pe_shoff(const unsigned char *);
void pe_flags(const unsigned char *);
void pe_ehsize(const unsigned char *);
void pe_phentsize(const unsigned char *);
void pe_phnum(const unsigned char *);
void pe_shentsize(const unsigned char *);
void pe_shnum(const unsigned char *);
void pe_shstrndx(const unsigned char *);

#endif