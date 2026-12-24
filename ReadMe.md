# Modern Ditto: a modern clipboard manager for Windows

**Keep everything you copy, find it as you type and paste it with one key.** Modern Ditto is a free, open source clipboard history app for Windows. It gives the well-known [Ditto](https://github.com/sabrogden/Ditto) clipboard manager a modern look, 22 new themes and a light and dark mode, and stays a small native app: no Electron, no cloud, no account.

**[⬇ Download the portable zip (7 MB)](https://github.com/duongtx1604/modern-ditto/releases/latest/download/ModernDitto-portable-x64.zip)** · [All releases](https://github.com/duongtx1604/modern-ditto/releases) · [Website](https://duongtx1604.github.io/modern-ditto/) · [Tiếng Việt](ReadMe.vi.md)

Unzip it anywhere and run `Ditto.exe`. No installer, no admin rights. For 64-bit Windows.

![Modern Ditto clipboard manager for Windows in the Cherry Blossom, Starry Night and Lunar New Year themes](docs/hero.png)

- **Clipboard history you can search.** Text, images, files and colors, with the age of each clip.
- **34 themes**, 22 of them new. Try them live from the menu.
- **Portable.** One folder, no installer, no admin rights.
- **Private.** Clips stay in a database on your PC.
- **Light.** About 7 MB of memory while hidden.

## Before and after

The original Ditto next to the 10 new themes, with the same clips and the same window size:

![The original Ditto clipboard manager next to the new Modern Ditto themes](docs/old-vs-new.gif)

Both with their default settings, and the new Snowfall theme:

![Ditto, Modern Ditto with default settings and Modern Ditto with the Snowfall theme](docs/compare-popup.png)

| | Ditto | Modern Ditto |
|---|---|---|
| Search | Small field at the bottom | Large field on top |
| Clip rows | Text and position number | Also shows the age of the clip and its key, with rounded hover and selection |
| Theme, font and text size | In the Options window or a font dialog | From the **…** menu, shown immediately while the menu stays open |
| Options window | Standard Windows look | Follows the theme you use |
| Themes | 12 | 34, 10 of them with a drawing |
| Bundled fonts | None | 8, all with Vietnamese support |
| Memory while hidden | 7.1 MB | 7.1–7.2 MB |

### Change the look without closing anything

![Trying themes, fonts and text sizes from the menu while it stays open](docs/quick-menu.gif)

Click **…** at the bottom of the popup. Theme, font, text size, lines per clip, transparency and thumbnails apply the moment you click them, and the menu stays open so you can keep trying. Click outside or press Esc when you like the result. Everything else is in **Options**.

### Search as you type

![Searching the clipboard history for "git", then trying seven themes](docs/demo.gif)

### Options with a sidebar

![The Options window in Ditto and in Modern Ditto](docs/compare-options.png)

### Clip preview

Press **F3** on a clip to see all of it.

![The clip preview in Ditto and in Modern Ditto](docs/compare-preview.png)

> Modern Ditto is an unofficial fork. For the original app, its installer and its releases, go to [sabrogden/Ditto](https://github.com/sabrogden/Ditto).

The interface is available in more than 30 languages, now also in Vietnamese (**Options › General › Language**).

Everything Ditto does, such as groups, search, hot keys, special paste and network sharing, is still there. By default the app follows the light and dark mode of Windows.

## Themes

### New: 10 themes with a drawing

![Clipboard manager themes: Cherry Blossom, Snowfall, Starry Night, Ocean Waves, Autumn Maple, Lotus Pond, Aurora, Firefly Bamboo, Lunar New Year and Sunset Peaks](docs/line-themes.png)

Each theme has one abstract drawing of thin lines: growth rings for the maple, traces of stars for the night sky, turned hexagons for the snow. It starts in the upper right corner and fades out before your clips, so the list stays open and easy to read. The selected row shows more of the same drawing. Choose one with **… › Theme**.

You can use a drawing with your own colors: copy one of these theme files in the `Themes` folder, change `DecorationColor1`, `DecorationColor2` and the other colors, and give it a new name.

### 12 color themes

![Clipboard manager color themes with Catppuccin, Tokyo Night, Rosé Pine, Kanagawa and Everforest colors](docs/themes.png)

| Theme | Style | Colors from |
|---|---|---|
| Catppuccin Mocha, Catppuccin Latte | Soft pastel, dark and light | [Catppuccin](https://github.com/catppuccin/catppuccin) |
| Tokyo Night | Deep blue, dark | [tokyonight.nvim](https://github.com/folke/tokyonight.nvim) |
| Rose Pine, Rose Pine Dawn | Muted rose, dark and light | [Rosé Pine](https://github.com/rose-pine/palette) |
| Kanagawa | Ink and warm white, dark | [kanagawa.nvim](https://github.com/rebelot/kanagawa.nvim) |
| Everforest, Everforest Light | Natural green, dark and light | [Everforest](https://github.com/sainnhe/everforest) |
| Aqua Splash, Aqua Splash Dark | Blue-green, inspired by the 2027 color of the year | Modern Ditto |
| Cloud Dancer | Warm off-white, inspired by the 2026 color of the year | Modern Ditto |
| Midnight | Pure black for OLED screens | Modern Ditto |

Some colors are slightly adjusted so that clip text and accents have a contrast of at least 4.5:1.

To make your own theme, copy a file in the `Themes` folder and change its colors.

## Fonts

![The same popup in the eight bundled fonts](docs/fonts.png)

[Inter](https://github.com/rsms/inter), [Geist](https://github.com/vercel/geist-font), [Be Vietnam Pro](https://github.com/bettergui/BeVietnamPro), [Manrope](https://github.com/googlefonts/manrope), [Nunito](https://github.com/googlefonts/nunito), [Lexend](https://github.com/googlefonts/lexend), [IBM Plex Sans](https://github.com/IBM/plex) and [JetBrains Mono](https://github.com/JetBrains/JetBrainsMono) are included, all with Vietnamese support. The menu also lists Segoe UI Variable, Bahnschrift and Cascadia Code when Windows has them. Segoe UI stays the default. The fonts are loaded only for Modern Ditto and are not installed in Windows. Any other installed font can be chosen with **Font › More fonts...**

## Speed

Measured against the original Ditto source it was forked from, with 5,000 clips and a 400×480 popup on one Windows 11 PC. The table shows the lowest and highest median over four runs:

| | Ditto | Modern Ditto | Modern Ditto, Catppuccin Mocha and Inter |
|---|---|---|---|
| Open the popup | 73–92 ms | 75–87 ms | 80–89 ms |
| Redraw the list | 7.1–8.0 ms | 6.5–7.2 ms | 7.5–8.1 ms |
| Memory while hidden | 7.1 MB | 7.1–7.2 MB | 7.1–7.2 MB |

The runs vary more than the versions do, so treat them as equally fast.

The 10 themes with a drawing take about 10–25 ms longer to open than a plain theme, and use about 2 MB more memory while the popup is open.

## Basic usage

1. Unzip the download and run `Ditto.exe`. It is not code signed, so Windows may show a warning.
2. Copy things as usual, for example with Ctrl+C.
3. Press **Ctrl + `** (the key above Tab) or click the tray icon to open the popup.
4. Type to search, then press Enter or double-click a clip to paste it.

The original [Ditto wiki](https://github.com/sabrogden/Ditto/wiki) covers the other features.

Quit an already running Ditto first, because both use the same hot key. They also share the Windows startup entry: pressing OK in the Options of one with **Start Ditto on System Startup** checked makes that one start with Windows.

## Local first

- No login
- No cloud
- No telemetry

Clips are stored in a database on your own computer. As with any clipboard history, be careful when copying passwords.

## Questions

### How is it different from the Windows clipboard history (Win + V)?

Windows keeps [25 entries and clears them at every restart](https://support.microsoft.com/help/4028529), except for the pinned ones. Modern Ditto keeps your clips after a restart, and you choose how many: 100 at first, more in **Options**. You can also search them, sort them into groups and give a clip its own hot key.

### Is it free?

Yes. It is open source, without ads and without a paid version.

### Can I use it on a company PC?

It runs from a folder without installing or admin rights, and needs no account or cloud service. Check the rules of your company first, as for any clipboard history app.

### Does it work on Windows 10?

It is made for 64-bit Windows, but so far it has only been tested on Windows 11.

### Can I keep my clips from Ditto?

Yes. Quit Ditto, then select your existing `Ditto.db` in **Options › General**. Make a copy of the file first.

## Build

You need Visual Studio with the C++ desktop workload and MFC. The project files ask for a recent toolset; to build with Visual Studio 2019, pass `v142` as shown.

```powershell
msbuild CP_Main_10.sln /t:Restore /p:RestorePackagesConfig=true
msbuild CP_Main_10.sln /p:Configuration=Release /p:Platform=x64 /p:PlatformToolset=v142
```

`make_portable.ps1` then packs a folder and a zip into `dist`. The result runs without installing and without admin rights:

```powershell
.\make_portable.ps1
```

If your Visual Studio is not 2019 Professional, pass its folder with `-VsPath`.

## Credits and license

Ditto is written by Scott Brogden, Kevin Edwards and its [contributors](https://github.com/sabrogden/Ditto/graphs/contributors). To support the original project, [donate to Ditto](https://www.paypal.com/donate/?item_name=Donation+to+Ditto&cmd=_donations&business=sabrogden%40gmail.com&Z3JncnB0=).

Modern Ditto is released under the same license as Ditto, see [LICENSE](LICENSE). The fonts are under the SIL Open Font License, their license files are in [Debug/Fonts](Debug/Fonts). The theme colors belong to the projects linked above (MIT, Tokyo Night: Apache 2.0).
