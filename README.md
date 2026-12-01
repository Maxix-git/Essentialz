# Essentialz

Geode mod for Geometry Dash (PC + Android).

## Build (GitHub Actions, no PC needed)
1. Push this folder to a GitHub repo.
2. Open the **Actions** tab and run **Build Essentialz** (it also runs on every push).
3. Download the **Build Output** artifact. GitHub gives it to you as a zip: **unzip it first**.
   Inside is one `.geode` file for PC and Android.

## Install on Android
Copy the `.geode` file itself (not the zip) to
`/storage/emulated/0/Android/media/com.geode.launcher/game/geode/mods/`
and restart Geometry Dash from the Geode launcher.
Essentialz should then show up in Geode's mod list, and `[Essentialz]` lines appear in the launcher log.

## Use it
- Mobile: tap the floating bubble to open the menu, drag it to move it.
- PC: press Shift (changeable in the mod settings) to open or close the menu.
- The counter in the top-left shows real FPS and the screen's refresh rate.
