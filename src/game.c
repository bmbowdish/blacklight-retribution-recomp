// Blacklight: Retribution (BLRevive / ZCure) on Recomp-Framework win32.
#include "rt32.h"
#include "mtl_render.h"
int d3d9_metal_wanted(void);   // d3d9_metal.cpp
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/file.h>
#include <fcntl.h>

extern char rt_cmdline[1024];   // crt.c: what GetCommandLineA returns to the game
void rt_init(const char *image_path);   // rt32.c: load the image, bind imports (NULL: find rt_game.image)
void rt_run(void);                      // rt32.c: hand the main thread to AppKit, run the game on its own thread


// BLRevive's ZCure and presence servers (https://blrevive.gitlab.io/wiki/guides/user/ZCure/)
static const char *zcure_args =
    "-zcureurl=blrrevive.ddd-game.de -zcureport=80 -presenceurl=blrrevive.ddd-game.de -presenceport=9004";

// Unreal's fatal-error device (FOutputDeviceWindowsError::Serialize at 0x4ab380) copies the message into
// GErrorHist (wchar_t[16384] at 0x1874720), then raises exception 1: print it when the runtime gives up.
#define GERRORHIST 0x1874720u
void rt_game_on_fatal(void) {
    const uint16_t *w = (const uint16_t *)G2H(GERRORHIST);
    char out[4096]; size_t k = 0;
    for (size_t i = 0; i < 16383 && w[i] && k + 4 < sizeof out; i++) {
        uint16_t ch = w[i];
        if (ch < 0x80) out[k++] = (char)ch;
        else if (ch < 0x800) { out[k++] = (char)(0xC0 | ch >> 6); out[k++] = (char)(0x80 | (ch & 0x3F)); }
        else { out[k++] = (char)(0xE0 | ch >> 12); out[k++] = (char)(0x80 | ((ch >> 6) & 0x3F)); out[k++] = (char)(0x80 | (ch & 0x3F)); }
    }
    out[k] = 0;
    if (k) fprintf(stderr, "[blr] Unreal error: %s\n", out);
}

int main(int argc, char **argv) {
    // rt_game is defined (with defaults) by the framework; fill in this game's settings before rt_init
    rt_game.name         = "Blacklight: Retribution";
    rt_game.exe          = "FoxGame-win32-Shipping.exe";
    rt_game.win_dir      = "C:\\Program Files (x86)\\Steam\\steamapps\\common\\blacklightretribution\\Binaries\\Win32";
    rt_game.image        = "orig.exe";
    rt_game.steam_app_id = 209870;
    // where C:\...\Binaries\Win32 really is: the Steam install (BLR_DIR=<path to Binaries/Win32> overrides)
    const char *dir = getenv("BLR_DIR");
    snprintf(rt_game_dir, sizeof rt_game_dir, "%s",
             dir ? dir : "/Volumes/T1Drive/SteamLibrary/steamapps/common/blacklightretribution/Binaries/Win32");
    // Documents (saves, settings the game writes there) go to Application Support, outside the Steam install
    snprintf(rt_data_dir, sizeof rt_data_dir, "%s/Library/Application Support/BLRevive", getenv("HOME") ? getenv("HOME") : ".");
    mkdir(rt_data_dir, 0755);
    {   // one instance at a time: a second one would share the log, the caches and the command channel
        char lp[1200]; snprintf(lp, sizeof lp, "%s/instance.lock", rt_data_dir);
        int fd = open(lp, O_CREAT | O_RDWR | O_CLOEXEC, 0644);   // not inherited by tools it starts
        if (fd >= 0 && flock(fd, LOCK_EX | LOCK_NB) != 0) { fprintf(stderr, "[blr] already running: this copy exits\n"); return 0; }
    }
    rt_log_to_file("BLRevive");
    // the game parses its own command line: exe name, ZCure servers, then anything passed to this binary
    int n = snprintf(rt_cmdline, sizeof rt_cmdline, "%s %s", rt_game.exe, zcure_args);
    // BLR_EXTRA_ARGS: more command-line switches for scripted runs (e.g. "-windowed -ResX=1280 -ResY=720")
    if (getenv("BLR_EXTRA_ARGS") && n > 0 && n < (int)sizeof rt_cmdline)
        n += snprintf(rt_cmdline + n, sizeof rt_cmdline - n, " %s", getenv("BLR_EXTRA_ARGS"));
    for (int i = 1; i < argc && n > 0 && n < (int)sizeof rt_cmdline; i++)
        n += snprintf(rt_cmdline + n, sizeof rt_cmdline - n, " %s", argv[i]);
    // Windows hands a program "<exe> <args> " with a trailing space, and the engine's command-line handling drops the
    // last character (without it, -presenceport=9004 read as 900 and -ResY=1080 as 108)
    if (n > 0 && n + 1 < (int)sizeof rt_cmdline) { rt_cmdline[n++] = ' '; rt_cmdline[n] = 0; }
    // Direct3D 9 straight on Metal (d3d9_metal.cpp) unless RT_D3D9 says otherwise (RT_D3D9=dxvk: DXVK on KosmicKrisp).
    // Metal must wrap guest memory, so it starts before the image is loaded
    setenv("RT_D3D9", "metal", 0);
    if (d3d9_metal_wanted()) mtlr_init();
    rt_init(NULL);
    rt_run();
    return 0;
}
