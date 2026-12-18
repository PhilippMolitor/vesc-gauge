#!/usr/bin/env bash
# Subsets the extra dashboard fonts into lib/ui/fonts so they cost little flash (docs/ui.md, The look).
# The originals (SIL Open Font License) come from github.com/google/fonts into build/fonts.
# Add a character to JP_TEXT before using it in a Japanese label, then run this and `mise run ui`.
set -euo pipefail

cd "$(dirname "$0")/.."
SRC=build/fonts
OUT=lib/ui/fonts
BASE=https://raw.githubusercontent.com/google/fonts/main/ofl
mkdir -p "$SRC"

fetch() { [[ -f "$SRC/$2" ]] || curl -sSfL "$BASE/$1/$2" -o "$SRC/$2"; }
fetch chakrapetch ChakraPetch-BoldItalic.ttf
fetch chakrapetch ChakraPetch-SemiBold.ttf
fetch sharetechmono ShareTechMono-Regular.ttf
fetch michroma Michroma-Regular.ttf
fetch dotgothic16 DotGothic16-Regular.ttf
fetch delagothicone DelaGothicOne-Regular.ttf
# Manrope is one variable font; the settings screen uses three weights cut from it.
[[ -f "$SRC/Manrope-VF.ttf" ]] || curl -sSfL "$BASE/manrope/Manrope%5Bwght%5D.ttf" -o "$SRC/Manrope-VF.ttf"
for w in "Light 300" "Regular 400" "SemiBold 600"; do
  set -- $w
  [[ -f "$SRC/Manrope-$1.ttf" ]] || uvx --quiet --from fonttools fonttools varLib.instancer "$SRC/Manrope-VF.ttf" "wght=$2" -o "$SRC/Manrope-$1.ttf" >/dev/null
done

# Exo 2 (Apex) is one variable italic font; the design uses two weights cut from it.
[[ -f "$SRC/Exo2-Italic-VF.ttf" ]] || curl -sSfL "$BASE/exo2/Exo2-Italic%5Bwght%5D.ttf" -o "$SRC/Exo2-Italic-VF.ttf"
for w in "BlackItalic 900" "BoldItalic 700"; do
  set -- $w
  [[ -f "$SRC/Exo2-$1.ttf" ]] || uvx --quiet --from fonttools fonttools varLib.instancer "$SRC/Exo2-Italic-VF.ttf" "wght=$2" -o "$SRC/Exo2-$1.ttf" >/dev/null
done

# Latin: printable ASCII plus degree, plus-minus, middle dot.
LATIN="U+0020-007E,U+00B0,U+00B1,U+00B7"
# The settings screen's text adds a real minus, single angle quotes and an ellipsis.
SETTINGS_EXTRA="U+2212,U+2039,U+203A,U+2026"
# Every Japanese character the screens use.
JP_TEXT="速度出力回生電池温度モーター制御器異常通信断設定負荷計器走行距離詳細技術過熱制限遮警告"
# The heavy stamps on the gauge pages (Dela Gothic One).
JP_STAMP="速度出力回生電池過熱制限遮断警告異常"

subset() { # <in> <out> [extra pyftsubset args]
  local in="$1" out="$2"
  shift 2
  uvx --quiet --from fonttools pyftsubset "$SRC/$in" --output-file="$OUT/$out" \
    --layout-features='' --no-hinting --desubroutinize --name-IDs='*' --drop-tables+=DSIG "$@"
  echo "$out: $(wc -c <"$OUT/$out") bytes"
}

subset ChakraPetch-BoldItalic.ttf chakra-petch-bold-italic.ttf --unicodes="$LATIN"
subset ChakraPetch-SemiBold.ttf chakra-petch-semibold.ttf --unicodes="$LATIN"
subset ShareTechMono-Regular.ttf share-tech-mono.ttf --unicodes="$LATIN"
subset Michroma-Regular.ttf michroma.ttf --unicodes="$LATIN"
subset DotGothic16-Regular.ttf dotgothic16-jp.ttf --unicodes="$LATIN" --text="$JP_TEXT"
subset DelaGothicOne-Regular.ttf dela-gothic-jp.ttf --unicodes="U+0020" --text="$JP_STAMP"
subset Manrope-Light.ttf manrope-light.ttf --unicodes="$LATIN,$SETTINGS_EXTRA"
subset Manrope-Regular.ttf manrope-regular.ttf --unicodes="$LATIN,$SETTINGS_EXTRA"
subset Manrope-SemiBold.ttf manrope-semibold.ttf --unicodes="$LATIN,$SETTINGS_EXTRA"
subset Exo2-BlackItalic.ttf exo2-black-italic.ttf --unicodes="$LATIN"
subset Exo2-BoldItalic.ttf exo2-bold-italic.ttf --unicodes="$LATIN"
