# Modern Ditto

A modern look for [Ditto](https://github.com/sabrogden/Ditto), the Windows clipboard manager. It is still a small native Win32 app: no Electron, no WebView, no background browser process.

**[⬇ Download the portable zip (7 MB)](https://github.com/duongtx1604/modern-ditto/releases/latest/download/ModernDitto-portable-x64.zip)** · [All releases](https://github.com/duongtx1604/modern-ditto/releases) · [Tiếng Việt](ReadMe.vi.md)

Unzip it anywhere and run `Ditto.exe`. No installer, no admin rights. For 64-bit Windows.

![Modern Ditto in the Aqua Splash, Catppuccin Mocha and Rose Pine Dawn themes](docs/hero.png)

## Before and after

Same clips, same window size, both with their default settings. The third picture is one of the new themes.

![The popup in Ditto and in Modern Ditto](docs/compare-popup.png)

| | Ditto | Modern Ditto |
|---|---|---|
| Search | Small field at the bottom | Large field on top |
| Clip rows | Text and position number | Also shows the age of the clip and its key, with rounded hover and selection |
| Theme, font and text size | In the Options window or a font dialog | From the **…** menu, shown immediately while the menu stays open |
| Options window | Standard Windows look | Follows the theme you use |
| Bundled fonts | None | 8, all with Vietnamese support |
| Memory while hidden | 7.1 MB | 7.1–7.2 MB |

### Change the look without closing anything

![Trying themes, fonts and text sizes from the menu while it stays open](docs/quick-menu.gif)

Click **…** at the bottom of the popup. Theme, font, text size, lines per clip, transparency and thumbnails apply the moment you click them, and the menu stays open so you can keep trying. Click outside or press Esc when you like the result. Everything else is in **Options**.

### Search as you type

![Typing "git" in the search field, then trying seven themes](docs/demo.gif)

### Options with a sidebar

![The Options window in Ditto and in Modern Ditto](docs/compare-options.png)

### Clip preview

Press **F3** on a clip to see all of it.

![The clip preview in Ditto and in Modern Ditto](docs/compare-preview.png)

> Modern Ditto is an unofficial fork. For the original app, its installer and its releases, go to [sabrogden/Ditto](https://github.com/sabrogden/Ditto).

The interface is available in more than 30 languages, now also in Vietnamese (**Options › General › Language**).

Everything Ditto does, such as groups, search, hot keys, special paste and network sharing, is still there. By default the app follows the light and dark mode of Windows.

## Themes

![The 12 new themes](docs/themes.png)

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
