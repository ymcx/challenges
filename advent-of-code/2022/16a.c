#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int get_valve(char *valve) { return (valve[0] - 'A') * 26 + (valve[1] - 'A'); }

void parse(int *size, int *start, int connections[64][8], int flows[64]) {
  char line[1024];
  int vtoi[get_valve("ZZ")];

  int i = 0;
  while (fgets(line, sizeof(line), stdin)) {
    int valve = get_valve(line + 6);
    vtoi[valve] = i;
    if (valve == get_valve("AA")) {
      *start = i;
    }

    int flow = atoi(line + 23);
    flows[i] = flow;

    int j = 0;
    int k_start = 48 + (line[48] == ' ') + (line[49] == ' ') * 2;
    for (int k = k_start; k < strlen(line); k += 4) {
      connections[i][j++] = get_valve(line + k);
    }
    connections[i][j] = -1;

    ++i;
  }

  for (int j = 0; j < i; ++j) {
    for (int k = 0; connections[j][k] != -1; ++k) {
      connections[j][k] = vtoi[connections[j][k]];
    }
  }

  *size = i;
}

void floyd_warshall(int size, int dist[64][64], int connections[64][8]) {
  for (int i = 0; i < size; ++i) {
    for (int j = 0; j < size; ++j) {
      dist[i][j] = i == j ? 0 : 1000;
    }
  }

  for (int i = 0; i < size; ++i) {
    for (int j = 0; connections[i][j] != -1; ++j) {
      int c = connections[i][j];
      dist[i][c] = 1;
      dist[c][i] = 1;
    }
  }

  for (int i = 0; i < size; ++i) {
    for (int j = 0; j < size; ++j) {
      for (int k = 0; k < size; ++k) {
        if (dist[j][i] + dist[i][k] < dist[j][k]) {
          dist[j][k] = dist[j][i] + dist[i][k];
        }
      }
    }
  }
}

typedef struct {
  int positionCount;
  int relevantCount;
  int maskCount;
  int positionValve[16 + 1];
  int relevantValve[16];
  int relevantFlow[16];
  int relevantPosition[16];
  int dist[64][64];
  uint16_t *memo;
} Solver;

int search(Solver *solver, int position, int time, int mask) {
  size_t index =
      (((size_t)time * solver->positionCount + position) * solver->maskCount) +
      mask;
  uint16_t *memo = &solver->memo[index];

  if (*memo != UINT16_MAX) {
    return *memo;
  }

  int best = 0;

  for (int i = 0; i < solver->relevantCount; ++i) {
    if (mask & (1 << i)) {
      continue;
    }

    int valve = solver->relevantValve[i];
    int remaining =
        time - solver->dist[solver->positionValve[position]][valve] - 1;
    if (remaining <= 0) {
      continue;
    }

    int reward =
        remaining * solver->relevantFlow[i] +
        search(solver, solver->relevantPosition[i], remaining, mask | (1 << i));
    if (reward > best) {
      best = reward;
    }
  }

  *memo = (uint16_t)best;
  return best;
}

int main(void) {
  int size = 0;
  int start = 0;
  int connections[64][8];
  int flows[64];
  parse(&size, &start, connections, flows);

  int dist[64][64];
  floyd_warshall(size, dist, connections);

  Solver solver;
  memcpy(solver.dist, dist, sizeof(dist));

  for (int i = 0; i < size; ++i) {
    if (flows[i] == 0) {
      continue;
    }

    solver.relevantValve[solver.relevantCount] = i;
    solver.relevantFlow[solver.relevantCount] = flows[i];
    solver.relevantCount += 1;
  }

  solver.positionCount = solver.relevantCount;
  solver.positionValve[0] = start;

  for (int i = 0; i < solver.relevantCount; ++i) {
    solver.relevantPosition[i] = i + 1;
    solver.positionValve[i + 1] = solver.relevantValve[i];
  }

  solver.maskCount = 1 << solver.relevantCount;
  size_t memoSize = (size_t)31 * solver.positionCount * solver.maskCount;
  solver.memo = malloc(memoSize * sizeof(*solver.memo));
  memset(solver.memo, 0xFF, memoSize * sizeof(*solver.memo));

  int startPosition = 0;
  for (int i = 0; i < solver.relevantCount; ++i) {
    if (solver.relevantValve[i] == start) {
      startPosition = solver.relevantPosition[i];
      break;
    }
  }

  printf("%d\n", search(&solver, startPosition, 30, 0));

  free(solver.memo);
}
