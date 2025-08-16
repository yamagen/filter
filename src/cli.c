
#define _POSIX_C_SOURCE 200809L
#include "cli.h"
#include <stdio.h>
#include <unistd.h>

void print_usage(const char *prog) {
  fprintf(stderr,
          "usage: %s [-i] [-v] [-n] (-p PATTERN | -f FILE)\n"
          "  -p PATTERN   POSIX regex\n"
          "  -f FILE      read first line as pattern\n"
          "  -i           ignore case\n"
          "  -v           invert match (print non-matching lines)\n"
          "  -n           prefix line numbers\n",
          prog);
}

int parse_args(int argc, char **argv, FilterArgs *out) {
  *out = (FilterArgs){0};
  int opt;
  while ((opt = getopt(argc, argv, "ivnp:f:")) != -1) {
    switch (opt) {
    case 'i':
      out->ignore_case = 1;
      break;
    case 'v':
      out->invert = 1;
      break;
    case 'n':
      out->number_lines = 1;
      break;
    case 'p':
      out->pattern = optarg;
      break;
    case 'f':
      out->pattern_file = optarg;
      break;
    default:
      print_usage(argv[0]);
      return 2;
    }
  }
  if (!!out->pattern + !!out->pattern_file != 1) {
    print_usage(argv[0]);
    return 2; /* どちらか一方が必須 */
  }
  return 0;
}
