# User guide

This guide describes every screen of the device: what a learner or admin sees, what each button does, and which code is behind it. The screens are designed in EEZ Studio. The behaviour that EEZ flows cannot do is added in C++ (named per screen below).

- [Screen map](#screen-map)
- [Splash screen](#splash-screen)
- [The nav bar](#the-nav-bar)
- [Choosing a learner (Home)](#choosing-a-learner-home)
- [User list](#user-list)
- [User creation](#user-creation)
- [Chapters and roadmap](#chapters-and-roadmap)
- [Lessons](#lessons)
- [Profile](#profile)
- [Avatar shop](#avatar-shop)
- [Craft shop](#craft-shop)
- [Energy overview](#energy-overview)
- [Tutorials](#tutorials)
- [Admins and the dashboards](#admins-and-the-dashboards)

---

## Screen map

The device has 17 EEZ screens plus several screens built in code. The arrows are the most important ways between them. The exact transitions are defined in the EEZ flows.

```mermaid
flowchart TD
    SPLASH([Splash: logo + loading bar]) -->|DEVELOPER_MODE=1| DEVDASH[Device dashboard]
    SPLASH -->|ENERGY_OVERVIEW_FIRST=1| AIF[Energy overview<br/>AIForecast]
    SPLASH -->|default| HOME[Home: choose a learner]
    AIF --> HOME
    HOME -->|Users| LIST[User list + search]
    LIST -->|Add user| CREATE[User creation]
    HOME -->|no learners yet| CREATE
    HOME -->|Tutorial| TUT1[Tutorial: Add a user] --> TUT2[Tutorial: Energy overview] --> TUT3[Tutorial: Shop] --> TUT4[Tutorial: Level]
    HOME -->|Start learning| CHAP[Chapters]
    CREATE -->|Confirm| CHAP
    CHAP -->|View lessons| ROAD[Roadmap]
    ROAD --> L1[Level 1 lesson]
    ROAD --> L2[Level 2: no lesson yet]
    CHAP -.nav bar.-> PROF[Profile]
    PROF -->|Craft shop| SHOP[Craft shop]
    PROF -->|Avatar shop| AVS[Avatar shop]
    PROF -->|Dashboard + PIN<br/>admins only| DEVDASH
    SHOP -->|Dashboard + PIN<br/>admins only| SHOPDASH[Shop dashboard]
    DEVDASH -->|WiFi| WIFI[WiFi screen]
    DEVDASH -->|LoRa Info| LORA[LoRa page]
    DEVDASH -->|My screens| HOME
```

| EEZ screen (`SCREEN_ID_...`) | Shown as | Code behind it |
|---|---|---|
| `HOME_PAGE` | Choose a learner (carousel) | `users_service` |
| `USER_LIST_VIEW` | All learners with search | `users_service` |
| `USER_CREATION` | New learner: name, avatar, admin box | `users_service` |
| `CHAPTERS` | Choose a chapter | EEZ only |
| `ROADMAP` | Lesson roadmap with level markers | EEZ + `screen_backgrounds` (markers) |
| `LEVEL1` | Lesson 1 | `lesson_service`, `lesson_effects` |
| `LEVEL2` | Lesson 2 placeholder | EEZ only |
| `CLEAR_SENSORS` | "Take all tiles off the sensors" | EEZ |
| `TESTING_SENSORS` | Sensor test page from the design | EEZ only |
| `PROFILE_PAGE` | Learner profile, figure, outfit, history | `avatar_shop`, `users_service`, Dashboard button from `landing_screen` |
| `SHOP_PAGE` | Ndebele craft shop catalogue | `shop_service`, `product_images`, Dashboard button from `landing_screen` |
| `AVATAR_SHOP_PAGE` | Clothes for the avatar | `avatar_shop` |
| `AI_FORECAST` | Energy overview | `energy_overview`, `battery_indicator` |
| `TUTORIAL_ADD_USER`, `..._ENERGY_OVERVIEW`, `..._SHOP`, `..._LEVEL` | Tutorials with a GIF | `tutorial_service` |

---

## Splash screen

*Code: [src/app/splash_screen.cpp](../src/app/splash_screen.cpp)*

A black screen with the SCB5000 logo, the name "Solar & Community Bridge 5000" and a red loading bar.

The bar combines two kinds of progress:
1. **Pictures:** every file registered in `screen_backgrounds` being loaded into PSRAM.
2. **Craft shop:** the first load from the shop server counts as one step, then each product photo as one step.

The bar never goes backwards (it can only grow when the shop finds out how many photos there are). It stays at 99 % until everything is really finished. The splash closes when both parts are done, or after **60 seconds** at the latest. It then fades to:
- the **device dashboard** with `DEVELOPER_MODE=1`;
- otherwise `FIRST_APP_SCREEN`: the **energy overview** with `ENERGY_OVERVIEW_FIRST=1`, or **Home** with `0`.

The shop is only waited for when there is a chance it will load: a server is set, a WiFi network is saved, and WiFi comes up within 20 s.

---

## The nav bar

Every app screen has the same bar at the top (two layouts: with and without the coins pill).

| Element | Does |
|---|---|
| **Back** | Back to the previous screen (EEZ flow) |
| **Title** | Screen name |
| **User selection** | Back to choosing a learner |
| **Avatar** | The selected learner's avatar (`users_service` sets it on every nav bar) |
| **Coins** | The learner's coin balance; opens the avatar shop |
| **Battery pill** | Battery icon that fills with the real charge and the % next to it (`battery_indicator`). The fill turns red at ≤ 15 %. Updated every second. Opens the energy overview (on the energy overview itself it does nothing). |
| **Help** | Help / tutorials |

The battery pill shows `--%` until the battery sensor has a reading.

---

## Choosing a learner (Home)

*Code: [src/services/users_service.cpp](../src/services/users_service.cpp)*

A carousel with the selected learner in the middle (large avatar and full name) and the previous and next learner at the sides (smaller, first name only).

- **◀ / ▶** move to the previous / next learner. The choice is saved at once.
- With **one** learner, the sides are hidden. With **two**, the other learner shows only on the right.
- **Users** opens the user list.
- **Tutorial** starts the four tutorial screens.
- **Start learning** goes to Chapters with the selected learner.
- With **no learners at all**, the device goes straight to User creation.

---

## User list

All learners, one per row, with avatar and name (up to 12).

- **Search learner:** tapping the field opens the keyboard. The list filters while you type. The search is case-insensitive and matches any part of the name ("ndi" finds "Thandi").
- **Tap a row** to select that learner (the EEZ flow then goes back to Home).
- **Add user** opens User creation.

---

## User creation

- **Your name:** up to 20 characters. Leading and trailing spaces are removed.
- **Choose avatar:** one of 9 avatars. Avatar 5 uses a wheelchair; its dress-up figure is drawn seated.
- **Admin (dashboards):** tick this to let the learner open the dashboards. Only staff should be admins.
- **Confirm** stays disabled until a name is typed **and** an avatar is chosen. It creates the learner with 0 coins and level 1 unlocked, makes them the selected learner and opens Chapters.
- **Cancel** goes back without saving.

The list is full at **12 learners**. A 13th Confirm does nothing (the serial log says `[Users] Learner list is full`). There is currently no way to delete a learner on the device.

---

## Chapters and roadmap

**Chapters** shows four chapters:

1. Renewable energy
2. Electrical basics
3. How a micro grid works
4. Micro grid care

**View lessons** opens the **roadmap**: a winding road with level markers. Each marker shows one of three states, drawn from shared transparent layers:

| Layer | Meaning |
|---|---|
| `level.lay` | Locked / not started |
| `level-ongoing.lay` | The current level |
| `level-done.lay` | Completed |

Which levels are unlocked comes from the flow variable `highestUnlockedLevel`, which `users_service` keeps per learner.

---

## Lessons

**Level 1** is a complete lesson about charging a battery with the sun, played with the RFID game pieces. It has its own document: **[lesson-1.md](lesson-1.md)**.

**Level 2** exists as a screen but has no lesson logic yet.

---

## Profile

*Code: [src/app/avatar_shop.cpp](../src/app/avatar_shop.cpp) (figure and outfit), [src/dashboard/landing_screen.cpp](../src/dashboard/landing_screen.cpp) (Dashboard button)*

- **Your avatar:** the dress-up figure wearing the learner's current items.
- **Outfit preview:** six slots (head, neck, back, top, scarf, feet), each showing the worn item or an empty slot.
- **Activity history:** recent milestones and an achievement chart (from the EEZ design).
- **Craft shop** and **Avatar shop** buttons.
- **Dashboard** (top row): only for admin learners, or for everyone in developer mode. Asks for the PIN, then opens the device dashboard.

---

## Avatar shop

*Code: [src/app/avatar_shop.cpp](../src/app/avatar_shop.cpp)*

Learners spend the coins they earn in lessons on clothes for their avatar.

- **12 items**, each **20 coins**, in this grid order: hat, cap, beanie, necklace, backpack, three shirts, scarf and three pairs of shoes.
- Items are in **groups** (head, neck, back, top, scarf, feet). Wearing an item takes off any other item from the same group.
- Tap a card to open the popup with the item, its price and the learner's balance. The action button:
  - **Buy** ("20 coins") when the learner does not own it. With fewer than 20 coins it is greyed out and says "You need N more coins";
  - **Wear** ("Put it on your avatar") when owned but not worn;
  - **Take off** ("You are wearing this item") when worn.
- Owned items show an "owned" badge on their card.
- The figure updates at once, on this page and on the profile.
- What each learner owns and wears is saved in NVS (`users/items`).

The figure is built from up to 10 transparent `.lay` layers on a 200 × 300 canvas, bottom to top: bag (back part), back hair, body, shoes, top, necklace, scarf, bag (front part), front hair, hat. When a hat is worn, the hair layers switch to their `-hat` versions so the hair fits under it.

---

## Craft shop

*Code: [src/services/shop_service.cpp](../src/services/shop_service.cpp), [src/app/product_images.cpp](../src/app/product_images.cpp)*

The **Ndebele craft shop**: "Handmade by artists from our community. Tap a product to see more." It is a **catalogue only**. Nothing is bought on the device.

- A scrolling grid, 5 cards per row, one card per **active** product from the shop server, in the server's order.
- Each card shows the photo (or a picture symbol while it downloads or when there is none), the name and the price in Rand (for example `R 1 200` or `R 581.50`).
- A badge in the corner when relevant:
  - **To order** (green): made to order;
  - **Sold out** (red): stock 0;
  - **Few left** (orange): stock at or below the reorder level.
- **Tap a card** for the popup: large photo, name, category, availability ("12 in stock", "Only 2 left", "Sold out", "Made to order") and price.
- When there are no products, the grid says why: still loading, no products, or no connection (with the API status).
- Opening the page reloads the data from the server, **at most once a minute**. Changes made on the shop dashboard show here straight away.
- **Dashboard** (right of the title): admins only, with PIN. Opens the [shop dashboard](dashboards.md#shop-dashboard).

Photos are downloaded once per product and kept in memory until the device restarts. A photo changed on the server shows after a restart.

---

## Energy overview

*Code: [src/app/energy_overview.cpp](../src/app/energy_overview.cpp), [src/app/battery_indicator.cpp](../src/app/battery_indicator.cpp)*

"Good Day! Let's plan your energy", with today's date on the right (for example "Wednesday 25 November 2026").

- **Battery history & prediction in %:** a chart whose time axis is **live**. "now" with the current time stays in the middle, and full hours slide past with their grid lines, two hours either side. An hour label that would overlap "now" is hidden. Without a known time the axis only shows "now --:--".
- **Sessions possible** and **Remaining battery life** cards: from the EEZ design (flow variables `sessionsPossible` and `remainingBatteryLife`). The firmware does not compute these yet.

> **Not connected yet:** the chart line and both cards should show the prediction of the AI dashboard, sent to the device as a **downlink over LoRa**. That link still has to be built; see [development.md](development.md#downlink-from-the-ai-dashboard-for-the-energy-overview).
- Reached through the nav bar's **battery pill** (always), and before choosing a learner when `ENERGY_OVERVIEW_FIRST=1`.

The flow variable `forecastMode` tells how the screen was opened: `0` = on the way to choosing a learner, `1` = from the battery pill. With `ENERGY_OVERVIEW_FIRST=0`, a `forecastMode 0` visit skips straight on to Home.

---

## Tutorials

*Code: [src/services/tutorial_service.cpp](../src/services/tutorial_service.cpp)*

Four screens, each with an explanation and an animated GIF:

| Screen | Teaches | GIF |
|---|---|---|
| Tutorial - Add a User | How to add a learner from the Users page | `tutorial/add-user.gif` |
| Tutorial - Energy Overview | The battery icon opens the overview; sessions and time left | `tutorial/energy-overview.gif` |
| Tutorial - Shop | Profile → Shop → buying items with coins | `tutorial/shop.gif` |
| Tutorial - Level | Using the readers: replace the "?" tile with your answer | `tutorial/level.gif` |

Each GIF needs a 663 × 388 frame buffer (~0.5 MB) in LVGL's heap. Only one exists at a time: it is created when its screen starts loading and deleted when the screen leaves. In between, the background shows a still image of the clip in the same place.

---

## Admins and the dashboards

| | `DEVELOPER_MODE=0` (default) | `DEVELOPER_MODE=1` |
|---|---|---|
| After the splash | App (Home or energy overview) | Device dashboard |
| Dashboard button on Profile and Shop | Only for **admin** learners | Always |
| PIN | Asked every time (chosen the first time) | Not asked |

**The PIN dialog** is a number pad (0–9, ⌫, ✓) over a darkened screen. Cancel or tapping outside closes it. Leaving the page clears a half-typed PIN.

- **The very first time** a Dashboard button is pressed, there is no PIN yet: the dialog asks to **choose** one (4 to 8 digits) and to type it **again**. Tell the other admins; one PIN opens both dashboards.
- **After that** it asks "Enter PIN". A wrong PIN says "Wrong PIN, try again". After 5 wrong tries in a row it says "Too many wrong tries: wait N s" (30 s at first, up to 15 min).
- **Change PIN** (next to Cancel) asks for the current PIN, then the new one twice.
- **Forgotten?** A developer has to reset it with a special build. See [dashboards.md](dashboards.md#forgotten-pin).

**Making someone an admin:** tick "Admin (dashboards)" when creating the learner. There is no way to change it later on the device; create a new learner instead.

Everything on the dashboards is in **[dashboards.md](dashboards.md)**.
