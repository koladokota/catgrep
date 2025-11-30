#include "s21_cat.h"

#include <errno.h>
#include <string.h>
#include <unistd.h>

int main(int argc, char **argv) {
  Flags flags = {0};
  int files_start = 0;

  parse_flags(argc, argv, &flags, &files_start);

  if (files_start == argc) {
    flow(stdin, "stdin", &flags);
  } else {
    for (int i = files_start; i < argc; i++) {
      print_file(argv[i], &flags);
    }
  }

  return 0;
}

void parse_flags(int argc, char *argv[], Flags *flags, int *files_start) {
  int opt;

  while ((opt = getopt(argc, argv, "benstETv")) != -1) {
    switch (opt) {
      case 'b':
        flags->b = 1;
        flags->n = 0;
        break;
      case 'e':
        flags->e = 1;
        flags->E = 1;
        flags->v = 1;
        break;
      case 'n':
        if (!flags->b) flags->n = 1;
        break;
      case 's':
        flags->s = 1;
        break;
      case 't':
        flags->t = 1;
        flags->T = 1;
        flags->v = 1;
        break;
      case 'E':
        flags->E = 1;
        break;
      case 'T':
        flags->T = 1;
        break;
      case 'v':
        flags->v = 1;
        break;
      default:
        exit(1);
    }
  }
  *files_start = optind;
}

static void print_v_char(int c) {
  if (c < 32 && c != '\t' && c != '\n') {
    putchar('^');
    putchar(c + 64);
  } else if (c == 127) {
    putchar('^');
    putchar('?');
  } else if (c >= 128 && c <= 255) {
    putchar('M');
    putchar('-');
    if (c < 128 + 32) {
      putchar('^');
      putchar(c - 128 + 64);
    } else {
      putchar(c - 128);
    }
  } else {
    putchar(c);
  }
}

void print_file(const char *filename, const Flags *flags) {
  FILE *fp = fopen(filename, "r");
  if (!fp) {
    perror(filename);
    return;
  }
  flow(fp, filename, flags);
  fclose(fp);
}

void flow(FILE *fp, const char *name, const Flags *flags) {
  int ch;
  int line_num = 1;
  int prev_was_nl = 1;
  int blank_lines = 0;

  (void)name;

  while ((ch = fgetc(fp)) != EOF) {
    if (flags->s && prev_was_nl && ch == '\n') {
      blank_lines++;
      if (blank_lines >= 2) continue;
    } else {
      blank_lines = 0;
    }

    if (prev_was_nl) {
      if (flags->b && ch != '\n') {
        printf("%6d\t", line_num++);
      } else if (flags->n && !flags->b) {
        printf("%6d\t", line_num++);
      }
    }

    if (ch == '\n') {
      if (flags->E && (prev_was_nl ? !flags->b : 1)) {
        if (!prev_was_nl || (flags->b ? ch != '\n' : 1)) {
          putchar('$');
        }
      }
      putchar('\n');
      prev_was_nl = 1;
    } else if (ch == '\t') {
      if (flags->T)
        printf("^I");
      else
        putchar('\t');
      prev_was_nl = 0;
    } else {
      if (flags->v)
        print_v_char(ch);
      else
        putchar(ch);
      prev_was_nl = 0;
    }
  }
}