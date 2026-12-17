# betterhud 1.0.0 — LeviLauncher Android

Open **betterhud** in the in-game Mod Menu. Four slots are available; only **JUMP** starts enabled. For each slot choose enabled/disabled, an Android keyboard key code, a mode (0 Tap, 1 Hold, 2 Toggle), and a size (75–175%). Changes save to `config/touch-controls.txt`; relaunch Minecraft to apply them. Turn off a slot to remove its floating button. Use the launcher's own floating-button positioning controls if available in your build.

Default slots are Jump (62), Drop (45), Inventory (33) and Chat (48). These are keyboard codes, so check the corresponding Minecraft keyboard bindings if a button does nothing. Labels derive from key codes; free-text renaming isn't supported. Turn off a toggled control before leaving a world. To restore mod defaults, close Minecraft and remove `config/touch-controls.txt` from the installed mod folder. For the first test, use a local world and try each mode separately.

The buttons use `#151519` with editable RGB border and pressed accent colors. The in-game menu uses LeviLauncher's built-in styling. The public native menu API does not expose the menu canvas, wells, border width/radius, shadows or spring animations.

## Build and install

Use CMake 3.22+, Ninja, Git, Python 3, and Android NDK 28.2.13676358. Set `ANDROID_NDK_HOME` to the NDK directory or install it under `ANDROID_HOME/ndk/28.2.13676358`, then run `bash build.sh`. Alternatively, push the **contents** of this folder to the root of a GitHub repository and download the `betterhud` artifact from the **Build Android mod** workflow.

Import the resulting `betterhud.levipack` as a native mod in LeviLauncher Android, enable it for your instance, and relaunch. The source ZIP is not importable. The project targets ARM64, Android API 28+, and public Preloader 0.2.2. It uses no Minecraft offsets and does not filter Bedrock versions in its manifest; latest-version and on-device compatibility have not been verified.

## Scope

This release renames the configurable floating-controls mod. It does not replace, hide, or optimize Minecraft’s built-in HUD. The new mod ID is separate from the previous release; disable the old mod to avoid duplicate buttons.

## GitHub builds and LeviMC publishing

Push the contents of this folder (including `.github/`) to your repository. Every push runs **Build Android mod** and uploads the `betterhud` Actions artifact containing `betterhud.mcmod` and `betterhud.levipack`. The `.mcmod` has `manifest.json` and `libbetterhud.so` at the archive root; the `.levipack` retains its enclosing `betterhud/` directory.

The root `lip.toml` targets `github.com/dip-playzzz/betterhud`. If you publish under a different repository name, update the ID before tagging. Keep both manifests at the same version. Test `betterhud.mcmod` on Android, then create a GitHub Release tagged `v1.0.0` and attach **`betterhud.mcmod`** from the Actions artifact. The workflow builds on push but does not publish releases or submit a LeviMC catalog entry. Once the release is live, follow the LeviMC registry submission steps in the publishing tutorial.
