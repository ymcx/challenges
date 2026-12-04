#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int solve_line(const char *line, const int n) {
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
  char *text = malloc(sizeof(*text) * 32768);
  int textSize = 0;
  char line[16];

  while (fgets(line, sizeof(line), stdin)) {
    const int lineSize = strlen(line) - 1;
    strncpy(text + textSize, line, lineSize);
    textSize += lineSize;
  }

  return solve_line(text, textSize);
}

int main(void) {
  const int result = solve();
  printf("%d\n", result);
}
