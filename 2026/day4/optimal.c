#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int solve(char *input);
int check_candidate_squence(char *input, int input_len, int length);

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("No input provided\n");
    return -1;
  }
  char *filepath = argv[1];
  FILE *file_handle = fopen(filepath, "r");
  size_t line_length = 100;
  char *line_buffer = malloc(sizeof(char) * line_length);
  int total = 0;
  while (getline(&line_buffer, &line_length, file_handle) != -1) {
    int len = strlen(line_buffer) - 1;
    if (len == 0)
      continue;
    line_buffer[len] = 0;
    int resl = solve(line_buffer);
    total += resl;
  }
  printf("Out: %d\n", total);

  fclose(file_handle);
  return 0;
}

int solve(char *input) {
  int len = strlen(input);
  for (int i = 1; i < len; i++) {
    if (check_candidate_squence(input, len, i) == 1) {
      return i;
    }
  }
  return len;
}

/*
 * Check if a sequence of [length] characters could be a match
 */
int check_candidate_squence(char *input, int input_len, int length) {
  char *sequence = malloc(sizeof(char) * (length + 1));
  memset(sequence, '?', length);
  int pos = 0;
  for (int i = 0; i < input_len; i++) {
    if (input[i] == '?') {
      pos = (pos + 1) % length;
      continue;
    }
    if (sequence[pos] != '?' && sequence[pos] != input[i]) {
      free(sequence);
      return 0;
    }
    sequence[pos] = input[i];
    pos = (pos + 1) % length;
  }
  sequence[length] = 0;
  free(sequence);
  return 1;
}
