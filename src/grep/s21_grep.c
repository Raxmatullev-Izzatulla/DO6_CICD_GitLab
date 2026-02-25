#include "s21_grep.h"

#include <getopt.h>
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void parse_args(int argc, char *argv[], Options *opts, char ***files,
                int *file_count) {
  int opt;
  *file_count = 0;
  *files = malloc(sizeof(char *) * argc);
  opts->pattern_count = 0;

  while ((opt = getopt(argc, argv, "e:ivclnhsf:o")) != -1) {
    switch (opt) {
      case 'e':
        opts->e = true;
        if (opts->pattern_count < MAX_PATTERNS) {
          opts->patterns[opts->pattern_count++] = strdup(optarg);
        }
        break;
      case 'i':
        opts->i = true;
        break;
      case 'v':
        opts->v = true;
        break;
      case 'c':
        opts->c = true;
        break;
      case 'l':
        opts->l = true;
        break;
      case 'n':
        opts->n = true;
        break;
      case 'h':
        opts->h = true;
        break;
      case 's':
        opts->s = true;
        break;
      case 'f':
        opts->f = true;
        FILE *fp = fopen(optarg, "r");
        if (!fp) {
          if (!opts->s) perror(optarg);
          continue;
        }
        char pattern[1024];
        while (fgets(pattern, sizeof(pattern), fp)) {
          size_t len = strlen(pattern);
          if (len > 0 && pattern[len - 1] == '\n') pattern[len - 1] = '\0';
          if (opts->pattern_count < MAX_PATTERNS) {
            opts->patterns[opts->pattern_count++] = strdup(pattern);
          }
        }
        fclose(fp);
        break;
      case 'o':
        opts->o = true;
        break;
      default:
        fprintf(stderr, "Usage: %s [OPTIONS] PATTERNS FILES...\n", argv[0]);
        exit(1);
    }
  }

  if (!opts->e && !opts->f && optind < argc) {
    if (opts->pattern_count < MAX_PATTERNS) {
      opts->patterns[opts->pattern_count++] = strdup(argv[optind++]);
    }
  }

  for (int i = optind; i < argc; i++) {
    (*files)[(*file_count)++] = argv[i];
  }

  opts->multiple_files = (*file_count > 1);
}

bool match_line(const char *line, regex_t *regexes, int regex_count,
                Options *opts) {
  int matched = 0;
  for (int i = 0; i < regex_count; i++) {
    matched = regexec(&regexes[i], line, 0, NULL, 0);
    if (!matched) break;
  }
  return opts->v ? matched != 0 : matched == 0;
}

void print_match(const char *line, const char *filename, int line_num,
                 Options *opts) {
  if (opts->c || opts->l) return;

  if (opts->multiple_files && !opts->h) printf("%s:", filename);
  if (opts->n) printf("%d:", line_num);

  if (opts->o && !opts->v) {
    for (int i = 0; i < opts->pattern_count; i++) {
      regex_t regex;
      int cflags = REG_EXTENDED | (opts->i ? REG_ICASE : 0);
      if (regcomp(&regex, opts->patterns[i], cflags) != 0) continue;

      const char *p = line;
      regmatch_t match;
      while (regexec(&regex, p, 1, &match, 0) == 0) {
        printf("%.*s\n", (int)(match.rm_eo - match.rm_so), p + match.rm_so);
        p += match.rm_eo;
      }

      regfree(&regex);
    }
  } else {
    printf("%s", line);
    if (line[strlen(line) - 1] != '\n') printf("\n");
  }
}

int process_file(const char *filename, Options *opts) {
  FILE *file = fopen(filename, "r");
  if (!file) {
    if (!opts->s) perror(filename);
    return 0;
  }

  regex_t regexes[MAX_PATTERNS];
  int i;
  for (i = 0; i < opts->pattern_count; i++) {
    int cflags = REG_EXTENDED | (opts->i ? REG_ICASE : 0);
    if (regcomp(&regexes[i], opts->patterns[i], cflags) != 0) {
      for (int j = 0; j < i; j++) {
        regfree(&regexes[j]);
      }
      fclose(file);
      return 0;
    }
  }

  char line[MAX_LINE_LENGTH];
  int line_num = 0, match_count = 0;
  bool printed_filename = false;

  while (fgets(line, sizeof(line), file)) {
    line_num++;
    bool matched = match_line(line, regexes, opts->pattern_count, opts);
    if (matched) {
      match_count++;
      if (opts->l && !printed_filename) {
        printf("%s\n", filename);
        printed_filename = true;
        break;
      } else {
        print_match(line, filename, line_num, opts);
      }
    }
  }

  if (opts->c) {
    if (opts->multiple_files && !opts->h) printf("%s:", filename);
    printf("%d\n", match_count);
  }

  for (i = 0; i < opts->pattern_count; i++) {
    regfree(&regexes[i]);
  }

  fclose(file);
  return match_count > 0;
}

int main(int argc, char *argv[]) {
  Options opts = {0};
  for (int i = 0; i < MAX_PATTERNS; i++) {
    opts.patterns[i] = NULL;
  }
  char **files = NULL;
  int file_count = 0;

  parse_args(argc, argv, &opts, &files, &file_count);

  int status = 0;
  for (int i = 0; i < file_count; i++) {
    if (!process_file(files[i], &opts)) {
      if (!opts.l) status = 1;
    }
  }

  for (int i = 0; i < opts.pattern_count; i++) {
    free(opts.patterns[i]);
  }
  free(files);

  return status;
}
