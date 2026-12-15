# Dashboards

The device has two dashboards for staff and developers, both built in C++ with LVGL (not in EEZ):

- the **device dashboard**: sensors, power, RFID readers, memory, WiFi and LoRaWAN;
- the **shop dashboard**: the craft shop's stock, products, orders and server connection.

- [Getting in: Dashboard buttons and the PIN](#getting-in-dashboard-buttons-and-the-pin)
- [Device dashboard](#device-dashboard)
- [WiFi screen](#wifi-screen)
- [LoRa page](#lora-page)
- [Shop dashboard](#shop-dashboard)

---

## Getting in: Dashboard buttons and the PIN

*Code: `create_dashboard_access()` and the PIN dialog in [src/dashboard/landing_screen.cpp](../src/dashboard/landing_screen.cpp); the PIN itself in [src/services/pin_service.cpp](../src/services/pin_service.cpp)*

| Button | Where | Opens |
|---|---|---|
| **Dashboard** | Profile page, top row | Device dashboard |
| **Dashboard** | Craft shop page, right of the title | Shop dashboard |

| | `DEVELOPER_MODE=0` | `DEVELOPER_MODE=1` |
|---|---|---|
| Who sees the buttons | Only admin learners (checked again every tick, so switching learners hides them) | Everyone |
| PIN | The dashboard PIN is asked every time | No PIN |
| After the splash | App | Device dashboard |

The PIN dialog is a number pad (0–9, ⌫, ✓) on LVGL's top layer, so the same dialog serves both pages. **One PIN** opens both dashboards, for every admin.

### Choosing the PIN (first time)

There is no PIN in the firmware. The **first time** an admin presses a Dashboard button, the dialog asks:

1. **"Choose a new PIN"**: 4 to 8 digits ("Use 4 to 8 digits" if it is shorter).
2. **"New PIN again"**: the same PIN. If the two differ: "The two PINs differ, try again", and it starts over.

The PIN is saved and the dashboard opens.

### Entering the PIN

- **"Enter PIN"**, then ✓. A right PIN opens the dashboard.
- A wrong PIN shows **"Wrong PIN, try again"**.
- **Lock-out:** the first 5 wrong tries are free. After that, each try has to wait, longer after every further wrong one: **30 s, 1 min, 2 min, 4 min, 8 min, then 15 min** each time. The dialog shows "Too many wrong tries: wait N s". Tries during the wait are refused and do not count.
- The count of wrong tries is saved, so a **restart does not skip the wait** (the wait starts again from the restart). A right PIN resets the count.
- **Cancel** or tapping outside closes the dialog. Leaving the page clears a half-typed PIN.

### Changing the PIN

On the "Enter PIN" step, press **Change PIN** (next to Cancel):

1. **"Enter the current PIN"** (wrong tries count for the lock-out).
2. **"Choose a new PIN"** and **"New PIN again"**, as above.
3. "New PIN saved"; the dialog goes back to "Enter PIN".

### How the PIN is stored

Only a **salted hash** is saved, never the PIN itself: PBKDF2-HMAC-SHA256 with a random 16-byte salt and 10 000 iterations (about 0.1 s per try on the ESP32-P4), in NVS namespace `dash-pin` (keys `record` and `failures`). The hash is compared in constant time. Reading the flash therefore does not reveal the PIN, although a 4-digit PIN could still be found by trying every value against a copied hash; a longer PIN makes that much harder.

### Forgotten PIN

1. Build and flash once with `RESET_DASHBOARD_PIN=1`, for example by adding `-D RESET_DASHBOARD_PIN=1` to `build_flags` in `platformio.ini`. At start-up the saved PIN is forgotten (`[PIN] RESET_DASHBOARD_PIN: the dashboard PIN is forgotten; choose a new one`).
2. **Remove the flag** and flash a normal build again. Otherwise the PIN is forgotten at every start-up.
3. The next admin who presses a Dashboard button chooses a new PIN.

Learners, WiFi networks and other settings are kept. A developer-mode build (`DEVELOPER_MODE=1`) also opens the dashboards without a PIN, but does not change the saved PIN.

---

## Device dashboard

*Code: [src/dashboard/landing_screen.cpp](../src/dashboard/landing_screen.cpp)*

A dark "FIELD STATION — ENERGY / LOCATION / LORAWAN" screen.

### Header

| Element | Shows |
|---|---|
| Clock | Local time (SAST), updated every second, with its source below: "GPS", "WiFi" or "Waiting for GPS or WiFi". After a soft restart the ESP32 clock can be valid before either source has set it. |
| **WiFi setup** | Opens the [WiFi screen](#wifi-screen) |
| Status line | WiFi status and storage status, for example `MyNet / 192.168.1.20 \| Flash ready` |

### Cards

| Card | Content | Updated |
|---|---|---|
| **Solar** (top row) | SOLAR VOLTAGE, SOLAR CURRENT, SOLAR POWER from the INA226 | Every second |
| **Battery** (second row) | BATT VOLTAGE, BATT CURRENT, BATT POWER from the INA260 | Every second |
| **BATTERY** (tall card on the right) | Battery % from the gauge, `--%` without a reading | Every second |
| **TEMPERATURE** | °C from the DS18B20, or "Sensor not found" | Every second |
| **GPS POSITION** | Latitude, longitude and satellites, or why there is no fix | Every second |
| **MEMORY** | PSRAM, RAM, firmware and files: used/total. A line turns red above 85 %. | Every 2 s |
| **RFID READERS** | One panel per reader: connected or "Not found", its SS pin and chip ("SS GPIO28 / MFRC522 v2"), and the piece on it with its UID, or "Waiting for a tag". The shared SPI pins are listed too. | 4 times a second, redrawn only on change |
| **CHIRPSTACK** | LoRaWAN status, last downlink, **Info** button (opens the [LoRa page](#lora-page)) | On change |
| **SEND VIA LORA** | Four buttons: **Temp**, **Energy**, **GPS**, **Memory**. Each queues that uplink at once (the airtime limit still applies). | – |
| **My screens** | Leaves the dashboard for the app (`FIRST_APP_SCREEN`) | – |

A sensor that is missing shows as "not found" or `--`. It does not stop the rest of the dashboard.

---

## WiFi screen

*Code: [src/dashboard/wifi_screen.cpp](../src/dashboard/wifi_screen.cpp)*

Works like the WiFi settings on a phone. Supports WPA/WPA2 Personal and open networks.

- **The list:** the network in use first ("Connected"), then all networks in range, strongest first. Each row shows a 4-bar signal indicator, whether it is secured, and whether it is saved ("Saved - secured", "Saved - open").
- **Refresh:** scan now. The list also refreshes every **15 s** while the screen is open, but not while a password is being typed or a choice is open.
- **Tap a network:**
  - **open network** → connects straight away;
  - **saved network** → a sheet with **Connect** (with the saved password), **Forget** and **Cancel**;
  - **new secured network** → the password page with the keyboard.
- **Other network...** at the end of the list: for a hidden network. Asks for the name (SSID) and the password.
- **Password check:** 8–63 characters, or exactly 64 hex digits; empty for an open network.
- **Saved networks:** a list of all saved networks, also those out of range, with Connect and Forget. Up to **5**. "The strongest one in range is used; the others when it is gone."
- **Close** returns to the device dashboard.

A network is only saved once it has really connected. A wrong password therefore never ends up in the saved list.

---

## LoRa page

*Code: [src/dashboard/lora_screen.cpp](../src/dashboard/lora_screen.cpp)*

Opened with **Info** on the CHIRPSTACK card.

### DETAILS (left)

| Line | Example |
|---|---|
| Connection | Joined / Not joined yet |
| Network | EU868 / LoRaWAN 1.1 / Class A |
| Device EUI | `70B3D57ED0079BC7` |
| Channel | EU868 / 868.3 MHz / SF7 / Class A |
| Transmit power | power of the last uplink, max 10 dBm |
| Uplinks sent | count since start-up, with the frame counter |
| Last uplink | type and how long ago ("Energy, 12 s ago") |
| Time on air | of the last uplink |
| Airtime last hour | sum over the last 60 minutes (joins included), against the limit |
| Next send | "allowed now" or "in N s (airtime limit)" |
| Auto send | "every 1 min, all readings" or "off (buttons only)" |
| Downlinks | count, and how long ago |
| Downlink signal | RSSI and SNR of the last downlink |

### TERMINAL (right)

"LoRa messages, newest at the bottom": the last 40 `[LoRa]` log lines with their time, exactly as on the serial monitor. It scrolls to the newest line automatically.

**Back** returns to the device dashboard.

---

## Shop dashboard

*Code: [src/dashboard/shop_dashboard.cpp](../src/dashboard/shop_dashboard.cpp)*

The admin's tool for the craft shop. **All data lives on the shop's web server** (see [shop-api.md](shop-api.md)). The dashboard shows the server's data and sends changes to it. After every change the data is loaded again, so the screen always shows what the server now has.

The dashboard is created when it opens and **deleted when it closes**, so it uses no memory the rest of the time. **Close** returns to the shop page.

### Tabs

#### Stock

Every **active** product:

| ID | Product | Category | On hand | Reorder at | Status |
|---|---|---|---|---|---|

- Status **OK** (green) or **REORDER** (red) when stock ≤ reorder level.
- Made-to-order products show "Made to order" without numbers.
- Summary: "N active product(s), M to reorder."
- Buttons: **New stock** and **Adjust** (see [stock forms](#stock-forms)).

#### Low stock

The products at or below their reorder level, **furthest below first**:

| ID | Product | On hand | Reorder at | Below by |
|---|---|---|---|---|

"Every stocked product is above its reorder level." when there are none.

#### Products

Every product, **inactive ones too**:

| ID | Name | Category | Price | Unit cost | Reorder | Active |
|---|---|---|---|---|---|---|

- **Tap a row** to edit the product. **New product** adds one.
- Inactive products are not shown in the shop.

#### Orders

The newest **100** orders (highest id first):

| Order | Date | Products | Total | Status |
|---|---|---|---|---|

- The **Status** dropdown on each row (Pending, Completed, Returned, Cancelled) saves a new status on the server at once.
- **Tap a row** for the order's details: every line with quantity, price each and subtotal, the total, and the status.
- Orders are **not** created on the device. They come from the shop's own system.

#### Server

- **Connection:** the server address, the login email, the password as **"Saved"** (or `-` when none is saved; the password itself is never shown), and the status ("Connected as ...", "Wrong email or password (HTTP 401)", "Server not reachable (...)").
- **Edit:** a form for the server address (must start with `http://`), email and password. **Save** stores them and tests the connection at once.
  - The password field always starts **empty**: the saved password never goes back to the screen. With a password saved, the field says "Saved: leave empty to keep it".
  - Leaving it empty keeps the saved password, but **only if the address and email stay the same**. For a new address or email the password must be typed again ("Type the password (needed for a new address or email)."), so a saved password is never sent to a server or account it was not typed for.
- **Test:** log in again.
- **Terminal:** everything the API task does: each request with method, path, HTTP status, size and duration; photo downloads; outcomes. Warnings in amber, errors in red. It follows new lines unless you scrolled up.

The Server tab also works without a connection, because that is where you set it up.

### Product form

| Field | Rules |
|---|---|
| Name | Required, up to 63 characters ("For example: Beaded bracelet") |
| Category | Dropdown: the server's categories, then those already used by products, then "Other" |
| Price (R) | Amount in Rand, for example `320` or `74.60` (comma also accepted) |
| Unit cost (R) | Same |
| Reorder level | Whole number, 0 or more (digits only) |
| Made to order | Switch |
| Active | Switch; inactive = not in the shop |

- The maker, description and "ceremonial item" flag are not on the form. Editing a product sends back the values it already had for them, so they are kept. Change them on the server.
- A new product starts **without stock and without a photo**. Photos are added on the server.
- Saving an existing product keeps the **server's** current stock, even if it changed while the form was open. Stock is only changed with the stock forms.

### Stock forms

**New stock:** "Products that were made and brought in: added to the stock on hand."
- Choose a product (active, kept in stock), fill in the quantity (whole number, 1 or more).
- Shows "On hand: 12 → 17" before you save.

**Adjust stock:** "Take damaged units off, or set the stock to what was counted."
- **Reason: Damaged** → units damaged (1 or more, not more than on hand) are taken off.
- **Reason: Stock count** → the stock is set to the counted number (0 or more, must differ from the current stock).

Both go through the server: the device fetches the product's latest stock, changes it and saves it back.

### Busy and errors

- While a change is running, a second one says "The server is still busy with the last change: try again in a moment."
- Outcomes and errors are written in the terminal on the Server tab, for example `OK: Beaded bracelet: stock 12 -> 17` or `FAILED: Saving the product: ... (HTTP 422)`.
