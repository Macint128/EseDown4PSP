# ESE TJA Downloader for PSP

A PSP homebrew project that browses the public `ESE/ESE` repository on
TJADB ESE Git and downloads selected `.tja` chart files.

## Features in this build

- Connects using the first Wi-Fi profile configured on the PSP.
- Reads directory listings from the Gitea Contents API.
- Browses folders in `ESE/ESE`, branch `master`.
- Displays directories and `.tja` files (does not list audio/video assets).
- Downloads only the selected TJA file.
- Saves files to `ms0:/PSP/GAME/ESE-Downloader/songs/`.
- Search filter for the current directory using a simple PSP button editor.
- Skips existing files to avoid accidental overwrite.

## Controls

Home:
- Cross: connect and browse
- Square: search (after connection)
- Circle: show save location
- Start: exit

Browser:
- Up/Down: select entry
- Cross: open folder or download selected TJA
- Circle: parent directory
- Square: search current folder
- Triangle: refresh
- Start: home

Search editor:
- Up/Down: change character
- Left/Right: move insertion cursor
- Cross: insert character
- Square: backspace
- Circle: clear
- Start: apply filter

## Build

Requires a working PSPDEV toolchain and PSP SDK with `psphttp`/`psphttps`.

```sh
mkdir build
cd build
cmake ..
make
```

Copy the resulting `EBOOT.PBP` to:

`ms0:/PSP/GAME/ESE-Downloader/EBOOT.PBP`

## Network setup

1. On the PSP, open Settings -> Network Settings.
2. Configure a Wi-Fi connection and make sure it is saved as profile 1.
3. Return to the app and press Cross.
4. The app connects to Wi-Fi and requests the ESE repository directory listing.

## Technical notes / limitations

- The app uses the Gitea Contents API:
  `/api/v1/repos/ESE/ESE/contents[/{path}]?ref=master&limit=100`
- This is a directory browser, not a Git clone client. It does not download the
  entire ESE repository or media assets.
- Each directory listing is limited to the first 100 API entries in this build.
- Search filters the currently loaded directory only; it is not a server-wide search.
- TJA file contents are buffered in RAM (up to 2 MiB per response) before writing.
- PSP HTTPS/TLS compatibility depends on the PSP firmware's SSL implementation
  and the server's current TLS configuration. Modern TLS/certificate changes may
  cause connection failures even when Wi-Fi is working.
- The API endpoint and repository path are based on the public ESE Git download
  guide. The endpoint should be tested on real hardware; this source has not been
  compiled or hardware-tested in this environment.
- Files are saved by basename. If two folders contain the same TJA filename,
  the second download is skipped if the first already exists.

## Troubleshooting

- `Wi-Fi failed`: configure PSP Network Settings profile 1.
- `List failed`: check Wi-Fi, HTTPS/TLS compatibility, API availability, and
  whether the repository branch is still `master`.
- `Download failed`: check the file's API-provided `download_url`, available
  Memory Stick space, and file size.
