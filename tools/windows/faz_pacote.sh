#!/bin/bash
# faz_pacote.sh PECAS PROGRAMA DESTINO : monta o ZIP do gerador de ROM para Windows (roda no Linux, com o zip)
#   PECAS     tem python/ (CPython 3.12 para Windows) e tools/ (as da libdragon e o ffmpeg.exe).
#             As ferramentas sao compiladas com o mingw-w64 (-static) e o utf8.rc daqui, para aceitar pastas com acento.
#   PROGRAMA  tem gta2_recomp.elf.stripped, .elf.sym, libdragon.version e intro/*.sprite, como saem da compilacao da ROM
#   DESTINO   onde o ZIP fica
set -e; A=$(realpath "$1"); E=$(realpath "$2"); mkdir -p "$3"; Z=$(realpath "$3"); cd "$(dirname "$0")/../.."
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT; P="$T/GTA 2 64 - ROM Builder"; mkdir -p "$P/bin/engine/intro" "$P/bin/scripts" "$P/bin/tools" "$P/bin/assets/lang"
cp -rL "$A/python" "$P/bin/"; for t in mkdfs n64tool ed64romconfig audioconv64 ffmpeg; do cp "$A/tools/$t.exe" "$P/bin/tools/"; done
cp tools/windows/*.py "$P/bin/scripts/"; cp "tools/windows/BUILD ROM.bat" "$P/"; sed 's/$/\r/' tools/windows/README.txt > "$P/README.txt"
cp "$E/libdragon.version" "$P/bin/engine/"; cp "$E"/intro/dragon[1-4].sprite "$P/bin/engine/intro/"
cp "$E/gta2_recomp.elf.stripped" "$E/gta2_recomp.elf.sym" "$P/bin/engine/"
cp tools/{stage_data,le2be,scr_le2be,audio_le2be,rep_le2be,lang_gxt,make_pt_gxt,sfx_share,fix_zone_font}.py tools/pt_br.tsv tools/scr_table.json "$P/bin/scripts/"; cp assets/lang/menu.tsv "$P/bin/assets/lang/"
cd "$T"; rm -f "$Z/GTA-2-64-ROM-Builder-Windows.zip"; zip -9 -q -r "$Z/GTA-2-64-ROM-Builder-Windows.zip" *; ls -la "$Z/GTA-2-64-ROM-Builder-Windows.zip"
