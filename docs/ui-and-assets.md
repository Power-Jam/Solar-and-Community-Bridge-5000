# UI and assets

How the screens are made, how the generated code gets into the firmware, how C++ code works together with the EEZ flows, and how pictures, layers, fonts and GIFs get onto the device.

- [Overview](#overview)
- [EEZ Studio workflow](#eez-studio-workflow)
- [Generated code](#generated-code)
- [Working with EEZ from C++](#working-with-eez-from-c)
- [Flow global variables](#flow-global-variables)
- [Design conventions](#design-conventions)
- [Pictures](#pictures)
- [The `.lay` layer format](#the-lay-layer-format)
- [Adding or changing a picture](#adding-or-changing-a-picture)
- [Fonts](#fonts)
- [Tutorial GIFs](#tutorial-gifs)
- [Storage budget](#storage-budget)
- [Local helper tools](#local-helper-tools)

---

## Overview

```mermaid
flowchart LR
    FIGMA[Figma designs] --> EEZ[EEZ Studio project<br/>sibling repo]
    FIGMA --> PICS[Cropped JPGs + .lay layers<br/>sd/assets]
    EEZ -->|build: src/ui| GEN[src/eez + include/eez]
    GEN --> FW[Firmware]
    CPP[C++ app code<br/>services, app, assets] --> FW
    PICS -->|pio run -t uploadfs| FLASH[LittleFS in flash]
    FLASH -->|sd-media task at start-up| PSRAM[Decoded in PSRAM]
    PSRAM -->|screen_backgrounds| FW
```

Three sources together make what is on screen:

1. **EEZ Studio** defines the screens: layout, containers, labels, buttons, image widgets (empty), styles, fonts, and **flows** (what a button does, which panel shows).
2. **Pictures** in `sd/assets/` are put on EEZ's empty image widgets by `screen_backgrounds.cpp`.
3. **C++ code** adds what flows cannot do: learners, the shop, the lesson logic, the battery pill, the dashboards.

## EEZ Studio workflow

The screens live in a **separate repository** next to this one:

```
../eez-studio-project/10inch_no_Images/10inch_no_Images.eez-project
```

> **Use the matching branch.** Check out the branch of the EEZ repository with the same name as the firmware branch before you build. Generated code from another branch can refer to screens or objects that the firmware does not have, or the other way round.

### Steps

1. **Edit** the project in EEZ Studio (LVGL 9 project, 1024 × 600).
2. **Build** it. In the GUI: *Build*. Or headless:
   ```bash
   "$LOCALAPPDATA/Programs/eezstudio/EEZ Studio.exe" --build-project "<absolute path>/10inch_no_Images.eez-project"
   ```
   The headless build leaves a stray `[object Object]/catalog-version.json` folder next to the project. Delete it.
3. **Copy** the output from the EEZ project's `src/ui/` into the firmware:

   | From (EEZ project) | To (firmware) |
   |---|---|
   | `src/ui/*.c`, `src/ui/*.cpp` | `src/eez/` |
   | `src/ui/fonts/*.c` | `src/eez/fonts/` |
   | `src/ui/*.h` | `include/eez/` |

   The files must stay byte-identical apart from line endings (CRLF). **Do not copy `actions.c`**: the hand-written one in `src/actions.c` stays.
4. **Build and flash** the firmware.
5. If the build fails because an `objects.xxx` no longer exists, a screen or widget was renamed or removed in EEZ. Fix the C++ code that uses it (search for the name).

### Fonts in a headless build

A headless `--build-project` does **not** write the font `.c` files (EEZ extracts fonts in a web worker, which does not run headless). Either build once in the GUI, or run EEZ's bundled `lv_font_conv` with the same arguments EEZ uses. See [Fonts](#fonts).

## Generated code

| File | Contents |
|---|---|
| `include/eez/screens.h`, `src/eez/screens.c` | `ScreensEnum` (17 screens), the `objects` struct with a pointer to every named widget, `create_screen_*` functions |
| `include/eez/vars.h` | `FlowGlobalVariables` enum |
| `include/eez/actions.h` | Native actions the flows call (`action_change_screen`) |
| `include/eez/styles.h`, `src/eez/styles.c` | Shared styles |
| `include/eez/fonts.h`, `src/eez/fonts/*.c` | Quicksand fonts |
| `include/eez/images.h`, `src/eez/images.c` | Image table (**empty**: all pictures come from storage) |
| `include/eez/ui.h`, `src/eez/ui.c` | `ui_init()`, `ui_tick()`, and the flow `assets[]` blob |
| `include/eez/eez-flow.h`, `src/eez/eez-flow.cpp` | The EEZ Flow runtime |
| `src/eez/.eez-project-build` | List of generated files |
| `src/actions.c` | **Hand-written** stubs for the native actions |

> Never edit generated files by hand. The next export overwrites them.

### Screens

| ID | Name in EEZ |
|---|---|
| 1 | HomePage |
| 2 | UserListView |
| 3 | UserCreation |
| 4 | Chapters |
| 5 | Roadmap |
| 6 | Level1 |
| 7 | Level2 |
| 8 | TestingSensors |
| 9 | ProfilePage |
| 10 | ShopPage |
| 11 | AIForecast |
| 12 | TutorialAddUser |
| 13 | TutorialEnergyOverview |
| 14 | TutorialShop |
| 15 | TutorialLevel |
| 16 | AvatarShopPage |
| 17 | ClearSensors |

## Working with EEZ from C++

Everything below runs on the **LVGL task** only.

**Reach a widget** through the `objects` struct (from `screens.h`):

```cpp
lv_label_set_text(objects.profile_name, user->name);
```

**React to a widget** with a normal LVGL event callback. EEZ's own flow handler runs too:

```cpp
lv_obj_add_event_cb(objects.home_next, on_next, LV_EVENT_CLICKED, nullptr);
```

**React to a screen opening or closing:**

```cpp
lv_obj_add_event_cb(objects.shop_page, on_shop_load, LV_EVENT_SCREEN_LOAD_START, nullptr);
```

**Read and write flow variables:**

```cpp
int32_t coins = eez::flow::getGlobalVariable(FLOW_GLOBAL_VARIABLE_CURRENT_COINS).getInt32();
eez::flow::setGlobalVariable(FLOW_GLOBAL_VARIABLE_SHOW_OVERLAY, eez::BooleanValue(true));
```

**Change screen** through the flow engine (so the flows stay in sync):

```cpp
eez_flow_set_screen(SCREEN_ID_HOME_PAGE, LV_SCR_LOAD_ANIM_FADE_IN, 300, 0);
```

**Things to watch out for:**

- A flow can **re-create or reset** widgets, for example "Reload" puts the generated picture back. Code that changes a generated widget sometimes has to set it again every tick (see `show_pick()` and `check_clear()` in the lesson).
- The flow's handler for a click may run **in the next flow tick**, after your callback. The lesson's `on_next_clicked` depends on that order.
- Overriding a generated text must be done **after** `ui_tick()`, or the generated text comes back (the lesson's "Next" label).
- A screen can be **rebuilt**, which gives its widgets new addresses. `battery_indicator` checks for this and attaches itself to the new button.
- Screens built in code (dashboards, splash) are plain LVGL screens, not EEZ screens.

## Flow global variables

From `include/eez/vars.h`:

| Variable | Type | Set by | Used for |
|---|---|---|---|
| `currentLevel` | int | EEZ (roadmap) | Which level is being played; lesson code only acts on level 1 |
| `highestUnlockedLevel` | int | `users_service` ↔ EEZ | Per learner; the level flow raises it on completion |
| `currentCoins` | int | `users_service` ↔ EEZ, `avatar_shop` | Per learner; the lesson flow adds coins, the avatar shop takes them |
| `itemCost` | int | `avatar_shop` | Price shown in the avatar popup (20) |
| `showOverlay` | bool | `shop_service`, `avatar_shop` | Opens the product / item popup |
| `levelStep` | int | EEZ | Used by the EEZ flows |
| `rightTag` | – | EEZ | Used by the EEZ flows; not read by the firmware |
| `currentPanel` | int | EEZ + `lesson_service` | The lesson step |
| `lessonChoice` | int | `lesson_service` | Story in lesson 1 (1 battery, 2 lamp, 3 house) |
| `sessionsPossible` | – | EEZ | Energy overview card |
| `remainingBatteryLife` | – | EEZ | Energy overview card |
| `forecastMode` | int | EEZ | 0 = energy overview on the way to the learner choice, 1 = from the battery pill |
| `sensorsOccupied` | – | EEZ | ClearSensors page; not read by the firmware |

## Design conventions

These rules keep PSRAM use low and the screens easy to change. Follow them for new screens.

1. **No text in pictures.** Every title, caption, tutorial text and price is an **EEZ label** placed over its picture. Text changes then need no new pictures.
2. **Text buttons are real EEZ buttons.** Fill, radius and text are EEZ styles. The icon on a button is a small transparent `.lay` in `sd/assets/buttons/`, registered with `BUTTON_ICON(...)`.
3. **Flat shapes are drawn by EEZ.** Cards, frames, pills and the screen colour are EEZ containers and styles, not pictures.
4. **Only real pictures are files, cropped to their picture area.** A decoded full-screen JPG costs 1.2 MB of PSRAM. The home page, user list, craft shop and tutorials have **no** background picture any more. Roadmap, profile, chapters, user creation and avatar shop use pictures cropped to where the illustration is; the EEZ image widget sits at the crop's origin.
5. **Reused small elements are transparent `.lay` layers.** For example the roadmap's level marker is 3 layers (`level`, `level-ongoing`, `level-done`) shared by every level instead of one crop per position.
6. **Popups:** the close ✕, avatar tiles and chapter cards are still pictures.
7. **The nav bar** pills (Back, User selection, Help) are EEZ-drawn: container + icon `.lay` + label, under transparent hit buttons.

## Pictures

### Where they are

| Folder | Contents |
|---|---|
| `sd/assets/*.jpg` | Cropped screen pictures (`chapter-background`, `roadmap-background`, `profile-background`, `user-creation-background`, `avatar-shop-background`), popups (`overlay-product`, `overlay-buy-wear`), arrows, `SCB5000_Logo.jpg` |
| `sd/assets/level*.lay` | Roadmap level markers |
| `sd/assets/avatars/` | `avatar-N-210.jpg`, `-90`, `-42`, `-nav` for N = 1..9 (sizes for Home centre, Home sides, list rows, nav bar) |
| `sd/assets/buttons/` | Button icons (`bag`, `cancel`, `check`, `lightbulb`, `next`, `play`, `plus`, `search`, `user`, `users`) |
| `sd/assets/nav/` | Nav bar icons (`back-icon`, `help-icon`, `user-icon`), battery and coins pills |
| `sd/assets/figure/` | Dress-up figure: `base-N`, `hair-back-N[-hat]`, `hair-front-N[-hat]`, `item-1..12` (some with `-seated` or `-back` variants), `shoes-default[-seated]` |
| `sd/assets/shop/` | Avatar shop: `item-N.jpg` (popup), `item-N-outfit.jpg` (profile outfit), `outfit-empty.jpg`, `icon-buy.jpg`, `icon-wear.jpg` |
| `sd/assets/lesson1/` | Lesson 1 tiles and pictures, `keep-up.lay` |
| `sd/assets/tutorial/` | 4 GIFs |

The craft shop's product photos are **not** here. They are downloaded from the shop server (see [shop-api.md](shop-api.md#product-photos)).

### Paths

- On the device, files are under `/sdcard/...` (both storage kinds are mounted there).
- LVGL and the code use `S:/assets/...`. `S:` is the POSIX file system driver letter (`LV_FS_POSIX_LETTER=83`), mapped to `/sdcard`.

### How they load

1. `screen_backgrounds_init()` registers every file, **in display order**: the splash logo first, then backgrounds and button icons, then avatars, figure layers, shop items and lesson 1 pictures.
2. The `sd-media` task decodes them one by one into PSRAM.
3. `screen_backgrounds_tick()` takes each decoded picture and sets it on every widget that uses that file. Widgets sharing a file share its pixels.
4. Code that picks pictures at runtime (avatars, figure layers) asks `screen_backgrounds_image(path)` and re-checks when `screen_backgrounds_version()` changes.

### JPG requirements

- **Baseline** JPG (not progressive), at most **4 MB**, at most 1024 × 600 (larger is scaled down by 2, 4 or 8).
- The existing pictures are Figma renders saved at quality 95 with 4:2:0 chroma subsampling.

## The `.lay` layer format

A `.lay` file is a picture with transparency, stored **ready to draw**, so loading it is just a file read.

```
Offset  Size        Field
0       4           "LAY1" (magic)
4       2           x       (uint16 little-endian) position on its canvas
6       2           y       (uint16 LE)
8       2           width   (uint16 LE, ≤ 1024)
10      2           height  (uint16 LE, ≤ 600)
12      w*h*2       pixels, RGB565 little-endian, row by row
...     w*h         alpha, one byte per pixel, row by row
```

LVGL draws it as `LV_COLOR_FORMAT_RGB565A8`. The `x`, `y` fields let a layer cut from a larger canvas (for example one piece of the 200 × 300 avatar figure) be placed at the right spot: `screen_backgrounds_layer(path, &x, &y)` returns them.

The layers are made by local Python scripts in `tools/` from Figma renders (see [Local helper tools](#local-helper-tools)).

## Adding or changing a picture

**Replacing an existing picture:** overwrite the file in `sd/assets/` (same name, same size), then run `pio run -t uploadfs`.

**Adding a new picture to an EEZ widget:**

1. Add an **image widget** in EEZ where the picture goes (leave its source empty), give it a name, build and copy the code.
2. Put the file in `sd/assets/...` (cropped, baseline JPG, or a `.lay` if it needs transparency).
3. Register it in [src/assets/screen_backgrounds.cpp](../src/assets/screen_backgrounds.cpp), in the `backgrounds[]` table:
   ```cpp
   {&objects.my_new_image, "S:/assets/my-new-picture.jpg"},
   ```
   Put it **higher** in the table if it shows early.
4. Rebuild the firmware **and** run `uploadfs`.

**A picture chosen at runtime** (no fixed widget): add the path to the extra file list in `screen_backgrounds.cpp` (where the avatar and figure files are), and set it from code with `screen_backgrounds_image(path)`.

**Removing a picture:** remove its line from the table and delete the file. Unused files still take flash space, and registered files take PSRAM.

## Fonts

| Font | Where from | Used by |
|---|---|---|
| Quicksand Bold 8–38 | EEZ project fonts (`ui_font_quicksand_bold_*`) | EEZ screens; Bold 38 for lesson sentences; Bold 14 also has curly quotes (U+2018–2019, U+201C–201D) |
| Quicksand SemiBold 10–14 | EEZ project fonts, from a weight-600 instance of the variable Quicksand font | Text buttons |
| Quicksand Medium 13 | EEZ project font | Small text |
| Montserrat 14, 16, 20, 24, 28, 48 | Built into LVGL (`LV_FONT_MONTSERRAT_*`) | Screens built in code: dashboards, shop cards, splash |
| UNSCII 8 | Built into LVGL | Terminals on the dashboards |

**Making a font `.c` file without the GUI:** run EEZ's bundled `lv_font_conv` through EEZ's own Electron as Node:

```bash
ELECTRON_RUN_AS_NODE=1 "$LOCALAPPDATA/Programs/eezstudio/EEZ Studio.exe" script.js
```

where `script.js` requires `lv_font_conv` from `resources/app.asar/node_modules/lv_font_conv/lib/...` and passes the same arguments EEZ's font extractor uses. Copy the result to `src/eez/fonts/`.

## Tutorial GIFs

- Four GIFs in `sd/assets/tutorial/`, 663 × 388 pixels.
- LVGL's GIF decoder normally refuses GIFs wider than 480 px. `scripts/patch_lvgl_gif.py` raises that limit to 1024 before every build (see [getting-started.md](getting-started.md#what-happens-during-a-build)).
- Each playing GIF takes a ~0.5 MB frame buffer from LVGL's heap (RGB565). Only one plays at a time.
- To fit in flash, the GIFs were re-encoded smaller with a local script (`tools/shrink_gif.py`).

## Storage budget

| | Size |
|---|---|
| LittleFS partition | ~9.9 MB |
| Current `sd/` contents | ~7.8 MB |

Check the free space on the device dashboard's MEMORY card ("Files") before adding large files. `uploadfs` fails if `sd/` does not fit.

## Local helper tools

The `tools/` folder holds one-off scripts that made the pictures and edited the EEZ project. It is in `.gitignore`: **only files that the build uses automatically are kept in git**. Build-time scripts go in `scripts/` instead.

Local tools the team used (the code no longer names them; it only says "a local helper script, not in git"):

| Tool | Made |
|---|---|
| `tools/slim-backgrounds/` (`slim.py`, `eez_slim.py`) | Cropped the screen pictures and moved the EEZ widgets to the crop origin |
| `tools/button-icons/cut_buttons.py` | Cut the button icons out of the Figma renders as `.lay` |
| `tools/real-text/` (`texts.py`, `measure.py`, `make_text.py`, `eez_add_text.py`) | Removed text from pictures and added it as EEZ labels |
| `tools/lesson1-text/` | Lesson 1 text and font sources |
| `make_level_layers.py` | The three roadmap level layers |
| `shrink_gif.py` | Smaller tutorial GIFs |

Ask the team member who made them if you need them. If a tool becomes part of the normal build, move it to `scripts/` and hook it into `platformio.ini`.
