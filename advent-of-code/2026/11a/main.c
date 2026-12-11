#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N_LINE 64

long extract_num(const char line[N_LINE], const int i, const int j) {
  const int n = j - i;

  char *tmp = malloc(sizeof(*line) * (n + 1));
  strncpy(tmp, line + i, n);
  tmp[n] = '\0';

  const long num = atol(tmp);
  free(tmp);

  return num;
}

int next_space(const char line[N_LINE], int i, const int n) {
  while (i < n && line[i] != ' ') {
    ++i;
  }

  return i;
}

long solve_line(const char line[N_LINE], const long acc) {
  const int n = strlen(line) - 1;

  int i = 6;
  int sign;
  long num1;

  if (line[i] == 'a') {
    sign = 1;

    i += 6;
    const int j = next_space(line, i, n);
    num1 = extract_num(line, i, j);

    i = j + 8;
  } else {
    sign = 0;

    const int j = next_space(line, i, n);
    num1 = extract_num(line, i, j);

    i = j + 14;
  }

  if (i < n) {
    const int greater = line[i] == '>';

    i += 2;
    const long num2 = atol(line + i);

    if ((greater && acc <= num2) || (!greater && acc >= num2)) {
      return acc;
    }
  }

  return sign ? num1 + acc : num1 - acc;
}

long solve_lines(void) {
  char line[N_LINE];
  long acc = 2026;

  while (fgets(line, sizeof(line), stdin)) {
    acc = solve_line(line, acc);
  }

  return acc;
}

int main(void) {
  const long result = solve_lines();
  printf("%ld\n", result);
}
