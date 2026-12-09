#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int get_line(FILE *, unsigned char **);
void check_line(const char *, size_t, const unsigned char *);

int main(int argc, char *argv[]) {
  if (argc != 3) {
    printf("Usage: my-grep 'word' 'filename'\n");
    return EXIT_FAILURE;
  }
  FILE *file = fopen(argv[2], "rb");
  if (!file) {
    perror("my-grep: fopen");
    return EXIT_FAILURE;
  }
  unsigned char *line_buff = NULL;
  int status;
  while ((status = get_line(file, &line_buff)) == 1) {
    check_line(argv[1], strlen(argv[1]), line_buff);

    free(line_buff);
    line_buff = NULL;
  }
  if (status == -1) {
    free(line_buff);
    line_buff = NULL;
    fclose(file);
    return EXIT_FAILURE;
  }
  free(line_buff);
  line_buff = NULL;

  fclose(file);
  return 0;
}

int get_line(FILE *file, unsigned char **line_buff) {
  size_t count = 0, maxcline = 64;
  unsigned char ch;
  unsigned char *new_buff;
  *line_buff = calloc(maxcline, sizeof(**line_buff));
  if (!(*line_buff)) {
    perror("my-grep: calloc");
    return -1;
  }

  while (fread(&ch, sizeof ch, 1, file) == 1) {
    if (count == maxcline) {
      new_buff = realloc(*line_buff, maxcline += 64);
      if (!new_buff) {
        perror("my-grep: realloc");
        return -1;
      }
      *line_buff = new_buff;
    }
    (*line_buff)[count] = ch;
    ++count;
    if (ch == '\n') {
      if (count == maxcline) {
        new_buff = realloc(*line_buff, maxcline + 1);
        if (!new_buff) {
          perror("my-grep: realloc");
          return -1;
        }
        *line_buff = new_buff;
      }
      (*line_buff)[count] = '\0';
      return 1;
    }
  }
  if (ferror(file)) {
    perror("my-grep: ferror");
    return -1;
  }
  if (count) {
    if (count == maxcline) {
      new_buff = realloc(*line_buff, maxcline + 1);
      if (!new_buff) {
        perror("my-grep: realloc");
        return -1;
      }
      *line_buff = new_buff;
    }
    (*line_buff)[count] = '\0';
    return 1;
  }
  return 0;
}

void check_line(const char *word, size_t word_len, const unsigned char *line) {

  unsigned int count = 0;

  while (line[count] != '\n' && line[count] != '\0') {

    if (strncmp((const char *)(line + count), word, word_len) == 0) {
      printf("%s", line);

      break;
    }

    ++count;
  }
}
