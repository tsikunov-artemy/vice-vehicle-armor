![Vice Vehicle Armor — a pickup with impact marks on the windshield, hood and door](cover-v4.png)

# Vice Vehicle Armor | GTA VI vehicle armor mod

**English** · [Русский](README.ru.md)

Buy body armor, armored glass and bulletproof tires at a workshop in GTA VI Story Mode. Fit all three upgrades to Jason’s Bobcat or just put bulletproof tires on your getaway car. Each purchase stays with the vehicle you brought in, even if you own two of the same model.

**New in 1.1.0** — Choose one of four body armor levels or switch back to stock. GTA VI handles damage. Even with armor fitted, a shot can still reach the driver or passengers.

[**Download Vice Vehicle Armor 1.1.0 for Windows x64**](https://github.com/tsikunov-artemy/vice-vehicle-armor/releases/download/v1.1.0/ViceVehicleArmor-1.1.0.zip)

Built for GTA VI **1.0.2.1**. The mod’s in-game labels are in Russian. The menu guide below includes English translations.

## Installing or updating with Tequila or VODKA

Save your progress in a separate slot and close the game. Extract the ZIP. You only need `ViceVehicleArmor.asi`. When updating, remove the previous version through your launcher first. Keep only one copy enabled.

- **Tequila** — open Mods → Install Mod, select `ViceVehicleArmor.asi` and make sure it’s enabled.
- **VODKA** — place `ViceVehicleArmor.asi` in the `mods` folder next to `vodka.exe`.

Start the game. No VISE Runner or hotkey setup is required.

## Buying and removing upgrades

Drive the vehicle you want to upgrade into a workshop. Open **Кузов → Бронирование** (Body → Armor), choose a part and confirm the purchase.

| Menu | Upgrade | Price |
| --- | --- | --- |
| Стёкла (Windows) | Armored glass. Window tint stays in its usual menu. | Set by the game |
| Шины (Tires) | Bulletproof tires | $1,800 |
| Кузов (Body) | Body armor I / II / III / IV | $3,000 / $6,000 / $10,000 / $15,000 |

You can buy each upgrade separately. To remove one, return to the same menu and select the stock part. Save your game after making changes.

The mod makes the game’s own parts available to buy. The game handles installation and saving. The mod adds no custom weight, speed penalties or stat bars. Available options can vary by vehicle and workshop.

## If the menu is missing

Restart the game and check that only one copy of the mod is enabled. Look for `ViceVehicleArmor.asi.log` next to the ASI file. The first line shows the version. If the problem persists, [open an issue](https://github.com/tsikunov-artemy/vice-vehicle-armor/issues) with the vehicle model, workshop, game version and launcher.

Before uninstalling, restore the stock parts and save your game. Then close the game and disable the mod in your launcher or remove the ASI file.

## Building from source

Use PowerShell, LLVM-MinGW x64 UCRT with `clang++` on PATH and [this revision of VISE](https://github.com/letilav0/VISE/tree/eb3991de3c08a5c76374113cb79ac1ba35ed3c96). Run the following command from the project directory, replacing the path with your local VISE checkout.

    ./build.ps1 -Vise C:/dev/VISE

The script tests the workshop tables, builds `ViceVehicleArmor.asi` and checks that the library loads with small thread stacks.

## Credits

Includes adapted [VISE](https://github.com/letilav0/VISE) code and model names from [Kerosene](https://github.com/ACDevkit/Kerosene/blob/b811081d50ae3c2062f5ef79d50c26043cdca6e1/data/vehicles.txt). See [third-party notices](ViceVehicleArmor-Licenses.txt).
