#include "field_print.h"

int field_print(const unsigned char *header) {
  printf("ELF Header:\n");
  pe_ident(header);
  pe_type(header);
  pe_machine(header);
  pe_version(header);
  pe_entry(header);
  pe_phoff(header);
  pe_shoff(header);
  pe_flags(header);
  pe_ehsize(header);
  pe_phentsize(header);
  pe_phnum(header);
  pe_shentsize(header);
  pe_shnum(header);
  pe_shstrndx(header);

  return 1;
}
