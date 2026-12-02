#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int input_to_pos(int input) {
  switch (input) {
  case 'r':
    return 0;
  case 'o':
    return 1;
  case 'y':
    return 2;
  case 'g':
    return 3;
  case 'b':
    return 4;
  case 'v':
    return 5;
  }
  return -1;
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("No input provided\n");
    return -1;
  }
  char *filepath = argv[1];
  FILE *file_handle = fopen(filepath, "r");

  size_t line_length = 100;
  size_t max_digits = 4;
  char *line_buffer = malloc(sizeof(char) * line_length);
  char *conversion_buffer = malloc(sizeof(char) * max_digits);

  // The waypoints appear in a repeating pattern of six colors: red (r), orange
  // (o), yellow (y), green (g), blue (b), and violet (v). The robot starts at a
  // red waypoint. So, the first few waypoints look like this:
  int map[] = {'r', 'o', 'y', 'g', 'b', 'v'};
  size_t map_size = 6;
  int robot_position = 0;
  char input;
  int input_pos = -1;
  int traveled = 0;
  int step = 0;
  printf("Test %d\n", (-1) % 6);

  while (1) {
    input = fgetc(file_handle);
    if (input == EOF)
      break;
    input_pos = input_to_pos(input);
    if (input_pos == -1)
      continue;
    printf("I: %c %d ", input, input_pos);
    step = (6 + input_pos - robot_position) % 6;
    if (step == 0)
      step = 6;
    printf("Step: %d -> %d (%d)\n", robot_position, input_pos, step);
    robot_position = input_pos;
    traveled += step;
  }

  fclose(file_handle);
  printf("Part1: %d\n", traveled);
  return 0;
}
