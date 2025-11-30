#ifndef S21_GREP_H
#define S21_GREP_H

#include <regex.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  bool e;
  bool i;
  bool v;
  bool c;
  bool l;
  bool n;
  int pattern_count;
  char **patterns;
} Flags;

void parse_flags(int argc, char **argv, Flags *flags, int *file_start);
int match_line(const char *line, Flags *flags, regex_t *regex_list);
int run_grep(Flags *flags, int file_start, int argc, char **argv);

#endif