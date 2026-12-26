# GTA 2 for Nintendo 64

[![Listed on PlayPorted](https://playported.com/badge.svg)](https://playported.com/ports/3783-grand-theft-auto-2/)

**Grand Theft Auto 2 (PC) running on the Nintendo 64**, on top of the [`gta2_re`](https://github.com/CriminalRETeam/gta2_re)
decompilation and [libdragon](https://github.com/n64brew/libdragon). Needs the Expansion Pak.

| | |
|---|---|
| ![City at dusk](docs/images/city.png) | ![Explosion](docs/images/explosion.png) |
| ![Driving](docs/images/downtown.png) | ![Options](docs/images/menu.png) |

## What is new in 0.12.0

- **PC camera and PC lights:** the view of the PC version and its coloured lights at dusk, now on by default.
- **Faster:** a microcode of our own draws the map and its lights. Up to 30 fps, with dips in the busiest scenes.
- **Smoother:** no skipped pictures, late ones show up sooner, and the map ahead of the car is prepared in advance.
- **More stable:** changing city no longer runs out of memory, and there are about 300 KB more free.
- **Saves fixed:** the church save, the options and the language are kept after power-off.
- **Rumble Pak:** crashes, damage and nearby explosions.
- **Menus:** English, Spanish and Brazilian Portuguese, with accents.

## Build

You need your own copy of GTA 2 for PC. **There is no game data and no ROM here**, and please do not share the one you build.

```bash
bash setup_engine.sh        # once
python3 tools/ci_links.py   # once, on Linux/WSL
bash build.sh               # writes output/GTA 2 N64.z64
```

Requirements, game files, controls and build options: [docs/BUILDING.md](docs/BUILDING.md).

## Português (Brasil)

**GTA 2 de PC rodando no Nintendo 64.** Precisa do Expansion Pak e da sua própria cópia do jogo: aqui não tem ROM nem dados do jogo.

**Novidades da 0.12.0**

- **Câmera e luzes do PC**, com o entardecer ligado por padrão.
- **Mais rápido:** microcódigo próprio para o mapa e as luzes. Até 30 fps, com quedas nas cenas mais pesadas.
- **Mais liso:** nenhuma imagem pulada, e o mapa à frente do carro é preparado antes.
- **Mais estável:** trocar de cidade não esgota mais a memória.
- **Save corrigido:** igreja, opções e idioma ficam gravados ao desligar.
- **Rumble Pak:** batidas, dano e explosões por perto.
- **Menus** em português, inglês e espanhol, com acentos.

Como gerar a ROM, controles e opções: [docs/BUILDING.md](docs/BUILDING.md).

## Credits and licensing

- **DMA Design / Rockstar Games:** the original GTA 2. GTA 2 is property of Rockstar Games / Take-Two Interactive.
- **CriminalRETeam / `gta2_re`:** the decompilation this port runs on.
- **Sunshinin11 / [`GTA-2-N64-Recomp`](https://github.com/Sunshinin11/GTA-2-N64-Recomp):** this repository, the N64 port BigChat88's code started from, the Brazilian Portuguese translation and the SRAM saves.
- **BigChat88 / [`N64GTA2Port`](https://github.com/BigChat88/N64GTA2Port):** for the modifications and improvements made to this GTA 2 N64 port (MIT).
- **M1sterMo / `gta2-browser`:** the browser port whose platform layer and compatibility headers parts of this work derive from (MIT).
- **libdragon:** N64 SDK and RDP, RSP and audio libraries.
- **N64brew / n64brew2025:** the libdragon logo animation (MIT).

The port's own work is under the MIT license: see [LICENSE](LICENSE) for what it covers and what it does not. See also [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

## AI Note

The application was developed using AI. I'm just an enthusiast who wanted to create interesting projects. In this case, how it was achieved is not relevant to me.
