#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// const size_t MAX = 100; // TEST
const size_t MAX = 1000; // INPUT

void parse_frequencies(int frequencies[MAX]) {
  if (MAX == 1000) {
    char line[5];
    while (fgets(line, sizeof(line), stdin)) {
      const size_t i =
          (line[0] - '0') * 100 + (line[1] - '0') * 10 + (line[2] - '0');
      frequencies[i] += 1;
    }
  } else {
    char line[4];
    while (fgets(line, sizeof(line), stdin)) {
      const size_t i = (line[0] - '0') * 10 + (line[1] - '0');
      frequencies[i] += 1;
    }
  }
}

size_t solve(void) {
  int frequencies[MAX];
  memset(frequencies, 0, sizeof(frequencies));
  parse_frequencies(frequencies);

  int max_value[3] = {MAX, MAX, MAX};
  size_t max_index[3] = {0, 0, 0};

  for (size_t i = 0; i < MAX; ++i) {
    const int frequency = frequencies[i];

    if (frequency == 0) {
      continue;
    }

    if (max_value[0] > frequency) {
      max_value[2] = max_value[1];
      max_index[2] = max_index[1];
      max_value[1] = max_value[0];
      max_index[1] = max_index[0];
      max_value[0] = frequency;
      max_index[0] = i;
    }

    else if (max_value[1] > frequency) {
      max_value[2] = max_value[1];
      max_index[2] = max_index[1];
      max_value[1] = frequency;
      max_index[1] = i;
    }

    else if (max_value[2] > frequency) {
      max_value[2] = frequency;
      max_index[2] = i;
    }
  }

  return max_index[0] * max_index[1] * max_index[2];
}

int main(void) { printf("%zu\n", solve()); }
