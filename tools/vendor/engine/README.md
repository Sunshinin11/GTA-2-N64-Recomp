# tools/vendor/engine

`tools/pack_rom.py` packs a prebuilt engine from this folder, if there is one, or from `build/engine/`:

| file | what |
|---|---|
| `gta2_recomp.elf.stripped` | the compiled game (compressed ELF) |
| `gta2_recomp.elf.sym` | symbols for crash backtraces |
| `intro/*.sprite` | the dragon logo shown at power-on |
| `libdragon.version` | libdragon version stamp |
| `rom.cfg` | ROM header settings |

**This repository does not include them**: it keeps only source code. Build them with **`bash build.sh engine`**
at the repo root (needs the libdragon toolchain and `bash setup_engine.sh`); they land in `build/engine/`, which
`pack_rom.py` also uses.
