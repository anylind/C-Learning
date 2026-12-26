#include "field_print.h"

void pe_version(const unsigned char *header) {
  uint64_t decode_version;
  if (!make_sure_endianess(header, 4, 0x14, &decode_version))
    return;
  uint32_t version = (uint32_t)decode_version;

  if (version == 1)
    printf(
        "  Version:                           Current version (0x00000001)\n");
  else if (version == 0) {
    printf(
        "  Version:                           Invalid version (0x00000000)\n");

  } else {
    printf("  Version:                           Unknown version (0x%08x)\n",
           version);
  }
}
