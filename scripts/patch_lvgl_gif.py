# PlatformIO pre-build script (see extra_scripts in platformio.ini).
#
# LVGL's bundled GIF decoder (AnimatedGIF) refuses GIFs wider than MAX_WIDTH, hard-coded to 480 px
# without an #ifndef, so a build flag can't change it. The tutorial GIFs are 663 px wide, so this
# raises the limit in the downloaded library before it is compiled. MAX_WIDTH only sizes one line
# buffer in GIFIMAGE, so 1024 costs about 0.5 KB per playing GIF.
import os

Import("env")  # noqa: F821  (provided by PlatformIO)

OLD = "#define MAX_WIDTH 480"
NEW = "#define MAX_WIDTH 1024 // patched by scripts/patch_lvgl_gif.py: tutorial GIFs are 663 px wide"

header = os.path.join(
    env.subst("$PROJECT_LIBDEPS_DIR"), env.subst("$PIOENV"), "lvgl", "src", "libs", "gif", "AnimatedGIF.h"
)

if os.path.isfile(header):
    with open(header, encoding="utf-8") as f:
        text = f.read()
    # Matched without the comment, so headers patched from the script's old place still count.
    if "#define MAX_WIDTH 1024" not in text:
        if OLD not in text:
            raise SystemExit(f"patch_lvgl_gif.py: '{OLD}' not found in {header}; check the new LVGL version")
        with open(header, "w", encoding="utf-8") as f:
            f.write(text.replace(OLD, NEW))
        print("patch_lvgl_gif.py: GIF MAX_WIDTH raised to 1024")
else:
    # Without the patch the tutorials would only fail at runtime (GIF_TOO_WIDE), so stop here.
    raise SystemExit(f"patch_lvgl_gif.py: {header} not found; did the LVGL folder move?")
