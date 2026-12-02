#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

int solve() {
  char line[1024];
  fgets(line, sizeof(line), stdin);
  const size_t n = strlen(line) - 1;

  int result = 6 * n;

  for (size_t i = 0; i < n; ++i) {
    switch (line[i]) {
    case 'o':
      result -= (result + 5) % 6;
      break;
    case 'y':
      result -= (result + 4) % 6;
      break;
    case 'g':
      result -= (result + 3) % 6;
      break;
    case 'b':
      result -= (result + 2) % 6;
      break;
    case 'v':
      result -= (result + 1) % 6;
      break;
    case 'r':
      result -= (result + 0) % 6;
      break;
    }
  }

  return result;
}

int main(void) {
  const int result = solve();
  printf("%d\n", result);
}
