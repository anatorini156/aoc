#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int find_squares(char **map, int line, int col, int lines);
int is_square(char **map, int line1, int col1, int line2, int col2, int lines);

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("No input provided\n");
    return -1;
  }
  char *filepath = argv[1];
  FILE *file_handle = fopen(filepath, "r");

  size_t line_length = 8000;
  char *line_buffer = malloc(sizeof(char) * line_length);

  size_t max_lines = 200;
  char **map = calloc(max_lines, sizeof(char *));
  for (int i = 0; i < max_lines; i++) {
    map[i] = calloc(line_length, sizeof(char));
  }
  int length = 0;
  int lines = 0;

  int trees = 0;
  int grass = 0;

  while (getline(&line_buffer, &line_length, file_handle) != -1) {
    length = strlen(line_buffer);
    memcpy(map[lines], line_buffer, (sizeof(char) * length - 1));
    map[lines][length] = 0;
    for (int i = 0; i < length - 1; i++) {
      if (line_buffer[i] == '#')
        trees++;
      else
        grass++;
    }
    lines++;
  }
  int total = 0;

  for (int line = 0; line < lines; line++) {
    printf("Line %d\n", line);
    length = strlen(map[line]);
    for (int col = 0; col < length; col++) {
      if (map[line][col] == '#') {
        total += find_squares(map, line, col, lines);
      }
    }
  }
  printf("Part2: %d\n", total);

  return 0;
}

int find_squares(char **map, int line, int col, int lines) {
  printf("\tChecking[%d][%d]\n", line, col);
  int count = 0;
  int len = 0;
  for (int line2 = line; line2 < lines; line2++) {
    len = strlen(map[line2]);
    for (int col2 = col; col2 < len; col2++) {
      if (line == line2 && col == col2)
        continue;
      if (map[line2][col2] == '#') {
        printf("\t\tPotential [%d][%d] -> [%d][%d]\n", line, col, line2, col2);
        count += is_square(map, line, col, line2, col2, lines);
      }
    }
  }

  return count;
}

/**
 * Input is a map + 2 sets of coordinates on it, for points A and B
 * The form a straight line segment of some vector [x,y].
 *
 * Because of the map traversal logic, B will always have higher-or-equal
 * coordinates
 *
 * Valid values for coordinates are positive integers, negatives are off the map
      - .#... [0,1] <-- A
      - ....# [1,4] <-- B
      - ..... A -> B is [1,3], y=1, x=3
      - #.... [3,0] <-- C
      - ...#. [4,3] <-- D

      A -> C is [3,-1] = [x,-y]
      B -> D is [3,-1] = [x,-y]
 */
int is_square(char **map, int lineA, int colA, int lineB, int colB, int lines) {
  int y = lineB - lineA;
  int x = colB - colA;
  // For X==0 this is a straight down edge
  //  in that case, there must also be a straight right or right-down edge
  //  in the same square, and it will be picked up by another iteration.
  //  Skip it to avoid double counting that square.
  if (x == 0)
    return 0;

  int lineC = lineA + x;
  int lineD = lineB + x;
  int colC = colA - y;
  int colD = colB - y;

  if (lineC >= lines || lineD >= lines)
    return 0;
  if (colC >= strlen(map[lineC]) || colD >= strlen(map[lineD]))
    return 0;

  if (map[lineC][colC] == '#' && map[lineD][colD] == '#') {
    printf("\t\t\t\t Match [%d][%d] [%d][%d]\n", lineC, colC, lineD, colD);
    return 1;
  }

  return 0;
}
