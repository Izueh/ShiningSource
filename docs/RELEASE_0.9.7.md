# ShiningSource 0.9.7

Use your own unmodified European Shining Soul II cartridge dump (AU2P). The separate USA decompilation milestone does not change the port's ROM requirement. Back up your save before updating.

## Multiplayer and native Linux builds

- Fixed a crash when co-op initializes a player during the intro or a scene skip. The port now passes the player record by address (#7, #9).
- Linux can build the game image and host with native tools and SDL3 (#8).
- The public relay could not be reached during release testing (#15). Use the Windows launcher's **Host on this PC** and **Connect by IP** options on a LAN, or run your own relay.

## Optional changes

**Town square spawn**, **shared storage**, **shader presets** and **GBA color correction** start off. Choose them independently in Options. Town square spawn changes the return point while preserving the story sequence. Shared storage opens five tabs and uses a separate `.stash` file. Keep it with your save and its backup. On desktop, F9 toggles shared storage. Close the shop or storage screen before switching.

The port fixes an incorrect destination slot when stacking money. Changes to the original game's stash-to-bag overflow behavior apply only with shared storage enabled. Thanks to @horel19 and @patrickksmdev for the build, multiplayer, inventory and display contributions.

## Android achievements

The APK includes rcheevos, all 52 achievement definitions and badges for offline play. In Settings, open **RetroAchievements** to import your own handheld-format `retroachievements.auth` file, created with the linking tool included in the Linux or GA36 package. Keep the file private. The app stores it in private storage excluded from backups. You can unlink in the same menu.

Account submission requires a separate opt-in. The port is unofficial and account unlocks cannot be undone. Offline evaluation was tested on Android 15 with 16 KiB pages. Live account submission was not tested.

## Packages and checks

- Windows x64 and Linux x64 completed 25,000 frames with two local players. Both Linux clients agreed on 24,511 comparable input labels with a two-frame delay.
- Android includes armeabi-v7a, arm64-v8a and x86_64. It uses the same signing certificate as 0.9.6.
- GA36-MB V1.2 includes the ARMv7 build. Extract into the card's ports directory and place your dump at `shiningsourcega36/roms/rom.gba`. Tested headlessly in QEMU. Physical hardware was not tested.

No cartridge dump or save is included.
