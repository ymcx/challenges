#include <stdio.h>
#include <string.h>

int solve() {
  char line[1024];
  fgets(line, sizeof(line), stdin);
  const size_t n = strlen(line) - 1;

  int min = 5;
  int max = 0;
  for (size_t i = 0; i < n && (min != 0 || max != 5); ++i) {
    switch (line[i]) {
    case 'o':
      min = 0;
      break;
    case 'y':
      min = min > 1 ? 1 : min;
      max = max < 1 ? 1 : max;
      break;
    case 'g':
      min = min > 2 ? 2 : min;
      max = max < 2 ? 2 : max;
      break;
    case 'b':
      min = min > 3 ? 3 : min;
      max = max < 3 ? 3 : max;
      break;
    case 'v':
      min = min > 4 ? 4 : min;
      max = max < 4 ? 4 : max;
      break;
    case 'r':
      max = 5;
      break;
    }
  }

  return 6 * n - (max - min);
}

int main(void) {
  const int result = solve();
  printf("%d\n", result);
}
