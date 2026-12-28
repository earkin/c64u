# c64u

**AI is an instrument. You play it.**

> Use it to learn and create. Guide it, always stay in control, and the whole universe is there for you.
>
> — Eytan

Notes and tools for controlling a Commodore 64 Ultimate (C64U) over the local network, using its built-in REST API.

> **Not bad for an 80s machine.** The C64's sound chip, the SID, is from 1982 and has only three voices. Its designer, Bob Yannes, wanted a real synthesizer on a chip, not something that just beeped, and later co-founded the synthesizer company Ensoniq.
>
> The [`synth.c`](examples/synth.md) example fits its player and over two minutes of music into less than 12 KB. The same piece as CD audio would be about 23 MB, roughly 2,000 times bigger. It is that small because it stores only the notes and instructions. The chip makes the sound live, and the C64 updates it 50 times a second.

## Files

- `Makefile`: builds and runs programs, and starts the viewer. See [Usage](#usage).
- `examples\`: example programs in BASIC, assembly and C, with the built `.prg` files. Each has a page that explains the code.
  - [`hello.bas`](examples/hello.md): BASIC. Prints two lines and turns the border green.
  - [`raster.asm`](examples/raster.md): assembly. Moving raster bars. Press SPACE to go back to BASIC. 
  - [`balls.c`](examples/balls.md): C. Eight bouncing balls made with sprites. Press SPACE to go back to BASIC.
  - [`sprite.c`](examples/sprite.md): C. A multicolour rocket to steer with a joystick in port 2 or W A S D. Press SPACE to go back to BASIC.
  - [`sound.c`](examples/sound.md): C. A music player for the SID sound chip, with four classics (`tune1.h` to `tune4.h`), four kids' songs (`kids1.h` to `kids4.h`) and four folk songs (`folk1.h` to `folk4.h`) in `examples\tunes\`. The sound comes from the C64U, not the viewer. Press SPACE to go back to BASIC.
  - [`synth.c`](examples/synth.md): C. A synthesizer with chords, slides, vibrato and filters, playing one longer piece from `examples\synth\song.h`. The sound comes from the C64U too. Press SPACE to go back to BASIC.
- `run-prg.ps1`: uploads a `.prg` to the C64U and runs it.
- `build-prg.ps1`: converts a BASIC V2 listing (`.bas`) to a `.prg`.
- `viewer.ps1`: shows the C64U's screen live in a window. Video only, no sound.
- `screenshot.ps1`: saves the C64U's current picture as a PNG in `screenshots\`. It briefly streams video to this PC over UDP port 11000. Colours are approximate.
- `env.example`: the settings to fill in, the C64U's address and the paths of the tools. See [Setup](#setup).
- `settings.ps1`: reads those settings for the other scripts.
- `vscode-headers.ps1`: copies Oscar64's headers to a place where VS Code finds them. `make` runs it when needed.
- `publish-check.ps1`: makes the copy that other people would get in `build\public\`, without `.env` and the history, and checks it for personal details, broken links and programs that don't build. With a URL, it checks the files and the history that are published there. It uploads nothing.
- `publish.ps1`: publishes that copy, for example on GitHub, as one new commit. It checks first, shows what it will send, and asks. Make an empty repo there before the first time.
- `.vscode\`: build and run tasks, and editor settings. See [VS Code](#vs-code).

## Usage

Needs PowerShell 7 (`pwsh`), GNU `make` and your settings in `.env`. See [Setup](#setup). Run these from this folder:

```powershell
make                     # build a .prg from every .bas, .asm and .c file
make examples/hello.prg  # build one program
make run P=hello         # build one program, then run it on the C64U
make viewer              # show the C64U's screen live
make viewer SCALE=3      # the same, in a smaller window (1 to 8, normally 5)
make menu                # browse files, drives and settings on the C64U
make publish-check       # check that nothing private would be published
make publish-check URL=https://github.com/you/c64u  # check what is published there
make publish URL=https://github.com/you/c64u        # publish a clean copy there
```

Put your own programs in this folder or in `examples`. `make run` looks in both, and this folder wins if a name is in both. To choose, give the path: `make run P=examples/hello`.

`make run` resets the C64, so anything unsaved on it is lost.

| Source | Built with |
|---|---|
| `.bas` | `build-prg.ps1` (BASIC V2) |
| `.asm` | [64tass](https://tass64.sourceforge.net/) |
| `.c` | [Oscar64](https://github.com/drmortalwombat/oscar64) |

Give each program in a folder its own name: `game.bas` and `game.c` would both build `game.prg`, so `make` stops with an error. Oscar64's listings and memory map go in `build\`.

`make` notices changes to source files, and rebuilds every C program when a `.h` file changes in this folder, `examples` or a folder inside it. After changing any other included file, use `make -B`.

To use another C64U just once, use `make viewer C64U=<address>`.

`make menu` opens `c64u.exe`, a separate tool (<https://github.com/cybersorcerer/c64u>). Press **?** for help and **Ctrl+C** to quit. The version tested doesn't seem to support a network password.

Viewer keys: **F11** full screen, **Esc** leave full screen, **S** save a screenshot. Close the window, not the terminal, so the viewer can stop the video stream. `screenshot.ps1` can't run while the viewer is open, because both use UDP port 11000.

## VS Code

You can do everything from VS Code. The setup is already in `.vscode\`.

### The first time

1. Choose **File > Open Folder** and open this folder. If VS Code offers to install the C/C++ extension, accept it.
2. Make a copy of `env.example`, name it `.env` and fill it in. [Setup](#setup) explains each line.
3. Press **Ctrl+Shift+B** and choose **Build all**. This checks that your tools are found, and also gives the editor Oscar64's headers.

### Run a program

1. Open a program, for example `examples\synth.c`, and click in its code. The task runs the file that is in front, so it has to be a `.c`, `.asm` or `.bas` file.
2. Press **Ctrl+Shift+B** and choose **Run this file on the C64U**. This resets the C64, so anything unsaved on it is lost.

VS Code builds the program, opens the viewer and starts the program. If the build fails, it stops there. The errors are in the Problems panel (**Ctrl+Shift+M**). Click one to go to its line.

To end an example, press SPACE on the C64's own keyboard. The viewer only shows the screen and doesn't send keys.

### Other tasks

Press **Ctrl+Shift+P**, choose **Tasks: Run Task**, then pick one:

| Task | What it does |
|---|---|
| Build this file | Builds the open program without running it |
| Viewer | Shows the C64U's screen live. Close its window before you close VS Code, so it can stop the video stream. |
| Screenshot | Saves a picture in `screenshots\`. Close the viewer first. |
| C64U menu | Opens the `c64u.exe` menu in the terminal |

### If something goes wrong

| What you see | What to do |
|---|---|
| `No rule to make target 'README.prg'` | The file in front isn't a program. Open one, click in its code and try again. |
| The address of your C64U, or the path of a tool, is missing | Add it to `.env`, as the message shows. |
| Your C64U has a network password | Set `C64U_PASSWORD` for good, as the message shows, and restart VS Code. Setting it in a terminal doesn't reach the tasks. |
| A red line under `#include <c64/vic.h>` | Run **Build all**. If the line stays, choose **Developer: Reload Window** in the Command Palette (**Ctrl+Shift+P**). |

VS Code can't read `.env` itself. The tasks get the settings from `make` and the scripts, and `make` copies Oscar64's headers to `build\oscar64\`, where the editor looks for them. After you update Oscar64, run `make -B` to copy them again.

## Device

Read from the machine on 2026-12-27:

| | |
|---|---|
| Product | C64 Ultimate |
| Firmware | 1.2.1 |
| FPGA / core | 126 / 1.50 |
| REST API | 0.1 |
| Drive A | on, device 8, 1541 with JiffyDOS ROM |
| Drive B | off, device 9, 1541 |
| SoftIEC drive | off, device 11 |

## Setup

1. Connect the C64U to the network. If the router gives it an address (DHCP), reserve that address in the router so it doesn't change.
2. In its configuration menu, open **Network Settings** and turn on the web service. While it is off, port 80 refuses connections.
3. Copy `env.example` to `.env` and fill it in:

   | Setting | What it is |
   |---|---|
   | `C64U` | The address of your C64U, in numbers and not a host name |
   | `OSCAR64` | The path of `oscar64.exe`, for programs in C |
   | `TASS64` | The path of `64tass.exe`, for programs in assembly |
   | `C64U_CLI` | The path of `c64u.exe`, for `make menu` |

   Replace `<root>` with the folder your tools are in. A path can also start from the folder of this project, such as `../tools/64tass/64tass.exe`. You only need the tools that you use, and BASIC programs need none of them. An environment variable with the same name wins over `.env`.
4. Check that the C64U answers:

   ```powershell
   $C64U = '192.168.1.50'    # your C64U's address
   curl.exe "http://$C64U/v1/info"
   ```

The examples are for PowerShell 7. In other shells, use `curl` instead of `curl.exe`.

## Security

- Without a network password, anyone on the network can control the machine.
- If you set a network password on the C64U, send it in the `X-Password` header with every request. A missing or wrong password returns `403 Forbidden`.
- Keep the password in the `C64U_PASSWORD` environment variable, where the scripts look for it. If it is missing or wrong, they tell you how to set it. Don't put it in `.env`.
- The API is plain HTTP. Don't forward its port to the internet.

## API examples

`PUT` commands act on a file already on the device. `POST` commands upload a file from this computer. Set `$C64U` first, as in [Setup](#setup).

### Tested on this machine

```powershell
curl.exe "http://$C64U/v1/version"    # API version
curl.exe "http://$C64U/v1/info"       # model and firmware
curl.exe "http://$C64U/v1/drives"     # drives and mounted images
curl.exe "http://$C64U/v1/configs"    # configuration categories
```

Upload a program from this computer and run it. This resets the machine:

```powershell
curl.exe -X POST -H "Content-Type: application/octet-stream" --data-binary "@examples/hello.prg" "http://$C64U/v1/runners:run_prg"
```

Read memory, here the 1000 bytes of the text screen. The address is hexadecimal, the length is decimal, and the result is C64 screen codes, not ASCII:

```powershell
curl.exe -o screen.bin "http://$C64U/v1/machine:readmem?address=0400&length=1000"
```

Press and release a key. `transition` can be `press`, `release` or `tap` (`tap` is not tested yet):

```powershell
curl.exe -X POST -H "Content-Type: application/json" -d '{"events":[{"kind":"keyboard","inputs":["space"],"transition":"press"}]}' "http://$C64U/v1/machine:input"
curl.exe -X POST -H "Content-Type: application/json" -d '{"events":[{"kind":"keyboard","inputs":["space"],"transition":"release"}]}' "http://$C64U/v1/machine:input"
```

### From the documentation, not tested yet

Run a cartridge or SID from this computer. These reset the machine or replace what is running:

```powershell
curl.exe -X POST -H "Content-Type: application/octet-stream" --data-binary "@game.crt" "http://$C64U/v1/runners:run_crt"
curl.exe -X POST -H "Content-Type: application/octet-stream" --data-binary "@tune.sid" "http://$C64U/v1/runners:sidplay"
```

The documentation doesn't say how to encode uploads. Raw binary works for `run_prg`, so it should work here too.

Mount and remove a disk image that is already on the device:

```powershell
curl.exe -X PUT "http://$C64U/v1/drives/a:mount?image=/path/on/device/disk.d64&mode=readonly"
curl.exe -X PUT "http://$C64U/v1/drives/a:remove"
```

Write memory. Addresses and data are hexadecimal:

```powershell
curl.exe -X PUT "http://$C64U/v1/machine:writemem?address=D020&data=05"    # green border
```

`PUT` writes at most 128 bytes. Use `POST` for more.

Control the machine:

```powershell
curl.exe -X PUT "http://$C64U/v1/machine:reset"
curl.exe -X PUT "http://$C64U/v1/machine:pause"
curl.exe -X PUT "http://$C64U/v1/machine:resume"
```

### Use with care

- `machine:poweroff` turns the machine off.
- `configs:reset_to_default` resets the current settings to factory defaults.
- `configs:save_to_flash` makes the current settings permanent.

## References

- [REST API reference](https://1541u-documentation.readthedocs.io/en/latest/api/api_calls.html)
- [Ultimate documentation](https://1541u-documentation.readthedocs.io/)
- [Firmware source](https://github.com/GideonZ/1541ultimate)

## License

[MIT](LICENSE): you can use, change and share everything here, as long as you keep the copyright notice.

The C examples are built with [Oscar64](https://github.com/drmortalwombat/oscar64), so their `.prg` files contain some of its library code. Its author [allows sharing such programs](https://github.com/drmortalwombat/oscar64/issues/399) without any requirements.
