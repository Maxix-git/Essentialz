# Essentialz

Geode mod for Geometry Dash (PC + Android).

## Build (GitHub Actions, no PC needed)
1. Push this folder to a GitHub repo.
2. Open the **Actions** tab, run **Build Essentialz** (it also runs on every push).
3. Download the **Build Output** artifact and unzip it. It holds one `.geode` file for PC and Android.

## Install on Android
Copy the `.geode` file to
`/storage/emulated/0/Android/media/com.geode.launcher/game/geode/mods/`
and restart Geometry Dash from the Geode launcher.

## Test the FPS module
- Look at the top-left counter. On a 120 Hz phone it should read about `120 FPS | 120 Hz`.
- If it stays at 60, open the Geode launcher's log viewer and send the lines that start with `[Essentialz]`.
