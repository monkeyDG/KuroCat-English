# KuroCat English

A desktop cat for Windows that types along with you. This is an unofficial English, offline fork of
[chanke17/KuroCat](https://github.com/chanke17/KuroCat) v1.5.2, with a calico cat and outfits that follow the holidays in your country.

### [⬇ Download for Windows (64-bit)](https://github.com/monkeyDG/KuroCat-English/releases/latest)

![Some of the outfits](docs/outfits.png)

## Install

1. Download `KuroCat-English.zip` from the [latest release](https://github.com/monkeyDG/KuroCat-English/releases/latest) and unzip it anywhere.
2. Run `KuroCat.exe`. There is no installer.
3. For the calico: right-click the cat → **Cat Skin** → **Import Skin / Wardrobe...** and choose `calico.kurocat`.

The exe is not code-signed, so Windows SmartScreen may warn about an unknown publisher. Check the file against `SHA256SUMS.txt` in the
release, or build it yourself (below).

## What this fork changes

- All menus, settings and messages are in English.
- **The self-updater and all networking code are removed.** The original downloads and runs an unsigned exe with no hash check; this build
  doesn't link a network library at all. Menu items such as *Skin Workshop* and *Website* open your own browser, only when you click them.
- A calico cat skin, drawn for this fork.
- 32 outfits, drawn in code, that change by themselves with the date.
- A **Country** setting with 53 countries and regions, plus International.
- A fix for a threading bug in the original's audio detection.

Only the Windows app is here. For macOS and Linux, see the original project.

## Outfits

Right-click → **Outfit**, or **Settings → Outfit**:

- **Auto** (default) wears whatever suits the date in your country.
- **None** takes it off.
- Anything else stays on until you change it.

**Settings → Country** picks the calendar. *Automatic* follows your Windows region. In Canada, for example:

| When | Outfit |
|---|---|
| Dec 27 – Jan 2 | Party hat |
| Winter | Toque and scarf |
| Feb 1 – 15 | Valentine hearts |
| Mar 1 – 17 | St. Patrick's hat |
| Two weeks before Easter – Easter Monday | Bunny ears |
| Spring | Flower crown |
| The week ending on Victoria Day | Royal crown |
| Jun 24 – Jul 2 | Canada Day toque |
| Summer | Straw hat |
| From Sep 8 | Autumn leaves |
| Two weeks before Thanksgiving (second Monday of October) | Harvest crown |
| Until Oct 31 | Witch hat |
| Nov 1 – 11 | Remembrance poppy |
| Nov 12 – Boxing Day | Santa hat |

Other calendars include Lunar New Year, Mid-Autumn, Chuseok, Diwali, Holi, Ramadan and Eid, Hanukkah, Orthodox Easter, Carnival,
Day of the Dead, Oktoberfest, Lucia, Anzac Day and national days. Seasons are reversed in the southern hemisphere, and tropical countries skip winter.

Dates are worked out on your PC. Moon-based holidays can be a day off from local announcements. Their tables run to 2100
(Islamic dates to 2077). Outfits show on the built-in cats and standard skins, but not on skins using the special *Douni* or *Beagle* styles.

**Wrong or missing holiday?** Each country is one line in [`windows/src/HolidayCalendar.hpp`](windows/src/HolidayCalendar.hpp). Corrections are welcome.

## Privacy

KuroCat listens to global keyboard and mouse input to animate the paws. It keeps only counts (keys today, pets), in `HKCU\Software\KuroCat`.
It does not record what you type and has no code to send anything.

## Build

With [Zig](https://ziglang.org/) 0.15.2:

```sh
ZIG=/path/to/zig.exe bash build.sh   # -> windows/KuroCat.exe
```

`windows/build.bat` is kept from the original for MSVC or MinGW, but releases here are built with Zig.

## Uninstall

Quit from the right-click menu and delete the exe. Settings are in `HKCU\Software\KuroCat` and skins in `%APPDATA%\KuroCat`.

## Credits and licence

KuroCat is by [chanke17](https://github.com/chanke17/KuroCat), under the [MIT licence](LICENSE), which also covers the changes here.
This fork is not affiliated with or endorsed by the original author.
