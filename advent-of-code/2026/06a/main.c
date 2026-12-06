#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// N^2 == amount of unique values
// N == sqrt(N^2)

// INPUT
#define N2 1681
#define N 41

// TEST
// #define N2 9
// #define N 3

typedef struct {
  int edge;
  int dist;
} Tuple;

void put(int edges[N2][4], const int a, const int b) {
  for (int i = 0; i < 4; ++i) {
    if (edges[a - 1][i] == -1) {
      edges[a - 1][i] = b - 1;
      return;
    }
  }
}

int get_value(const char *line, const int j) {
  const int value = atoi(line + j);
  return value == 2026 ? N2 : value;
}

void parse_edges(int edges[N2][4]) {
  char line[32];

  while (fgets(line, sizeof(line), stdin)) {
    const int n = strlen(line) - 1;

    int parent = 0;
    int j = 0;

    // There will be one 2026, which will be mapped to N2 to save space.
    // We're decreasing every value by 1, since the elements start from 1.
    for (int i = 0; i < n; ++i) {
      if (line[i] == '-') {
        line[i] = '\0';
        parent = get_value(line, j);
        j = i + 1;
      } else if (line[i] == ',') {
        line[i] = '\0';
        const int child = get_value(line, j);
        put(edges, child, parent);
        put(edges, parent, child);
        j = i + 1;
      }
    }

    const int child = get_value(line, j);
    put(edges, child, parent);
    put(edges, parent, child);
  }
}

void fill_dists(const int edges[N2][4], int dists[N][N], const int start) {
  Tuple queue[2048];
  int q = 0;

  queue[q++] = (Tuple){start, 0};

  while (q != 0) {
    const Tuple item = queue[--q];
    const int edge = item.edge;
    const int dist = item.dist;
    const int y = edge / N;
    const int x = edge % N;

    if (dist >= dists[y][x]) {
      continue;
    }
    dists[y][x] = dist;

    for (int i = 0; i < 4; ++i) {
      if (edges[edge][i] == -1) {
        break;
      }
      queue[q++] = (Tuple){edges[edge][i], dist + 1};
    }
  }
}

int solve(const int edges[N2][4]) {
  int dists[N][N];
  memset(dists, N, sizeof(dists));

  for (int i = 0; i < N2; ++i) {
    // If the vertex has two neighbors, it's one of the four corners.
    if (edges[i][1] != -1 && edges[i][2] == -1) {
      // Update dists so that it contains the shortest distance to every vertex
      // from any of the four corners.
      fill_dists(edges, dists, i);
    }
  }

  int dist = 0;
  int dist_index = 0;
  for (int i = 0; i < N2; ++i) {
    const int y = i / N;
    const int x = i % N;
    if (dists[y][x] > dist) {
      dist = dists[y][x];
      dist_index = i;
    }
  }

  // The vertex that is the furthest away from every corner is the center-most
  // vertex.
  return dist_index + 1;
}

int main(void) {
  int edges[N2][4];
  memset(edges, -1, sizeof(edges));
  parse_edges(edges);

  const int result = solve(edges);
  printf("%d\n", result);
}
