
#ifndef CLI_H
#define CLI_H
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
  int invert;               /* -v: 一致しない行を出す */
  int ignore_case;          /* -i: 大文字小文字無視 */
  int number_lines;         /* -n: 行番号を付す */
  const char *pattern;      /* -p PAT */
  const char *pattern_file; /* -f FILE: 最初の1行をパターンに */
} FilterArgs;

/* 成功: 0, 使い方誤り: 2 */
int parse_args(int argc, char **argv, FilterArgs *out);

/* 短い使い方 */
void print_usage(const char *prog);

#ifdef __cplusplus
}
#endif
#endif
