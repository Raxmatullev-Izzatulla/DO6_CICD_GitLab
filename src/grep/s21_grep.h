#ifndef S21_GREP_H
#define S21_GREP_H

#include <regex.h>
#include <stdbool.h>

#define MAX_PATTERNS 1024
#define MAX_LINE_LENGTH 4096

typedef struct {
  bool e, i, v, c, l, n, h, s, f, o;
  char *patterns[MAX_PATTERNS];
  int pattern_count;
  bool multiple_files;
} Options;

void parse_args(int argc, char *argv[], Options *opts, char ***files,
                int *file_count);
int process_file(const char *filename, Options *opts);
bool match_line(const char *line, regex_t *regexes, int regex_count,
                Options *opts);
void print_match(const char *line, const char *filename, int line_num,
                 Options *opts);

#endif