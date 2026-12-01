#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void swap(int *a, int *b) {
  int tmp = *a;
  *a = *b;
  *b = tmp;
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

  size_t max_input_size = 2048;
  int input_pos = 0;
  int *input = malloc(sizeof(int) * max_input_size);
  int max_input_value = 0;
  while (getline(&line_buffer, &line_length, file_handle) != -1) {
    strncpy(conversion_buffer, line_buffer, 3);
    if (strlen(conversion_buffer) > 1) {
      input[input_pos] = atoi(conversion_buffer);
      if (input[input_pos] > max_input_value) {
        max_input_value = input[input_pos];
      }
      input_pos++;
    }
  }
  max_input_value++;
  int *counts = calloc(max_input_value, sizeof(int));
  for (int i = 0; i < input_pos; i++) {
    counts[input[i]]++;
  }

  // Part 1: Three most common
  int uno = 0;
  int uno_count = 0;
  int dos = 0;
  int dos_count = 0;
  int tres = 0;
  int tres_count = 0;
  for (int j = 0; j < max_input_value; j++) {
    int count = counts[j];
    if (count > tres_count) {
      tres = j;
      tres_count = count;
    }
    if (tres_count > dos_count) {
      swap(&tres_count, &dos_count);
      swap(&tres, &dos);
    }
    if (dos_count > uno_count) {
      swap(&uno_count, &dos_count);
      swap(&uno, &dos);
    }
  }
  printf("Part 1: %d\n", uno * dos * tres);

  // Part 2: Three least common

  uno = 0;
  uno_count = 10000;
  dos = 0;
  dos_count = 10000;
  tres = 0;
  tres_count = 10000;
  for (int j = 0; j < max_input_value; j++) {
    int count = counts[j];
    if (count == 0)
      continue;
    if (count < tres_count) {
      tres = j;
      tres_count = count;
    }
    if (tres_count < dos_count) {
      swap(&tres_count, &dos_count);
      swap(&tres, &dos);
    }
    if (dos_count < uno_count) {
      swap(&uno_count, &dos_count);
      swap(&uno, &dos);
    }
  }
  printf("Part 2: %d %d %d\n", uno, dos, tres);
  printf("Part 2: %d\n", uno * dos * tres);
  fclose(file_handle);
  return 0;
}
