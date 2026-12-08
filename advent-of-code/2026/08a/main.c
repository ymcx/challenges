#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void parse(char seed[16], int *start, int *length) {
  char line[32];

  fgets(line, sizeof(line), stdin);
  const int n = strlen(line) - 1;
  strncpy(seed, line + 6, n - 6);
  seed[n] = '\0';

  fgets(line, sizeof(line), stdin);
  *start = atoi(line + 16);

  fgets(line, sizeof(line), stdin);
  *length = atoi(line + 17);
}

void build_line(char *line, int n, const int start, const int length) {
  for (int i = 0;; ++i) {
    for (int j = i; j >= 0; --j) {
      line[n++] = line[i + j];

      if (n == start + length) {
        return;
      }
    }
  }
}

char *solve(const char seed[16], const int start, const int length) {
  char *line = malloc(sizeof(*line) * (start + length + 1));
  int n = strlen(seed);
  strncpy(line, seed, n);
  build_line(line, n, start, length);

  char *result = malloc(sizeof(*result) * (length + 1));
  strncpy(result, line + start - 1, length);
  result[length] = '\0';
  free(line);

  return result;
}

int main(void) {
  char seed[16];
  int start = 0;
  int length = 0;
  parse(seed, &start, &length);

  char *result = solve(seed, start, length);
  printf("%s\n", result);
  free(result);
}
