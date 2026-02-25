#ifndef S21_CAT_H
#define S21_CAT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  int b, e, n, s, t, v;
} Flags;

void parse_flags(int argc, char *argv[], Flags *flags);
void process_file(const char *filename, const Flags *flags);

#endif  // S21_CAT_H
