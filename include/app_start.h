#pragma once

#include "screens.h"

// Set in platformio.ini: 1 = after loading, show the dashboard; 0 = go straight to the app
// screens; for an admin learner, a Dashboard button on the profile opens the device dashboard and
// one on the shop page opens the shop dashboard (item prices), after DASHBOARD_PIN is entered.
#ifndef DEVELOPER_MODE
#define DEVELOPER_MODE 1
#endif

#ifndef DASHBOARD_PIN
#define DASHBOARD_PIN "1234"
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
