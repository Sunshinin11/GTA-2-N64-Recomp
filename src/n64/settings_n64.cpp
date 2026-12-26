// The settings of the Options page, kept in the cartridge SRAM through the same layer as the saved games (ramfs_n64.cpp).
// Without a chip, or without a valid file, the game starts with the default values.
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <string>

extern "C" FILE* gta2_ramfs_open(const std::string& key, const char* mode); // ramfs_n64.cpp
extern "C" int gta2_n64_get_volume(int which);                              // audio_n64.c
extern "C" void gta2_n64_set_volume(int which, int v);
extern "C" int gta2_n64_get_lights(void); // gbh_n64.cpp
extern "C" void gta2_n64_set_lights(int v);
extern "C" int gta2_n64_get_real_speed(void); // winmain.cpp
extern "C" void gta2_n64_set_real_speed(int on);
extern "C" int gta2_n64_get_fps_limit(void); // main_n64.c
extern "C" void gta2_n64_set_fps_limit(int on);
extern "C" int gta2_n64_get_rumble(void); // main_n64.c
extern "C" void gta2_n64_set_rumble(int on);
extern "C" int gta2_n64_get_population(void); // Char_Pool.cpp
extern "C" void gta2_n64_set_population(int level);
extern "C" int gta2_n64_get_traffic(void); // Char_Pool.cpp
extern "C" void gta2_n64_set_traffic(int level);
extern "C" int gta2_n64_get_margin(void); // main_n64.c
extern "C" void gta2_n64_set_margin(int on);
extern char gN64Language; // text_0x14.cpp

namespace
{
const char kFile[] = "n64options";
const char kMagic[4] = {'G', '2', 'O', '2'}; // the last character is the version of this layout

struct Settings
{
    char magic[4];
    uint8_t music, effects, lights, realSpeed, fpsLimit;
    char language;
    // last: files saved before these existed are shorter and stay valid
    uint8_t rumble, population, traffic;
    uint8_t margin;
};
// Bytes after `language` that a file from an older version may lack: each is set to its default before reading
constexpr size_t kOptionalBytes = 4;

Settings Current()
{
    Settings s;
    memcpy(s.magic, kMagic, sizeof(kMagic));
    s.music = static_cast<uint8_t>(gta2_n64_get_volume(0));
    s.effects = static_cast<uint8_t>(gta2_n64_get_volume(1));
    s.lights = static_cast<uint8_t>(gta2_n64_get_lights());
    s.realSpeed = static_cast<uint8_t>(gta2_n64_get_real_speed() + 2); // 2 = off, 3 = on. 0 and 1 come from older ROMs: see gta2_settings_load
    s.fpsLimit = static_cast<uint8_t>(gta2_n64_get_fps_limit());
    s.language = gN64Language;
    s.rumble = static_cast<uint8_t>(gta2_n64_get_rumble());
    s.population = static_cast<uint8_t>(gta2_n64_get_population());
    s.traffic = static_cast<uint8_t>(gta2_n64_get_traffic());
    s.margin = static_cast<uint8_t>(gta2_n64_get_margin());
    return s;
}

bool LanguageInRom(char code)
{
    char path[24];
    // A game path, like the engine's: fopen goes through gta2_fopen (port_prefix.h), which adds "rom:/" itself.
    // Given "rom:/data/..." it looked for "rom:/rom:/data/...", never found the file and the saved language was ignored.
    snprintf(path, sizeof(path), "data/%c.gxt", code);
    FILE* f = fopen(path, "rb");
    if (!f)
    {
        return false;
    }
    fclose(f);
    return true;
}

Settings gLastSaved;
} // namespace

// At boot, after the SRAM is mounted and before the engine loads its text.
extern "C" void gta2_settings_load(void)
{
    gLastSaved = Current();
    FILE* f = gta2_ramfs_open(kFile, "rb");
    if (!f)
    {
        return;
    }
    Settings s;
    s.rumble = 1;
    s.population = 1;
    s.traffic = 1;
    s.margin = 0;
    const size_t got = fread(&s, 1, sizeof(s), f);
    fclose(f);
    if (got + kOptionalBytes < sizeof(s) || memcmp(s.magic, kMagic, sizeof(kMagic)) != 0)
    {
        return;
    }
    gta2_n64_set_volume(0, s.music);
    gta2_n64_set_volume(1, s.effects);
    gta2_n64_set_lights(s.lights);
    if (s.realSpeed >= 2) // it used to be on unless changed, and it is what made the picture stutter: an old setting is not followed
    {
        gta2_n64_set_real_speed(s.realSpeed == 3);
    }
    gta2_n64_set_fps_limit(s.fpsLimit);
    gta2_n64_set_rumble(s.rumble);
    gta2_n64_set_population(s.population);
    gta2_n64_set_traffic(s.traffic);
    gta2_n64_set_margin(s.margin);
    if ((s.language == 'e' || s.language == 's' || s.language == 'p') && LanguageInRom(s.language))
    {
        gN64Language = s.language;
    }
    gLastSaved = Current();
}

// On leaving the Options page. The file reaches the chip a moment later (gta2_ramfs_tick).
extern "C" void gta2_settings_save(void)
{
    const Settings s = Current();
    if (memcmp(&s, &gLastSaved, sizeof(s)) == 0)
    {
        return;
    }
    FILE* f = gta2_ramfs_open(kFile, "wb");
    if (!f)
    {
        return;
    }
    const size_t put = fwrite(&s, 1, sizeof(s), f);
    fclose(f);
    if (put == sizeof(s))
    {
        gLastSaved = s;
    }
}
