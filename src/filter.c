
#define _POSIX_C_SOURCE 200809L
#include "cli.h"
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *slurp_first_line(const char *path) {
  FILE *fp = fopen(path, "r");
  if (!fp)
    return NULL;
  size_t n = 0;
  char *line = NULL;
  ssize_t m = getline(&line, &n, fp);
  fclose(fp);
  if (m <= 0) {
    free(line);
    return NULL;
  }
  /* 末尾改行を削除 */
  if (m > 0 && line[m - 1] == '\n')
    line[m - 1] = '\0';
  return line;
}

int main(int argc, char **argv) {
  FilterArgs args;
  if (parse_args(argc, argv, &args) != 0)
    return 2;

  char *pat_buf = NULL;
  const char *pat = args.pattern;
  if (!pat) {
    pat_buf = slurp_first_line(args.pattern_file);
    if (!pat_buf)
      return 3;
    pat = pat_buf;
  }

  regex_t re;
  int cflags = REG_NOSUB;
  if (args.ignore_case)
    cflags |= REG_ICASE;
  int rc = regcomp(&re, pat, cflags);
  if (rc != 0) {
    char msg[256];
    regerror(rc, &re, msg, sizeof msg);
    fprintf(stderr, "regex error: %s\n", msg);
    free(pat_buf);
    return 4;
  }

  /* I/O 効率: 全体をバッファリング */
  setvbuf(stdin, NULL, _IOFBF, 1 << 20);
  setvbuf(stdout, NULL, _IOFBF, 1 << 20);

  char *line = NULL;
  size_t cap = 0;
  ssize_t len;
  unsigned long long ln = 0;
  int exit_status = 0;

  while ((len = getline(&line, &cap, stdin)) != -1) {
    ln++;
    int match = (regexec(&re, line, 0, NULL, 0) == 0);
    int pass = args.invert ? !match : match;
    if (pass) {
      if (args.number_lines) {
        /* 固定幅ではなく必要最小の前置き */
        printf("%llu:", ln);
      }
      fputs(line, stdout);
    }
  }

  free(line);
  regfree(&re);
  free(pat_buf);
  if (ferror(stdin) || ferror(stdout))
    exit_status = 5;
  return exit_status;
}
