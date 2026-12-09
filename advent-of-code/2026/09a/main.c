#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int get_int(const char c) {
  switch (c) {
  default:
    return 0;
  case '#':
    return 1;
  case '|':
    return 2;
  case '-':
    return 3;
  case 'F':
    return 5;
  case '7':
    return 7;
  case 'L':
    return 11;
  case 'J':
    return 13;
  }
}

int **parse(size_t *boardSize) {
  char line[256];

  fgets(line, sizeof(line), stdin);
  const size_t n = strlen(line) - 1;
  *boardSize = n;

  int **board = malloc(sizeof(*board) * n);
  for (size_t i = 0; i < n; ++i) {
    board[i] = malloc(sizeof(*board[i]) * n);
  }

  size_t i = 0;
  do {
    for (size_t j = 0; j < n; ++j) {
      board[i][j] = get_int(line[j]);
    }
    ++i;
  } while (fgets(line, sizeof(line), stdin));

  return board;
}

int get_piece(int **board, const size_t boardSize, const size_t i,
              const size_t j) {
  const int n = boardSize - 1;

  const int u = i != 0 ? board[i - 1][j] : get_int('#');
  const int d = i != n ? board[i + 1][j] : get_int('#');
  const int l = j != 0 ? board[i][j - 1] : get_int('#');
  const int r = j != n ? board[i][j + 1] : get_int('#');

  const int mu = u == get_int('|') || u == get_int('F') || u == get_int('7');
  const int md = d == get_int('|') || d == get_int('J') || d == get_int('L');
  const int ml = l == get_int('-') || l == get_int('L') || l == get_int('F');
  const int mr = r == get_int('-') || r == get_int('J') || r == get_int('7');

  const int cu = mu || u == get_int('.');
  const int cd = md || d == get_int('.');
  const int cl = ml || l == get_int('.');
  const int cr = mr || r == get_int('.');

  if (mu + md + ml + mr == 2) {
    if (mu && md)
      return get_int('|');
    if (ml && mr)
      return get_int('-');
    if (mu && ml)
      return get_int('J');
    if (md && mr)
      return get_int('F');
    if (mu && mr)
      return get_int('L');
    if (md && ml)
      return get_int('7');
  }

  if (cu + cd + cl + cr == 2) {
    if (cu && cd)
      return get_int('|');
    if (cl && cr)
      return get_int('-');
    if (cu && cl)
      return get_int('J');
    if (cd && cr)
      return get_int('F');
    if (cu && cr)
      return get_int('L');
    if (cd && cl)
      return get_int('7');
  }

  return get_int('.');
}

void reconstruct(int **board, const size_t boardSize) {
  int updated = 1;

  while (updated) {
    updated = 0;
    for (size_t i = 0; i < boardSize; ++i) {
      for (size_t j = 0; j < boardSize; ++j) {
        if (board[i][j] != get_int('.')) {
          continue;
        }

        const int piece = get_piece(board, boardSize, i, j);
        if (piece == get_int('.')) {
          continue;
        }

        board[i][j] = piece;
        updated = 1;
      }
    }
  }
}

long solve(int **board, const size_t boardSize) {
  long result = 0;

  for (size_t i = 0; i < boardSize; ++i) {
    for (size_t j = 0; j < boardSize; ++j) {
      const int pf = board[i][j] != get_int('#') ? board[i][j] : 0;
      result += pf * (1 + i + j * 1000);
    }
  }

  return result;
}

int main(void) {
  size_t boardSize = 0;
  int **board = parse(&boardSize);

  reconstruct(board, boardSize);

  const long result = solve(board, boardSize);
  printf("%ld\n", result);

  for (size_t i = 0; i < boardSize; ++i) {
    free(board[i]);
  }
  free(board);
}
