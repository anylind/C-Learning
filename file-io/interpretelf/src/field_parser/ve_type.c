#include "field_parser.h"

int ve_type(const unsigned char *header) {

  uint64_t decode_type;
  if (!make_sure_endianess(header, 2, 0x10, &decode_type))
    goto FAIL_EXIT;

  uint16_t type = (uint16_t)decode_type;
  if (type < 0x0005)
    return 1;
  if (type <= 0xfeff && type >= 0xfe00)
    return 1;

  if (type >= 0xff00)
    return 1;

FAIL_EXIT:
  fprintf(stderr, "UnKnown Type.\n");
  return 0;
}
