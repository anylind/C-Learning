#include "field_print.h"

int field_print(const unsigned char *header) {
  printf("ELF Header:\n");
  pe_ident(header);
  pe_type(header);

  return 1;
}
