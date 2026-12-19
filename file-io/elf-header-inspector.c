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
  return head;
}

struct header *append_field(struct header *head, char *field_n, char *value_n) {
  head->next = calloc(1, sizeof(struct header));
  if (!head->next) {
    perror("calloc");
    return NULL;
  }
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
  return head->next;
}

int validate_elf(FILE *file, struct header *head) {
  validate_e_ident(file, head);
  return 1;
}

int validate_e_ident(FILE *file, struct header *head) {
  uint32_t ei_mag = 0x464c457f;
  uint32_t ei_mag_cmp = 0;
  if (fread(&ei_mag_cmp, sizeof(ei_mag_cmp), 1, file) != 1) {
    perror("fread");
    return 0;
  }
  return 64;
}
