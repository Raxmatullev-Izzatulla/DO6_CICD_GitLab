#include "s21_grep.h"

int main(int argc, char **argv) {
  Options opts = {0};
  char **files = NULL;
  int file_count = 0;

  parse_args(argc, argv, &opts, &files, &file_count);

  bool multiple_files = file_count > 1;
  for (int i = 0; i < file_count; i++) {
    process_file(files[i], &opts, multiple_files);
  }

  free(files);
  return 0;
}
