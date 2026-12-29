#!/bin/sh
# STM32_PROGRAM/build.sh —— 一键构建书稿 PDF。
#
# 用法（在本目录跑）：
#   sh build.sh              编译 Book/book.tex（XeLaTeX 两遍），产物整理到 dist/
#   sh build.sh --clean      先清掉 Book/ 下的中间文件再构建
#   sh build.sh --help       查看用法
#
# 环境要求：TeX Live（或 MiKTeX），xelatex 在 PATH 中，支持中文。
# 产物：dist/STM32_PROGRAM-book.pdf
set -u

DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
cd "$DIR" || exit 1

CLEAN=0
for arg in "$@"; do
  case "$arg" in
    --help|-h)
      sed -n '2,10p' "$0"
      exit 0
      ;;
    --clean) CLEAN=1 ;;
    *)
      echo "未知参数：$arg（用 --help 查看用法）" >&2
      exit 2
      ;;
  esac
done

echo "[1/3] 检查 TeX 环境"
if ! command -v xelatex >/dev/null 2>&1; then
  echo "[错误] 找不到 xelatex。请先安装 TeX Live（或 MiKTeX），并确认 xelatex 已加入 PATH。" >&2
  echo "       安装后可用 'xelatex --version' 验证。" >&2
  exit 1
fi
xelatex --version | head -n 1

if [ "$CLEAN" = "1" ]; then
  echo "      清理 Book/ 下的中间文件"
  rm -f Book/book.aux Book/book.bcf Book/book.blg Book/book.out Book/book.log \
        Book/book.toc Book/book.run.xml Book/book.synctex.gz 2>/dev/null
fi

echo "[2/3] 编译 Book/book.tex（XeLaTeX 两遍）"
cd Book || exit 1
# 编译失败时优先打印 TeX 的报错行与驱动 stderr，再附上日志尾部，便于定位缺字体或驱动错误
print_error() {
  echo "[错误] $1，日志中的报错位置：" >&2
  grep -n -A 12 '^!' book.log >&2 || true
  echo "[错误] 驱动与标准错误输出：" >&2
  grep -v '^$' book.stderr.log >&2 || true
  echo "[错误] 日志尾部：" >&2
  tail -n 25 book.log >&2
}

if ! xelatex -interaction=nonstopmode -halt-on-error book.tex >book.stdout.log 2>book.stderr.log; then
  print_error "第一次 XeLaTeX 编译失败"
  exit 1
fi
if ! xelatex -interaction=nonstopmode -halt-on-error book.tex >book.stdout.log 2>book.stderr.log; then
  print_error "第二次 XeLaTeX 编译失败"
  exit 1
fi
cd "$DIR" || exit 1

if [ ! -f Book/book.pdf ]; then
  echo "[错误] 未生成 Book/book.pdf" >&2
  exit 1
fi

echo "[3/3] 整理产物到 dist/"
mkdir -p dist
cp -f Book/book.pdf dist/STM32_PROGRAM-book.pdf
SIZE=$(wc -c < dist/STM32_PROGRAM-book.pdf | tr -d ' ')
echo "构建完成：$DIR/dist/STM32_PROGRAM-book.pdf（${SIZE} 字节）"
