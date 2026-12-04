#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int solve_line(const char *line) {
  const int n = strlen(line) - 1;

  for (int w = 1; w < n; ++w) {
    char *memory = malloc(sizeof(*memory) * w);
    strncpy(memory, line, w);

    int acceptable = 1;
    for (int i = w; i < n; ++i) {
      if (memory[i % w] == line[i] || line[i] == '?') {
        continue;
      }

      if (memory[i % w] == '?') {
        memory[i % w] = line[i];
        continue;
      }

      acceptable = 0;
      break;
    }

    free(memory);

    if (acceptable) {
      return w;
    }
  }

  return n;
}

int solve() {
  int result = 0;
  char line[16];

  while (fgets(line, sizeof(line), stdin)) {
    result += solve_line(line);
  }

  return result;
}

int main(void) {
  int result = solve();
  printf("%d\n", result);
}
