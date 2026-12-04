#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int find_squares(char **map, int line, int col, int lines);
int is_square(char **map, int line, int col1, int col2, int lines);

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
  for (int i = 0; i < lines; i++) {
    length = strlen(map[i]);
    for (int j = 0; j < length; j++) {
      if (map[i][j] == '#') {
        int diff = find_squares(map, i, j, lines);
        printf("%d\n", diff);
        total += diff;
      }
    }
  }
  printf("Part1: %d\n", total);

  return 0;
}

int find_squares(char **map, int line, int col, int lines) {
  int count = 0;
  for (int i = col + 1; i < (strlen(map[line])); i++) {
    if (map[line][i] == '#') {
      count += is_square(map, line, col, i, lines);
    }
  }

  return count;
}

int is_square(char **map, int line, int col1, int col2, int lines) {
  int line2 = line + (col2 - col1);
  if (line2 >= lines)
    return 0;
  if (map[line2][col1] == '#' && map[line2][col2] == '#') {
    return 1;
  }
  return 0;
}
