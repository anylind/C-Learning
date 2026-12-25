#include "field_parser.h"
#include <stdlib.h>

int field_parser(const unsigned char *header) {
  if (!ve_ident(header))
    return 0;
  if (!ve_type(header))
    return 0;
  if (!ve_machine(header))
    return 0;
  return 1;
}
