# PlatformIO pre-build script (see extra_scripts in platformio.ini).
#
# Reads the LoRaWAN OTAA values from .env in the project folder and passes them to the compiler as
# LORA_DEV_EUI, LORA_JOIN_EUI, LORA_APP_KEY and LORA_NWK_KEY (see board_config.h). .env is
# gitignored, so the keys never end up in the repository; copy .env.example to .env and fill in the
# values from ChirpStack. Without .env the firmware still builds, but LoRaWAN stays off.
import os
import re

Import("env")  # noqa: F821  (provided by PlatformIO)

# Name in .env -> number of hex digits.
VALUES = {
    "LORA_DEV_EUI": 16,
    "LORA_JOIN_EUI": 16,
    "LORA_APP_KEY": 32,
    "LORA_NWK_KEY": 32,
}

path = os.path.join(env.subst("$PROJECT_DIR"), ".env")


def read_env(file_path):
    values = {}
    with open(file_path, encoding="utf-8") as f:
        for number, line in enumerate(f, 1):
            line = line.strip()
            if not line or line.startswith("#"):
                continue
            if "=" not in line:
                raise SystemExit(f"load_env.py: .env line {number} has no '=': {line}")
            name, value = line.split("=", 1)
            values[name.strip()] = value.strip().strip("\"'")
    return values


if not os.path.isfile(path):
    print("load_env.py: no .env found; LoRaWAN is off (copy .env.example to .env)")
else:
    found = read_env(path)
    defines = []
    for name, digits in VALUES.items():
        # Spaces, colons and dashes, as ChirpStack may show them, are allowed.
        value = re.sub(r"[\s:\-]", "", found.get(name, ""))
        if value.lower().startswith("0x"):
            value = value[2:]
        if not re.fullmatch(rf"[0-9A-Fa-f]{{{digits}}}", value):
            raise SystemExit(f"load_env.py: {name} in .env must be {digits} hex digits")
        if digits == 16:
            defines.append((name, f"0x{value}ULL"))
        else:
            data = ",".join(f"0x{value[i:i + 2]}" for i in range(0, digits, 2))
            defines.append((name, "{" + data + "}"))
    env.Append(CPPDEFINES=defines)
    print("load_env.py: LoRaWAN values loaded from .env")
