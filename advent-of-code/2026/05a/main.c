#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void parse(int app[3], int mul[3], int div[3], int rep[3][2], int *appSize,
           int *mulSize, int *divSize, int *repSize) {
  char line[64];
  fgets(line, sizeof(line), stdin);
  const int n = strlen(line) - 1;

  int a = 0;
  int m = 0;
  int d = 0;
  int r = 0;

  div[d++] = 10; // bksp

  int i = 1;
  while (i < n) {
    switch (line[i]) {
    case 'b':
      i += 7;
      continue;
    case 'o':
      i += 6;
      continue;
    case '*':
      mul[m++] = line[i + 1] - '0';
      i += 5;
      continue;
    case '/':
      div[d++] = line[i + 1] - '0';
      i += 5;
      continue;
    }

    switch (line[i + 1]) {
    case ']':
      app[a++] = line[i] - '0';
      i += 4;
      continue;
    case '-':
      rep[r][0] = line[i] - '0';
      rep[r++][1] = line[i + 3] - '0';
      i += 7;
      continue;
    }
  }

  *appSize = a;
  *mulSize = m;
  *divSize = d;
  *repSize = r;
}

int reverse(int number) {
  int new = 0;
  while (number > 0) {
    const int digit = number % 10;
    new = new * 10 + digit;
    number /= 10;
  }
  return new;
}

int octal(int number) {
  int new = 0;
  while (number > 0) {
    const int digit = number % 8;
    new = new * 10 + digit;
    number /= 8;
  }
  return reverse(new);
}

int replace(int number, const int from, const int to) {
  int new = 0;
  while (number > 0) {
    const int digit = number % 10 == from ? to : number % 10;
    new = new * 10 + digit;
    number /= 10;
  }
  return reverse(new);
}

int solve(const int app[3], const int mul[3], const int div[3],
          const int rep[3][2], const int appSize, const int mulSize,
          const int divSize, const int repSize) {
  const int n = 1000;
  int *curr = calloc(n, sizeof(*curr));
  int *next = calloc(n, sizeof(*next));

  for (int a = 0; a < appSize; ++a) {
    curr[app[a]] = 1;
    next[app[a]] = 1;
  }
  for (int r = 0; r < repSize; ++r) {
    if (rep[r][0] == 0) {
      curr[rep[r][1]] = 1;
      next[rep[r][1]] = 1;
    }
  }

  for (int j = 1; j < 3; ++j) {
    for (int i = 0; i < n; ++i) {
      if (curr[i] == 0) {
        continue;
      }

      for (int a = 0; a < appSize; ++a) {
        next[i * 10 + app[a]] = 1;
      }
      for (int m = 0; m < mulSize; ++m) {
        next[i * mul[m]] = 1;
      }
      for (int d = 0; d < divSize; ++d) {
        next[i / div[d]] = 1;
      }
      for (int r = 0; r < repSize; ++r) {
        next[replace(i, rep[r][0], rep[r][1])] = 1;
      }
      next[octal(i)] = 1;
    }

    memcpy(curr, next, n);
  }

  int result = 0;
  for (int i = 0; i < n; ++i) {
    result += next[i] * i;
  }

  free(curr);
  free(next);

  return result;
}

int main(void) {
  int app[3] = {0, 0, 0};
  int mul[3] = {0, 0, 0};
  int div[3] = {0, 0, 0};
  int rep[3][2] = {{0, 0}, {0, 0}, {0, 0}};
  int appSize = 0;
  int mulSize = 0;
  int divSize = 0;
  int repSize = 0;
  parse(app, mul, div, rep, &appSize, &mulSize, &divSize, &repSize);

  const int result =
      solve(app, mul, div, rep, appSize, mulSize, divSize, repSize);
  printf("%d\n", result);
}
