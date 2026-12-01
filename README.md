# KuroCat English

A little cat that sits on your desktop and types when you type. For Windows and Mac.

<img src="docs/cat.png" width="320" alt="Calico cat in a Santa hat">

### [Download it here](https://github.com/monkeyDG/KuroCat-English/releases/latest)

**Windows:** get `KuroCat-English.zip`, unzip it and run `KuroCat.exe`. Windows may warn you because the app isn't signed.

**Mac** (macOS 11 or newer): get `KuroCat-English-Mac.zip`, unzip it and move `KuroCat` to Applications.

1. Open it. Your Mac will block it because the app isn't signed by Apple.
2. Go to System Settings → Privacy & Security and click **Open Anyway**.
3. Under the cat, click **Click to allow keyboard input** and turn on KuroCat in **Input Monitoring**, so the paws can see you typing.

For the calico: right-click the cat → Cat Skin → Import Skin → pick `calico.kurocat` from the folder you unzipped.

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

To build it yourself, on Windows install [Zig](https://ziglang.org/) 0.15.2 and run `ZIG=/path/to/zig.exe bash build.sh`. On a Mac, install Xcode and run `bash build.sh`.
