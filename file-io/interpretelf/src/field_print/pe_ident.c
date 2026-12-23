#include "field_print.h"

void pe_ident(const unsigned char *header) {
  printf("  Magic:     ");
  for (int i = 0; i < 16; ++i)
    printf("%02x ", header[i]);
  printf("\n");

  if (header[0x04] == 0x01)
    printf("  Class:                             ELF32\n");
  else {
    printf("  Class:                             ELF64\n");
  }

  if (header[0x05] == 0x01)
    printf(
        "  Data:                              2's complement, little endian\n");
  else {
    printf("  Data:                              2's complement, big endian\n");
  }
  printf("  Version:                           %u\n", header[0x06]);

  printf("  OS/ABI:                            ");
  switch (header[0x07]) {
  case 0x00:
    printf("UNIX - System V\n");
    break;
  case 0x01:
    printf("HP-UX\n");
    break;
  case 0x02:
    printf("NetBSD\n");
    break;
  case 0x03:
    printf("Linux\n");
    break;
  case 0x04:
    printf("GNU Hurd\n");
    break;
  case 0x06:
    printf("Solaris\n");
    break;
  case 0x07:
    printf("AIX (Monterey)\n");
    break;
  case 0x08:
    printf("IRIX\n");
    break;
  case 0x09:
    printf("FreeBSD\n");
    break;
  case 0x0a:
    printf("Tru64\n");
    break;
  case 0x0b:
    printf("Novell Modesto\n");
    break;
  case 0x0c:
    printf("OpenBSD\n");
    break;
  case 0x0d:
    printf("OpenVMS\n");
    break;
  case 0x0e:
    printf("NonStop Kernel\n");
    break;
  case 0x0f:
    printf("AROS\n");
    break;
  case 0x10:
    printf("FenixOS\n");
    break;
  case 0x11:
    printf("Nuxi CloudABI\n");
    break;
  case 0x12:
    printf("Stratus Technologies OpenVOS\n");
  }

  printf("  ABI Version:                       %u\n", header[0x08]);
}
