# Modern Ditto

A modern look for [Ditto](https://github.com/sabrogden/Ditto), the Windows clipboard manager. It is still a small native Win32 app: no Electron, no WebView, no background browser process.

![Modern Ditto in the Aqua Splash, Catppuccin Mocha and Rose Pine Dawn themes](docs/hero.png)

> Modern Ditto is an unofficial fork. For the original app, its installer and its releases, go to [sabrogden/Ditto](https://github.com/sabrogden/Ditto).

## What is different from Ditto

- **New popup layout**: a large search field on top, a thin title bar, rounded corners on Windows 11 and crisp icons at every display scaling.
- **Clearer rows**: how long ago the clip was copied, its hot key number, pin and star icons, color swatches, hover and selection states.
- **12 new color themes**, next to the ones that come with Ditto.
- **4 bundled fonts** that work without being installed.
- **Quick switching**: click **…** in the popup, then **Quick Options › Theme** or **Font**. The change shows immediately.
- **Follows Windows** light and dark mode by default.

Everything Ditto does, such as groups, search, hot keys, special paste and network sharing, is still there.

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

![The same popup in Segoe UI, Inter, Geist, Be Vietnam Pro and JetBrains Mono](docs/fonts.png)

[Inter](https://github.com/rsms/inter), [Geist](https://github.com/vercel/geist-font), [Be Vietnam Pro](https://github.com/bettergui/BeVietnamPro) and [JetBrains Mono](https://github.com/JetBrains/JetBrainsMono) are included, all with Vietnamese support. Segoe UI stays the default. The fonts are loaded only for Modern Ditto and are not installed in Windows. Any other installed font can be chosen with **Quick Options › Select Font**.

## Speed

Measured against the original Ditto source it was forked from, with 5,000 clips and a 400×480 popup on one Windows 11 PC. Each value is the median of a run, over two runs:

| | Ditto | Modern Ditto | Modern Ditto, Catppuccin Mocha and Inter |
|---|---|---|---|
| Open the popup | 27–29 ms | 24–25 ms | 25–28 ms |
| Redraw the list | 7.3–7.5 ms | 6.2–6.4 ms | 7.1–7.7 ms |
| Memory while hidden | 7.1 MB | 7.1–7.2 MB | 7.2 MB |

## Basic usage

1. Run `Ditto.exe`.
2. Copy things as usual, for example with Ctrl+C.
3. Press **Ctrl + `** (the key above Tab) or click the tray icon to open the popup.
4. Type to search, then press Enter or double-click a clip to paste it.

The original [Ditto wiki](https://github.com/sabrogden/Ditto/wiki) covers the other features.

Quit an already running Ditto first, because both use the same hot key.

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

If your Visual Studio is not 2019 Professional, pass its folder with `-VsPath`. The executable is not code signed, so Windows may show a warning.

## Credits and license

Ditto is written by Scott Brogden, Kevin Edwards and its [contributors](https://github.com/sabrogden/Ditto/graphs/contributors). To support the original project, [donate to Ditto](https://www.paypal.com/donate/?item_name=Donation+to+Ditto&cmd=_donations&business=sabrogden%40gmail.com&Z3JncnB0=).

Modern Ditto is released under the same license as Ditto, see [LICENSE](LICENSE). The fonts are under the SIL Open Font License, their license files are in [Debug/Fonts](Debug/Fonts). The theme colors belong to the projects linked above (MIT, Tokyo Night: Apache 2.0).
