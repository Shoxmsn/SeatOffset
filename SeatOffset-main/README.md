# SeatOffset

Languages: **English** | [Português](docs/README.pt-BR.md) | [Русский](docs/README.ru.md) | [Bahasa Indonesia](docs/README.id.md)

Moves the driver's seat position inside each vehicle, per model, without editing the .dff. Adjust it in-game with an on-screen panel (X / Y / Z and step size). Only vehicles you configure are written to the `.ini`.

## Requirements

- GTA San Andreas Android **64-bit** (v2.10)
- AML (Android Mod Loader) / ZyZ ModLoader
- SAUtils (optional: adds the on/off item to the settings menu / opcional / опционально / opsional)

## Installation

1. Download `libSeatOffset64.so` from the **Releases** page (or from the Actions artifact).
2. Copy it to the game's `mods` folder (e.g. `Android_unprotected/data/com.rockstargames.gtasa/mods/`).
3. Start the game. The config file is created automatically on first run.

## Configuration

`<AML config>/seatOffset/seatOffset.ini`

In game: get in a car as the driver, tap **SEAT**, then use `-` / `+` on X, Y, Z. Change the step (1, 0.5, 0.2, 0.1, 0.05, 0.01) with `<` `>`. X: + right / - left, Y: + forward / - back, Z: + up / - down. Decimals accept dot or comma. Settings menu: **Seat Offset - Edit button** (ON/OFF). The ini line format is `ID=X Y Z # name`, e.g. `596=0.1 0 0 # Police LS`.

### Seat style

The **Estilo** row in the panel changes the car's `AnimGroup` (same value as the last column in `handling.cfg`), which sets the driver's pose/animations. `Orig N` is the car's original style; `+`/`-` cycles 0-29 (empty groups are skipped) and back to `Orig`. **Leave and re-enter the car** for the new pose to apply.

In the ini: optional 4th value, `ID=X Y Z S` (e.g. `541=0 0 0 5`). `GroupN=M` swaps style N for M on every car that uses N (e.g. `Group0=5`). A per-model style wins over `GroupN=M`.

Note: the style is written into the handling data, so cars sharing one `handling.cfg` line change together. Works for IDs 400-611.

## Building

No PC needed. Push the repository to GitHub and run the **Build** workflow (Actions tab). To publish a release, create a tag such as `v1.0`: the `.so` is attached to the release automatically. Locally: `ndk-build NDK_PROJECT_PATH=. APP_BUILD_SCRIPT=Android.mk NDK_APPLICATION_MK=Application.mk`.

## Credits

AML headers (`mod/`): RusJJ. SAUtils interface (`include/isautils.h`): RusJJ. Third-party files keep their own licenses.

## License

MIT: anyone can use, modify and redistribute this code. See [LICENSE](LICENSE).
