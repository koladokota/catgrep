#include "s21_grep.h"

int main(int argc, char **argv) {
  if (argc < 3) {
    fprintf(stderr, "Usage: s21_grep [OPTION]... PATTERNS [FILE]...\n");
    return 1;
  }

  Flags flags;
  int file_start = 0;

  parse_flags(argc, argv, &flags, &file_start);
  return run_grep(&flags, file_start, argc, argv);
}

void parse_flags(int argc, char **argv, Flags *flags, int *file_start) {
  memset(flags, 0, sizeof(Flags));

  int capacity = 8;
  flags->patterns = malloc(sizeof(char *) * capacity);
  if (!flags->patterns) {
    perror("malloc");
    exit(1);
  }
  flags->pattern_count = 0;

  bool pattern_from_arg = false;
  int i = 1;

  while (i < argc) {
    if (argv[i][0] == '-') {
      if (strcmp(argv[i], "-e") == 0) {
        flags->e = true;

        if (i + 1 >= argc) {
          fprintf(stderr, "Option -e requires an argument\n");
          exit(1);
        }

        if (flags->pattern_count >= capacity) {
          capacity *= 2;
          flags->patterns = realloc(flags->patterns, sizeof(char *) * capacity);
          if (!flags->patterns) {
            perror("realloc");
            exit(1);
          }
        }

        flags->patterns[flags->pattern_count++] = argv[i + 1];
        pattern_from_arg = true;
        i += 2;
        continue;
      }

      for (int j = 1; argv[i][j] != '\0'; j++) {
        switch (argv[i][j]) {
          case 'i':
            flags->i = true;
            break;
          case 'v':
            flags->v = true;
            break;
          case 'c':
            flags->c = true;
            break;
          case 'l':
            flags->l = true;
            break;
          case 'n':
            flags->n = true;
            break;
          default:
            fprintf(stderr, "Unknown flag: -%c\n", argv[i][j]);
            exit(1);
        }
      }
      i++;
      continue;
    }

    if (!pattern_from_arg) {
      if (flags->pattern_count >= capacity) {
        capacity *= 2;
        flags->patterns = realloc(flags->patterns, sizeof(char *) * capacity);
        if (!flags->patterns) {
          perror("realloc");
          exit(1);
        }
      }
      flags->patterns[flags->pattern_count++] = argv[i];
      pattern_from_arg = true;
      i++;
      continue;
    }

    break;
  }

  if (flags->pattern_count == 0) {
    fprintf(stderr, "No pattern specified\n");
    fprintf(stderr, "Usage: s21_grep [OPTION]... PATTERNS [FILE]...\n");
    exit(1);
  }

  *file_start = i;
}

int match_line(const char *line, Flags *flags, regex_t *regex_list) {
  int matched = 0;

  for (int i = 0; i < flags->pattern_count; i++) {
    if (regexec(&regex_list[i], line, 0, NULL, 0) == 0) {
      matched = 1;
      break;
    }
  }

  return flags->v ? !matched : matched;
}

int run_grep(Flags *flags, int file_start, int argc, char **argv) {
  regex_t *regex_list = malloc(sizeof(regex_t) * flags->pattern_count);
  if (!regex_list) {
    perror("malloc");
    exit(1);
  }

  int cregflags = REG_EXTENDED | (flags->i ? REG_ICASE : 0);
  for (int i = 0; i < flags->pattern_count; i++) {
    if (regcomp(&regex_list[i], flags->patterns[i], cregflags) != 0) {
      fprintf(stderr, "grep: invalid pattern: %s\n", flags->patterns[i]);
      exit(1);
    }
  }

  int error_occurred = 0;
  int has_match = 0;
  int multiple_files = (argc - file_start > 1);

  for (int f = file_start; f < argc; f++) {
    FILE *fp = fopen(argv[f], "r");
    if (!fp) {
      fprintf(stderr, "grep: %s: No such file or directory\n", argv[f]);
      error_occurred = 1;
      continue;
    }

    char *line = NULL;
    size_t cap = 0;
    ssize_t len;
    int line_num = 0;
    int match_count = 0;

    while ((len = getline(&line, &cap, fp)) != -1) {
      line_num++;

      if (len > 0 && line[len - 1] == '\n') {
        line[len - 1] = '\0';
      }

      if (match_line(line, flags, regex_list)) {
        match_count++;
        has_match = 1;

        if (!flags->c && !flags->l) {
          if (multiple_files) {
            printf("%s:", argv[f]);
          }
          if (flags->n) {
            printf("%d:", line_num);
          }
          printf("%s\n", line);
        }
      }
    }

    if (flags->c) {
      if (multiple_files) {
        printf("%s:", argv[f]);
      }
      printf("%d\n", match_count);
    }

    if (flags->l && match_count > 0) {
      printf("%s\n", argv[f]);
    }

    free(line);
    fclose(fp);
  }

  for (int i = 0; i < flags->pattern_count; i++) {
    regfree(&regex_list[i]);
  }
  free(regex_list);
  free(flags->patterns);

  if (error_occurred) return 2;
  if (!has_match && file_start < argc) return 1;
  return 0;
}