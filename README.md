# GTA 2 for Nintendo 64

> 🚧 **WIP (Work in Progress):** this project is still in development.

[![Listed on PlayPorted](https://playported.com/badge.svg)](https://playported.com/ports/3783-grand-theft-auto-2/)

**Grand Theft Auto 2 (PC) running on the Nintendo 64**, on top of the [`gta2_re`](https://github.com/CriminalRETeam/gta2_re)
decompilation and [libdragon](https://github.com/n64brew/libdragon). Needs the Expansion Pak.

| | |
|---|---|
| ![City at dusk](docs/images/city.png) | ![Explosion](docs/images/explosion.png) |
| ![Driving](docs/images/downtown.png) | ![Options](docs/images/menu.png) |

## What is new in 0.13.1

- **ROM builder for Windows:** one click, nothing to install. The game is the same as in 0.13.0.

## What is new in 0.13.0

- **Saves in the Controller Pak (memory card):** nothing is kept in the cartridge any more. The pak can be in any of the four controllers, so a Rumble Pak can stay in the first one. **Saves from older versions, in the cartridge SRAM, are not carried over.**
- **Less stutter:** the HUD was redrawn all at once every third picture, and a message on screen made that picture arrive late. It is now redrawn in parts, and messages are drawn only once.

## What was new in 0.12.0

- **PC camera and PC lights:** the view of the PC version and its coloured lights at dusk, now on by default.
- **Faster:** a microcode of our own draws the map and its lights. Up to 30 fps, with dips in the busiest scenes.
- **Smoother:** no skipped pictures, late ones show up sooner, and the map ahead of the car is prepared in advance.
- **More stable:** changing city no longer runs out of memory, and there are about 300 KB more free.
- **Rumble Pak:** crashes, damage and nearby explosions.
- **Menus:** English, Spanish and Brazilian Portuguese, with accents.

## Build the ROM on Windows with one click

1. Download `GTA-2-64-ROM-Builder-Windows.zip` from the [releases page](https://github.com/Sunshinin11/GTA-2-N64-Recomp/releases) and extract everything to a folder.
2. Copy the `data` folder of your own GTA 2 for PC into it.
3. Run **BUILD ROM.bat**. In a few minutes `GTA 2 64.z64` shows up in the same folder.

64-bit Windows 10 or 11. Nothing to install. The package contains neither the ROM nor any game files.

The builder lives in `tools/windows`.

## Build

You need your own copy of GTA 2 for PC. **There is no game data and no ROM here**, and please do not share the one you build.

```bash
bash setup_engine.sh        # once
python3 tools/ci_links.py   # once, on Linux/WSL
bash build.sh               # writes output/GTA 2 N64.z64
```

Requirements, game files, controls and build options: [docs/BUILDING.md](docs/BUILDING.md).

## Português (Brasil)

> 🚧 **WIP (Work in Progress):** projeto em desenvolvimento.

**GTA 2 de PC rodando no Nintendo 64.** Precisa do Expansion Pak e da sua própria cópia do jogo: aqui não tem ROM nem dados do jogo.

**Novidades da 0.13.1**

- **Gerador de ROM para Windows:** com um clique, sem instalar nada. O jogo é o mesmo da 0.13.0.

**Novidades da 0.13.0**

- **Save no memory card (Controller Pak):** nada mais fica no cartucho. O cartão pode estar em qualquer um dos quatro controles, então o Rumble Pak pode continuar no primeiro. **Os saves das versões antigas, na SRAM do cartucho, não são aproveitados.**
- **Menos engasgos:** a interface era redesenhada inteira a cada três imagens, e com mensagem na tela essa imagem atrasava. Agora é redesenhada em partes, e a mensagem só uma vez.

**Novidades da 0.12.0**

- **Câmera e luzes do PC**, com o entardecer ligado por padrão.
- **Mais rápido:** microcódigo próprio para o mapa e as luzes. Até 30 fps, com quedas nas cenas mais pesadas.
- **Mais liso:** nenhuma imagem pulada, e o mapa à frente do carro é preparado antes.
- **Mais estável:** trocar de cidade não esgota mais a memória.
- **Rumble Pak:** batidas, dano e explosões por perto.
- **Menus** em português, inglês e espanhol, com acentos.

### Gerar a ROM no Windows, com um clique

1. Baixe `GTA-2-64-ROM-Builder-Windows.zip` na [página de releases](https://github.com/Sunshinin11/GTA-2-N64-Recomp/releases) e extraia tudo em uma pasta.
2. Copie para ela a pasta `data` do seu GTA 2 de PC.
3. Clique em **BUILD ROM.bat**. Em alguns minutos aparece `GTA 2 64.z64` na mesma pasta.

Windows 10 ou 11 de 64 bits. Não precisa instalar nada. O pacote não contém a ROM nem arquivos do jogo.

O gerador fica em `tools/windows`.

Como compilar, controles e opções: [docs/BUILDING.md](docs/BUILDING.md).

## Credits and licensing

- **DMA Design / Rockstar Games:** the original GTA 2. GTA 2 is property of Rockstar Games / Take-Two Interactive.
- **CriminalRETeam / `gta2_re`:** the decompilation this port runs on.
- **Sunshinin11 / [`GTA-2-N64-Recomp`](https://github.com/Sunshinin11/GTA-2-N64-Recomp):** this repository, the N64 port BigChat88's code started from, the Brazilian Portuguese translation and the Controller Pak saves.
- **BigChat88 / [`N64GTA2Port`](https://github.com/BigChat88/N64GTA2Port):** for the modifications and improvements made to this GTA 2 N64 port (MIT).
- **M1sterMo / `gta2-browser`:** the browser port whose platform layer and compatibility headers parts of this work derive from (MIT).
- **libdragon:** N64 SDK and RDP, RSP and audio libraries.
- **N64brew / n64brew2025:** the libdragon logo animation (MIT).

The port's own work is under the MIT license: see [LICENSE](LICENSE) for what it covers and what it does not. See also [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

## AI Note

The application was developed using AI. I'm just an enthusiast who wanted to create interesting projects. In this case, how it was achieved is not relevant to me.
