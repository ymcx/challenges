#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int **parse(size_t *mapSize) {
  char line[1024];
  fgets(line, sizeof(line), stdin);
  const size_t n = strlen(line) - 1;
  *mapSize = n;

  int **map = malloc(sizeof(*map) * n);
  for (size_t i = 0; i < n; ++i) {
    map[i] = malloc(sizeof(*map[i]) * n);
  }

  for (size_t i = 0; i < n; ++i) {
    for (size_t j = 0; j < n; ++j) {
      map[i][j] = line[j] == '#';
    }

    if (!fgets(line, sizeof(line), stdin)) {
      break;
    }
  }

  return map;
}

int solve(int **map, size_t mapSize) {
  int result = 0;

  for (int r = 1; r < mapSize; ++r) {
    for (int t = 0; t < r; ++t) {
      for (int i = 0; i < mapSize - r; ++i) {
        for (int j = 0; j < mapSize - r; ++j) {
          result += map[i + t][j] && map[i + r - t][j + r] &&
                    map[i + r][j + t] && map[i][j + r - t];
        }
      }
    }
  }

  return result;
}

int main(void) {
  size_t mapSize = 0;
  int **map = parse(&mapSize);

  const int result = solve(map, mapSize);
  printf("%d\n", result);

  for (size_t i = 0; i < mapSize; ++i) {
    free(map[i]);
  }
  free(map);
}
