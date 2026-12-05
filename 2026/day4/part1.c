#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *solve(char *input, char *prefix);
int check_candidate_squence(char *input, char *squence);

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
    char *res = solve(line_buffer, "");
    int resl = strlen(res);
    printf("%s;%s;[%d];\n", line_buffer, res, resl);
    total += strlen(res);
  }
  printf("Part1: %d\n", total);

  fclose(file_handle);
  return 0;
}

const char possible_characters[] = {'r', 'o', 'y', 'g', 'b', 'v'};
const size_t possible_characters_size = 6;

/*
 * Input is a line of text
 * Made up of ['r' 'o' 'y' 'g' 'b' 'v'] or '?'
 *
 * The task is to compute the shortes sequence of characters which, when
 * repeated N times, produces the input sequence after some N repetitions.
 * The produced sequence may be longer than input, its still valid if the
 * beginning of the sequence is the same as input
 *
 * In place of '?' one can put any character
 *
 *
 * Examples:
 * - rbgrgb -> rgb x 2
 * - rg* -> rg x 2 (produces rgrg, which satisfies the condition)
 */

char *solve(char *input, char *prefix) {
  const int len = strlen(input);
  const int prefix_length = strlen(prefix);
  char *rval = 0;
  if (check_candidate_squence(input, prefix) == 1) {
    rval = malloc(sizeof(char) * (prefix_length + 1));
    strcpy(rval, prefix);
    return rval;
  }
  char *next_prefix = malloc(sizeof(char) * (prefix_length + 2));
  strcpy(next_prefix, prefix);
  char next_char = input[prefix_length];
  if (next_char == '?') {
    int min = 100000;
    char *min_prefix = malloc(sizeof(char) * prefix_length + 2);
    char *result = 0;
    int result_len = 100000;
    for (int i = 0; i < possible_characters_size; i++) {
      next_prefix[prefix_length] = possible_characters[i];
      next_prefix[prefix_length + 1] = '\0';
      result = solve(input, next_prefix);
      if (strlen(result) < result_len) {
        result_len = strlen(result);
        strcpy(min_prefix, result);
      }
    }
    rval = malloc(sizeof(char) * (prefix_length + 2));
    strcpy(rval, min_prefix);
    free(next_prefix);
    return rval;
  }
  next_prefix[prefix_length] = next_char;
  next_prefix[prefix_length + 1] = '\0';
  char *result = solve(input, next_prefix);
  int result_len = strlen(result);
  rval = malloc(sizeof(char) * (result_len + 1));
  strcpy(rval, result);
  free(next_prefix);
  return rval;
}

int check_candidate_squence(char *input, char *sequence) {
  const int input_len = strlen(input);
  const int seq_len = strlen(sequence);
  if (seq_len == 0) {
    return 0;
  }

  int seq_pos = 0;
  for (int i = 0; i < input_len; i++) {
    if (input[i] != sequence[seq_pos] && input[i] != '?') {
      return 0;
    }
    seq_pos = (seq_pos + 1) % (seq_len);
  }
  return 1;
}
