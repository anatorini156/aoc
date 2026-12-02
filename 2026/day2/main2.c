#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int pos_to_input(int input) {
  switch (input) {
  case 0:
    return 'r';
  case 1:
    return 'o';
  case 2:
    return 'y';
  case 3:
    return 'g';
  case 4:
    return 'b';
  case 5:
    return 'v';
  }
  return -1;
}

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

int furthest_available_instruction(int pos, int *instructions,
                                   int instructions_size) {
  int furthest = -1;
  int furthest_distance = 0;
  int distance = -1;
  for (int i = 0; i < instructions_size; i++) {
    if (instructions[i] == 0)
      continue;
    distance = (i - pos + 6) % 6;
    if (distance == 0)
      distance = 6;
    if (distance > furthest_distance) {
      furthest_distance = distance;
      furthest = i;
    }
  }
  return furthest;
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

  int map[] = {'r', 'o', 'y', 'g', 'b', 'v'};
  int instruction_counts[] = {
      0, //'r',
      0, //'o',
      0, //'y',
      0, //'g',
      0, //'b',
      0, //'v'
  };
  size_t map_size = 6;
  int robot_position = 0;
  char input;
  int input_pos = -1;
  int traveled = 0;
  int step = 0;

  while (1) {
    input = fgetc(file_handle);
    if (input == EOF)
      break;
    input_pos = input_to_pos(input);
    if (input_pos == -1)
      continue;
    instruction_counts[input_pos]++;
  }
  int furthest_waypoint = -1;
  while (1) {
    furthest_waypoint =
        furthest_available_instruction(robot_position, instruction_counts, 6);
    if (furthest_waypoint == -1)
      break;
    step = (6 + furthest_waypoint - robot_position) % 6;
    if (step == 0)
      step = 6;
    traveled += step;
    traveled += 6 * (instruction_counts[furthest_waypoint] - 1);
    instruction_counts[furthest_waypoint] = 0;
    robot_position = furthest_waypoint;
  }

  fclose(file_handle);
  printf("Part2: %d\n", traveled);
  return 0;
}
