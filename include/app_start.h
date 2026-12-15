#pragma once

#include "screens.h"

// Set in platformio.ini: 1 = after loading, show the dashboard; 0 = go straight to the app
// screens; for an admin learner, a Dashboard button on the profile opens the device dashboard and
// one on the shop page opens the shop dashboard (item prices), after the dashboard PIN is entered
// (pin_service.h: chosen on the board the first time, only a hash of it is saved).
#ifndef DEVELOPER_MODE
#define DEVELOPER_MODE 1
#endif

// Forgotten dashboard PIN: build and flash once with -D RESET_DASHBOARD_PIN=1, which forgets the
// saved PIN at start-up, then flash a normal build again; the next admin chooses a new PIN.
#ifndef RESET_DASHBOARD_PIN
#define RESET_DASHBOARD_PIN 0
#endif

// Set in platformio.ini: 1 = the energy overview comes before choosing a learner (at start-up,
// and when going back to choosing a learner from Chapters or the profile); 0 = skip it for now
// and go straight to choosing a learner. The nav bar's battery button always opens it.
#ifndef ENERGY_OVERVIEW_FIRST
#define ENERGY_OVERVIEW_FIRST 1
#endif

#if ENERGY_OVERVIEW_FIRST
#define FIRST_APP_SCREEN SCREEN_ID_AI_FORECAST
#else
#define FIRST_APP_SCREEN SCREEN_ID_HOME_PAGE
#endif
