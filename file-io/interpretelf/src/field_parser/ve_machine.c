#include "field_parser.h"

int ve_machine(const unsigned char *header) {
  uint64_t decode_machine;
  if (!make_sure_endianess(header, 2, 0x12, &decode_machine))
    goto FAIL_EXIT;

  uint16_t machine = (uint16_t)decode_machine;

  if (machine <= 0x0a)
    return 1;
  else if ((machine >= 0x0b && machine <= 0x0e) ||
           (machine >= 0x18 && machine <= 0x23) || machine == 0x10) {
    fprintf(stderr, "Reserved for future use\n");
    goto FAIL_EXIT;
  } else if (machine >= 0x0f && machine <= 0x4f)
    return 1;
  else if (machine == 0x8c || machine == 0xaf || machine == 0xb7 ||
           machine == 0xdc || machine == 0xf3 || machine == 0xf7 ||
           machine == 0x101 || machine == 0x102)
    return 1;

  fprintf(stderr, "UnKnown Machine.\n");
FAIL_EXIT:
  return 0;
}
