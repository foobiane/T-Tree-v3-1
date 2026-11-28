# T-Tree v3.1: Automated T-Stick serial configurer using `idmil-puara-serial-library`

## About

The T-Tree v3.1 is an all-in-one interface for [T-Sticks](https://www.idmil.org/project/the-t-stick/) that automatically manages patches, networking, and configuration. It was designed at the [Input Devices and Music Interaction Laboratory (IDMIL)](https://idmil.org) at McGill University in the fall of 2026.

The [original T-Tree v1 and v2 projects](https://www.idmil.org/project/t-tree/), designed by Linnea Kirby and Paul Buser, were designed with a similar goal in mind and used a PVC tree as an art installation. This project attempts to separate the functional features of the tree from its art installation, making it have greater general purpose for portable T-Stick deployments. It is also designed to address the particularly complex T-Stick connection process by automating it for the user over USB.

The T-Tree v3 was a project initiated in the spring of 2026 that used the same serial communication protocol as the T-Tree v1 and v2. Due to bugs with the original software and a desire to support different [Puara Module](https://github.com/Puara/puara-module/tree/main) versions, the T-Tree v3.1 was created, which includes a [full rewrite of the serial logic in C++](https://github.com/IDMIL/idmil-puara-serial-library), a [JUCE](https://juce.com/) applet made with [Pamplejuce](https://github.com/sudara/pamplejuce), a working [Pure Data](https://puredata.info) patch, several ceramic art installations, and the Raspberry Pi interface housed at the IDMIL. It was started and completed in the fall of 2026 by Ian Doherty, and members of the support team included Lola Janecky, Ava Berkson, Alex Nieva, and Linnea Kirby.

## Build From Source

**Requirements: Git, CMake**

Clone this repo, `cd T-Tree-v3-1`, and run the following in your terminal:

```bash
git submodule update --init --recursive
cmake -B Builds
cmake --build Builds
```

The resulting binaries are located in `Builds/T-Tree-v3-1_artefacts`.

## Using the T-Tree v3.1 Interface

*This guide mainly applies to users of the physical interface housed at the IDMIL.*

### Basic Use

The T-Tree v3.1 interface creates a WiFi access point on boot (SSID "ttree3"). When the T-Tree v3.1 app launches at startup, it sets the config it uses to point to this access point. Thus, any T-Sticks configured using the app will send OSC data to the interface over the specified port (default 8000).

To connect a T-Stick:

1. Plug in the T-Tree and wait for the app to launch
2. Turn the T-Stick on and wait ~15-20 seconds until it fully boots up
3. Plug the T-Stick into the USB hub on the side of the interface
4. Press "Scan" (you may need to do this several times)
5. When the T-Stick pops up on the screen, press "Configure TStick_XXX" to start the configuration process
6. Wait up to a minute for the T-Stick to configure

Occasionally, the configuration process will time out; in those cases, simply unplug, replug, re-scan, and reconfigure.

Separately, you can run a Pure Data patch on the interface to then generate audio; there is a shortcut on the desktop. See `patches` for some known working patches. The included 1/8" adapter can provide (stereo) audio output, or you can use a different setup (e.g., audio interface over USB, Bluetooth, etc.). This can be configured in the Pure Data settings.

### How to SSH

1. Plug in the T-Tree
2. Close the T-Tree program that automatically opens on startup
3. Click the WiFi icon in the top right toolbar. Under the RALink network adapter, choose the WiFi network your host machine is on (usually Mappings_net)
4. On the host machine, run `ssh ttree3@ttree3.local`. The password is inside the case.

### T-Tree Program and Scripts

All T-Tree-related programs and scripts are located in a folder in the home directory: `~/ttree3`. This includes a cloned version of this repo, located at `~/ttree3/T-Tree-v3-1`.

The symlink `~/ttree3/ttree3` runs the latest build inside of the `T-Tree-v3-1` repo. See **Build From Source** above for more info.

### Startup Script

The T-Tree uses a startup script to configure itself on boot. The startup script is located in the home directory: `~/autostart.sh`.

## Additional Files in This Repo

* `raspi`: Scripts that run on the Raspberry Pi
* `patches`: Pure Data patches used for T-Tree v3.1 exhibitions
* `cad`: CAD STEP files for the T-Tree v3.1 case (created using OnShape)
