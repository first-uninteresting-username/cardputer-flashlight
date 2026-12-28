# cardputer flashlight

A simple flashlight firmware for cardputer

![The same dark corner before and after turning the flashlight on](docs/before-after.jpg)

## Usage

> [!IMPORTANT]
> Only installations via [launcher](https://github.com/bmorcelli/Launcher) are supported

### Installation

1. Download the firmware file from [releases](https://github.com/first-uninteresting-username/cardputer-flashlight/releases).
2. Add it to your SD card in your preffered way (see launcher docs).
3. Open it using launcher.

In order to toggle flashlight, click the `G0` button on right on the top of the device.
Reset the device (`Rst` button on left on the top of the device) to exit.

## Running locally

This project uses [devenv](https://devenv.sh) for its development environment.

```bash
git clone https://github.com/first-uninteresting-username/cardputer-flashlight
cd cardputer-flashlight
devenv shell
```

Command table:

| Command       | What it does                                           |
| ------------- | ------------------------------------------------------ |
| `build`       | Build the firmware (`.pio/build/release/firmware.bin`) |
| `emu`         | Build and open the desktop emulator                    |
| `web-build`   | Build the web demo into `web/dist`                     |
| `web`         | Build and serve the web demo on `localhost:8000`       |
| `lsp-refresh` | Regenerate `compile_commands.json` for clangd          |

## Built with

- M5 Stack cardputer
- PlatformIO
- C++

## AI usage

- `AGENTS.md` is AI written
- Entire dev setup is vibeslopped
- The web demo (`web/` and its workflow) is vibeslopped

## Credits

- M5Stack for creating cardputer

## License

This project is licensed under the [GNU GPL v3.0](LICENSE).
