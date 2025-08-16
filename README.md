
# ビルド
make

# 例: "error" を含む行だけ出力
./filter -p 'error'

# 例: 大文字小文字を無視して一致しない行を出力
./filter -i -v -p 'todo'

# 例: 正規表現は ^...$ で全体一致に（-x 相当）
./filter -p '^[A-Z]{3}[0-9]+$'

# 例: パターンをファイルから（最初の1行をパターンとして読む）
./filter -f pattern.txt
