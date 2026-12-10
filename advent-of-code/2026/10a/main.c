#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N_QUEUE 32
#define N_LINE 128
#define N_BOARD 8
#define H_BOARD 64
#define N_ROBOT 16

typedef struct {
  int y;
  int x;
} Tuple2;

typedef struct {
  int y;
  int x;
  int z;
} Tuple3;

int ***parse_boards(int *boardAmount, Tuple2 **boardDimensions,
                    int **positionAmount, Tuple2 ***startPositions,
                    Tuple2 ***endPositions) {
  char line[N_LINE];

  int i = 0; // board
  int j = 0; // row in board
  int s = 0; // start
  int e = 0; // end

  int ***board = malloc(sizeof(*board) * N_BOARD);
  int *positions = malloc(sizeof(*board) * N_BOARD);
  Tuple2 *dimensions = malloc(sizeof(*dimensions) * N_BOARD);
  Tuple2 **start = malloc(sizeof(*start) * N_BOARD);
  Tuple2 **end = malloc(sizeof(*end) * N_BOARD);

  board[i] = malloc(sizeof(*board[i]) * H_BOARD);
  start[i] = malloc(sizeof(*start[i]) * N_ROBOT);
  end[i] = malloc(sizeof(*end[i]) * N_ROBOT);

  while (fgets(line, sizeof(line), stdin)) {
    const int n = strlen(line) - 1;

    // If we're starting a new board:
    if (j == 0) {
      // Save board width
      dimensions[i].x = n;
    }

    // If we're ending a board:
    if (n == 0) {
      // Save board height/position amount
      dimensions[i].y = j;
      positions[i] = s; // e == s

      // Resize board/positions according to board height/robot amount
      board[i] = realloc(board[i], sizeof(*board[i]) * j);
      start[i] = realloc(start[i], sizeof(*start[i]) * s);
      end[i] = realloc(end[i], sizeof(*end[i]) * e);

      // Switch to next board
      i += 1;
      j = 0;
      s = 0;
      e = 0;
      board[i] = malloc(sizeof(*board[i]) * H_BOARD);
      start[i] = malloc(sizeof(*start[i]) * N_ROBOT);
      end[i] = malloc(sizeof(*end[i]) * N_ROBOT);

      continue;
    }

    board[i][j] = malloc(sizeof(*board[i][j]) * n);
    for (int k = 0; k < n; ++k) {
      switch (line[k]) {
      case '@':
        start[i][s++] = (Tuple2){j, k};
        board[i][j][k] = 1;
        break;
      case 'S':
        end[i][e++] = (Tuple2){j, k};
        board[i][j][k] = 1;
        break;
      case '#':
        board[i][j][k] = 0;
        break;
      case '.':
        board[i][j][k] = 1;
        break;
      }
    }

    j += 1;
  }

  // Run the block inside (n == 0)
  dimensions[i].y = j;
  positions[i] = s;
  board[i] = realloc(board[i], sizeof(*board[i]) * j);
  start[i] = realloc(start[i], sizeof(*start[i]) * s);
  end[i] = realloc(end[i], sizeof(*end[i]) * e);
  i += 1;

  // Shorten the arrays to the actual amount of boards
  dimensions = realloc(dimensions, sizeof(*dimensions) * i);
  board = realloc(board, sizeof(*board) * i);
  positions = realloc(positions, sizeof(*positions) * i);
  start = realloc(start, sizeof(*start) * i);
  end = realloc(end, sizeof(*end) * i);

  *boardDimensions = dimensions;
  *boardAmount = i;
  *positionAmount = positions;
  *startPositions = start;
  *endPositions = end;

  return board;
}

void free_boards(int ***board, Tuple2 *boardDimensions, int *positionAmount,
                 Tuple2 **startPositions, Tuple2 **endPositions,
                 const int boardAmount) {
  for (int i = 0; i < boardAmount; ++i) {
    for (int j = 0; j < boardDimensions[i].y; ++j) {
      free(board[i][j]);
    }
    free(board[i]);
    free(startPositions[i]);
    free(endPositions[i]);
  }
  free(board);
  free(boardDimensions);
  free(positionAmount);
  free(startPositions);
  free(endPositions);
}

int solve_subboard(int **board, const Tuple2 startPosition,
                   const Tuple2 endPosition, int **costs, Tuple3 *queue) {
  int q = 0;
  queue[q++] = (Tuple3){startPosition.y, startPosition.x, 0};

  while (q != 0) {
    const Tuple3 item = queue[--q];
    for (int i = -1; i <= 1; ++i) {
      for (int j = abs(i) - 1; j <= 1 - abs(i); ++j) {
        if (i == 0 && j == 0) {
          continue;
        }

        const int y = item.y + i;
        const int x = item.x + j;
        const int cost = item.z + 1;

        if (!board[y][x]) {
          continue;
        }

        if (cost >= costs[y][x]) {
          continue;
        }
        costs[y][x] = cost;

        if (y == endPosition.y && x == endPosition.x) {
          continue;
        }

        queue[q++] = (Tuple3){y, x, cost};
      }
    }
  }

  return costs[endPosition.y][endPosition.x];
}

int solve_board(int **board, const Tuple2 boardDimensions,
                const int positionAmount, const Tuple2 *startPositions,
                const Tuple2 *endPositions, Tuple3 *queue) {
  int **costs = malloc(sizeof(*costs) * boardDimensions.y);
  for (int i = 0; i < boardDimensions.y; ++i) {
    costs[i] = malloc(sizeof(*costs[i]) * boardDimensions.x);
    for (int j = 0; j < boardDimensions.x; ++j) {
      costs[i][j] = INT_MAX;
    }
  }

  int result = 0;
  for (int i = 0; i < positionAmount; ++i) {
    result +=
        solve_subboard(board, startPositions[i], endPositions[i], costs, queue);
  }

  for (int i = 0; i < boardDimensions.y; ++i) {
    free(costs[i]);
  }
  free(costs);

  return result;
}

long solve_boards(int ***board, const Tuple2 *boardDimensions,
                  const int *positionAmount, Tuple2 **startPositions,
                  Tuple2 **endPositions, const int boardAmount) {
  Tuple3 *queue = malloc(sizeof(*queue) * N_QUEUE);
  long result = 1;

  for (int i = 0; i < boardAmount; ++i) {
    result *= solve_board(board[i], boardDimensions[i], positionAmount[i],
                          startPositions[i], endPositions[i], queue);
  }

  free(queue);

  return result;
}

int main(void) {
  int boardAmount = 0;
  Tuple2 *boardDimensions;
  int *positionAmount;
  Tuple2 **startPositions;
  Tuple2 **endPositions;
  int ***board = parse_boards(&boardAmount, &boardDimensions, &positionAmount,
                              &startPositions, &endPositions);

  const long result = solve_boards(board, boardDimensions, positionAmount,
                                   startPositions, endPositions, boardAmount);
  printf("%ld\n", result);

  free_boards(board, boardDimensions, positionAmount, startPositions,
              endPositions, boardAmount);
}
