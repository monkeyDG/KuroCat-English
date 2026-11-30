# KuroCat English

A little cat that sits on your desktop and types when you type. Windows only.

<img src="docs/cat.png" width="320" alt="Calico cat in a Santa hat">

### [Download it here](https://github.com/monkeyDG/KuroCat-English/releases/latest)

Unzip it and run `KuroCat.exe`. Windows may warn you because the app isn't signed.

For the calico: right-click the cat → Cat Skin → Import Skin → pick `calico.kurocat`.

## Outfits

The cat dresses up for holidays by itself.

![Outfits](docs/outfits.png)

It uses your country's holidays. You can change the country or pick an outfit in Settings.

![Settings](docs/settings.png)

## It stays offline

- The original app can download and run updates. I removed that.
- I removed all the internet code, so the app can't go online by itself.
- Links in the menu open in your browser, only if you click them.
- It sees your key presses so the paws can move. It counts them but doesn't save what you type.

## Credit

Made from [KuroCat by chanke17](https://github.com/chanke17/KuroCat), translated to English. This is not the official version. [MIT licence](LICENSE).

To build it yourself, install [Zig](https://ziglang.org/) 0.15.2 and run `ZIG=/path/to/zig.exe bash build.sh`.
