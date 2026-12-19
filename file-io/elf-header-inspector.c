#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct header {
  struct header *next;
  char *field;
  char *value;
};

long get_file_size(FILE *);
int validate_elf(FILE *, struct header *);
int validate_e_ident(FILE *, struct header *);
struct header *init_header(struct header *, char *, char *);
struct header *append_field(struct header *, char *, char *);
void print_header(struct header *);

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "elf-header-inspector: Usage: ./elf-header-inspector "
                    "'binary-file-name'\n");
    return EXIT_FAILURE;
  }
  FILE *file = fopen(argv[1], "rb");
  if (!file) {
    perror("fopen");
    return EXIT_FAILURE;
  }
  long len = 0;
  if ((len = get_file_size(file)) == -1L) {
    fclose(file);
    return EXIT_FAILURE;
  }

  if (len < 52) {
    fprintf(stderr, "The file is not big enough to have a full ELF header.\n");
    fclose(file);
    return EXIT_FAILURE;
  }

  struct header new_header = {NULL, NULL, NULL};
  validate_elf(file, &new_header);

  print_header(&new_header);

  fclose(file);
  return EXIT_SUCCESS;
}

long get_file_size(FILE *file) {
  long len = 0;
  if (fseek(file, 0L, SEEK_END)) {
    perror("fseek");
    return -1;
  }
  if ((len = ftell(file)) == -1L) {
    perror("ftell");
    return -1;
  }
  if (fseek(file, 0L, SEEK_SET)) {
    perror("fseek");
    return -1;
  }

  return len;
}

struct header *init_header(struct header *head, char *field_n, char *value_n) {
  head->field = calloc(strlen(field_n) + 1, sizeof(*field_n));
  if (!head->field) {
    perror("calloc");
    return NULL;
  }
  head->value = calloc(strlen(value_n) + 1, sizeof(*value_n));
  if (!head->value) {
    perror("calloc");
    return NULL;
  }
  strncpy(head->field, field_n, strlen(field_n));
  strncpy(head->value, value_n, strlen(value_n));
  head->next = NULL;
  return head;
}

struct header *append_field(struct header *head, char *field_n, char *value_n) {
  head->next = calloc(1, sizeof(struct header));
  if (!head->next) {
    perror("calloc");
    return NULL;
  }
  head->next->field = calloc(strlen(field_n) + 1, sizeof(*field_n));
  if (!head->next->field) {
    perror("calloc");
    return NULL;
  }
  head->next->value = calloc(strlen(value_n) + 1, sizeof(*value_n));
  if (!head->next->value) {
    perror("calloc");
    return NULL;
  }
  strncpy(head->next->field, field_n, strlen(field_n));
  strncpy(head->next->value, value_n, strlen(value_n));
  head->next->next = NULL;
  return head->next;
}
void print_header(struct header *head) {
  while (head) {
    printf("%s  ", head->field);
    printf("%s\n", head->value);
    head = head->next;
  }
}
int validate_elf(FILE *file, struct header *head) {
  validate_e_ident(file, head);
  return 1;
}

int validate_e_ident(FILE *file, struct header *head) {
  uint32_t ei_mag = 0x464c457f;
  uint32_t ei_mag_cmp = 0;
  int bit = 0;
  if (fread(&ei_mag_cmp, sizeof(ei_mag_cmp), 1, file) != 1) {
    perror("fread");
    return 0;
  }
  if (ei_mag != ei_mag_cmp) {
    fprintf(stderr, "This is not an ELF file.\n");
    return 0;
  }
  char ei_byte = 0;
  if (fread(&ei_byte, sizeof(ei_byte), 1, file) != 1) {
    perror("fread");
    return 0;
  }
  if (ei_byte == 0x01) {
    if (!init_header(head, "Class:", "ELF32"))
      return 0;
    bit = 32;
  } else if (ei_byte == 0x02) {
    if (!init_header(head, "Class:", "ELF64"))
      return 0;
    bit = 64;
  } else {
    fprintf(stderr, "This is not an ELF file.\n");
    return 0;
  }

  ei_byte = 0;
  if (fread(&ei_byte, sizeof(ei_byte), 1, file) != 1) {
    perror("fread");
    return 0;
  }
  if (ei_byte == 0x01) {
    if (!(head = append_field(head, "Data:", "little endian")))
      return 0;
  } else if (ei_byte == 0x02) {
    if (!(head = append_field(head, "Data:", "big endian")))
      return 0;
  } else {
    fprintf(stderr, "This is not an ELF file.\n");
    return 0;
  }

  ei_byte = 0;
  if (fread(&ei_byte, sizeof(ei_byte), 1, file) != 1) {
    perror("fread");
    return 0;
  }
  if (ei_byte == 0x01) {
    if (!(head = append_field(head, "Version:", "1 (current)")))
      return 0;
  } else {
    fprintf(stderr, "This is not an ELF file.\n");
    return 0;
  }

  ei_byte = 0x13;
  if (fread(&ei_byte, sizeof(ei_byte), 1, file) != 1) {
    perror("fread");
    return 0;
  }
  switch (ei_byte) {
  case 0x00:
    if (!(head = append_field(head, "OS/ABI:", "UNIX - System V")))
      return 0;
    break;
  case 0x01:
    if (!(head = append_field(head, "OS/ABI:", "HP-UX")))
      return 0;
    break;
  case 0x02:
    if (!(head = append_field(head, "OS/ABI:", "NetBSD")))
      return 0;
    break;
  case 0x03:
    if (!(head = append_field(head, "OS/ABI:", "Linux")))
      return 0;
    break;
  case 0x4:
    if (!(head = append_field(head, "OS/ABI:", "GNU Hurd")))
      return 0;
    break;
  case 0x05:
    if (!(head = append_field(head, "OS/ABI:", "Soloaris")))
      return 0;
    break;
  case 0x06:
    if (!(head = append_field(head, "OS/ABI:", "AIX (Monterey)")))
      return 0;
    break;
  case 0x08:
    if (!(head = append_field(head, "OS/ABI:", "IRIX")))
      return 0;
    break;
  case 0x09:
    if (!(head = append_field(head, "OS/ABI:", "FreeBSD")))
      return 0;
  case 0x0a:
    if (!(head = append_field(head, "OS/ABI:", "Tru64")))
      return 0;
    break;
  case 0x0b:
    if (!(head = append_field(head, "OS/ABI:", "Novell Modesto")))
      return 0;
    break;
  case 0x0c:
    if (!(head = append_field(head, "OS/ABI:", "OpenBSD")))
      return 0;
    break;
  case 0x0d:
    if (!(head = append_field(head, "OS/ABI:", "OpenVMS")))
      return 0;
    break;
  case 0x0e:
    if (!(head = append_field(head, "OS/ABI:", "NoonStp Kernel")))
      return 0;
    break;
  case 0x0f:
    if (!(head = append_field(head, "OS/ABI:", "AROS")))
      return 0;
    break;
  case 0x10:
    if (!(head = append_field(head, "OS/ABI:", "FenixOS")))
      return 0;
  case 0x11:
    if (!(head = append_field(head, "OS/ABI:", "Nuxi CloudABI")))
      return 0;
    break;
  case 0x12:
    if (!(head = append_field(head, "OS/ABI:", "Stratus Technologies OpenVOS")))
      return 0;
    break;
  default:
    fprintf(stderr, "This is not an ELF file.\n");
    return 0;
  }

  ei_byte = 0x13;
  if (fread(&ei_byte, sizeof(ei_byte), 1, file) != 1) {
    perror("fread");
    return 0;
  }
  if (ei_byte == 0x00) {
    if (!(head = append_field(head, "ABI Version:", "0")))
      return 0;
  } else {
    fprintf(stderr, "This is not an ELF file.\n");
    return 0;
  }

  return bit;
}
