#include "uthash.h"
#include <stdio.h>

typedef struct {
  char *key;
  char *child1;
  char *child2;
  int x;
  int y;
  UT_hash_handle hh;
} Entry;

typedef struct {
  int x;
  int y;
} Coordinates;

Entry *parse(void) {
  Entry *users = NULL;
  char line[64];

  while (fgets(line, sizeof(line), stdin)) {
    const size_t n = strlen(line) - 1;
    int i = 0;

    Entry *tmp = calloc(1, sizeof(*tmp));

    // Go to the first space
    while (line[i] != ' ')
      ++i;

    // Copy the line until the first space
    tmp->key = malloc(sizeof(*tmp->key) * 16);
    tmp->key[i] = '\0';
    strncpy(tmp->key, line, i);

    i += 4;

    if (line[i] == 'b') {
      // We're between child1 and child2
      i += 8;

      // Jump over child1, save old position to copy child1's key
      const int j = i;
      while (line[i] != ' ')
        ++i;

      tmp->child1 = malloc(sizeof(*tmp->child1) * 16);
      strncpy(tmp->child1, line + j, i - j);
      tmp->child1[i - j] = '\0';

      i += 5;

      // The rest of the string is child2
      tmp->child2 = malloc(sizeof(*tmp->child2) * 16);
      strncpy(tmp->child2, line + i, n - i);
      tmp->child2[n - i] = '\0';
    } else if (line[i] == 'a') {
      // We're at the given coordinates x, y
      i += 3;

      // Jump over x, save old position
      const int j = i;
      while (line[i] != ',')
        ++i;

      char *num = malloc(sizeof(*num) * 16);
      strncpy(num, line + j, i - j);
      num[i - j] = '\0';
      tmp->x = atoi(num);
      free(num);

      i += 1;

      // There are no numbers after x, parse everything after x.
      tmp->y = atoi(line + i);
    } else {
      // We're x, y away from child1
      // Jump over x, save old position
      const int j = i;
      while (line[i] != ',')
        ++i;

      char *num = malloc(sizeof(*num) * 16);
      strncpy(num, line + j, i - j);
      num[i - j] = '\0';
      tmp->x = atoi(num);
      free(num);

      i += 1;

      // There are no numbers after x, parse everything after x.
      tmp->y = atoi(line + i);

      // Jump over y
      while (line[i] != ' ')
        ++i;

      i += 6;

      // The rest of the line is reserved for child1
      tmp->child1 = malloc(sizeof(*tmp->child1) * 16);
      strncpy(tmp->child1, line + i, n - i);
      tmp->child1[n - i] = '\0';
    }

    HASH_ADD_STR(users, key, tmp);
  }

  return users;
}

Coordinates solve_rec(const Entry *users, const Entry *tmp) {
  if (!tmp) {
    return (Coordinates){0, 0};
  }

  Entry *next = NULL;
  int x;
  int y;

  if (tmp->child2 != NULL) {
    // Between child1 and child2
    HASH_FIND_STR(users, tmp->child1, next);
    const Coordinates child1 = solve_rec(users, next);

    HASH_FIND_STR(users, tmp->child2, next);
    const Coordinates child2 = solve_rec(users, next);

    x = (child1.x + child2.x) / 2;
    y = (child1.y + child2.y) / 2;
  } else if (tmp->child1 != NULL) {
    // x, y from child1
    HASH_FIND_STR(users, tmp->child1, next);
    const Coordinates child1 = solve_rec(users, next);

    x = child1.x + tmp->x;
    y = child1.y + tmp->y;
  } else {
    // x, y are given
    x = tmp->x;
    y = tmp->y;
  }

  return (Coordinates){x, y};
}

Coordinates solve(const Entry *users) {
  Entry *tmp = NULL;
  HASH_FIND_STR(users, "SHOVEL", tmp);
  return solve_rec(users, tmp);
}

void free_users(Entry *users) {
  Entry *current, *tmp;

  HASH_ITER(hh, users, current, tmp) {
    HASH_DEL(users, current);

    free(current->key);
    free(current->child1);
    free(current->child2);
    free(current);
  }
}

int main(void) {
  Entry *users = parse();
  const Coordinates result = solve(users);
  printf("%d,%d\n", result.x, result.y);

  free_users(users);
}
