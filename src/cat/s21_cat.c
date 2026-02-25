#include "s21_cat.h"

void parse_flags(int argc, char *argv[], Flags *flags) {
  for (int i = 1; i < argc; i++) {
    if (argv[i][0] == '-' && argv[i][1] != '\0') {
      for (int j = 1; argv[i][j]; j++) {
        switch (argv[i][j]) {
          case 'b':
            flags->b = 1;
            break;
          case 'e':
            flags->e = 1;
            flags->v = 1;
            break;
          case 'n':
            flags->n = 1;
            break;
          case 's':
            flags->s = 1;
            break;
          case 't':
            flags->t = 1;
            flags->v = 1;
            break;
          case 'v':
            flags->v = 1;
            break;
          default:
            fprintf(stderr, "s21_cat: invalid option -- '%c'\n", argv[i][j]);
            exit(1);
        }
      }
    }
  }
}

void print_char(int c, const Flags *flags) {
  if (c == '\t' && flags->t) {
    printf("^I");
  } else if ((c < 32 && c != '\n' && c != '\t') || c == 127) {
    if (c == 127) {
      printf("^?");
    } else {
      printf("^%c", c + 64);
    }
  } else {
    putchar(c);
  }
}

void process_file(const char *filename, const Flags *flags) {
  FILE *fp = fopen(filename, "r");
  if (!fp) {
    fprintf(stderr, "s21_cat: %s: No such file or directory\n", filename);
    return;
  }

  int c, prev = '\n';
  int line_num = 1;
  int blank_lines = 0;

  while ((c = fgetc(fp)) != EOF) {
    if (flags->s && c == '\n' && prev == '\n') {
      blank_lines++;
      if (blank_lines > 1) {
        prev = c;
        continue;
      }
    } else {
      blank_lines = 0;
    }

    if (prev == '\n') {
      if (flags->b && c != '\n') {
        printf("%6d\t", line_num++);
      } else if (flags->n && !(flags->b && c != '\n')) {
        printf("%6d\t", line_num++);
      }
    }

    if (c == '\n' && flags->e) {
      putchar('$');
    }

    if (flags->v || flags->t || flags->e) {
      print_char(c, flags);
    } else {
      putchar(c);
    }

    prev = c;
  }

  fclose(fp);
}

int main(int argc, char *argv[]) {
  Flags flags = {0};
  parse_flags(argc, argv, &flags);

  if (argc == 1 || (argc > 1 && argv[1][0] == '-' && !argv[1][1])) {
    process_file("/dev/stdin", &flags);
  } else {
    for (int i = 1; i < argc; i++) {
      if (argv[i][0] != '-') {
        process_file(argv[i], &flags);
      }
    }
  }

  return 0;
}
