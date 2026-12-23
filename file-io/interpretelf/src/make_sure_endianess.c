#include "read_header.h"

int make_sure_endianess(const unsigned char *header, size_t size, size_t offset,
                        uint64_t *value) {
  if (!header || !value)
    return 0;
  if (size == 0 || size > sizeof(uint64_t))
    return 0;
  *value = 0;
  if (header[0x05] == 0x01) {

    /* Little Endian */

    for (size_t i = size; i > 0; --i) {
      *value = *value << 8;

      *value = *value | ((uint64_t)header[i + offset - 1]);
    }
    return 1;
  } else {

    /* Big Endian */

    for (size_t i = offset; i < offset + size; ++i) {
      *value = *value << 8;
      *value = *value | ((uint64_t)header[i]);
    }
    return 1;
  }
  return 0;
}
