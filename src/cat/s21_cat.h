#ifndef S21_CAT_H
#define S21_CAT_H

#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int b;
  int e;
  int n;
  int s;
  int t;
  int v;
  int E;
  int T;
} Flags;

void parse_flags(int argc, char *argv[], Flags *flags, int *files_start);
void print_file(const char *filename, const Flags *flags);
void flow(FILE *fp, const char *name, const Flags *flags);

#endif