# ESP32 Media Controller

Using an esp32 as a Bluetooth Low Energy media controller (PlayNext, PlayPrevious, Pause/Play, Volume Up, Volume Down).

## Description

The device establishes a single-point pairing (will appear as a keyboard). Using two buttons, u can short single press to change volume, long single press to go to the prev/next track, and double press to pause/play. 

WIP - Battery Management

### Tested with:
* ESP-32 C3 Supermini 
* NodeMCU-32S  

## Getting Started

### What u need

* Platform IO
* Git
* Esp32 Board
* 2 Buttons

### Wiring

C3 Supermini Wiring (Wiring for other boards is very similar):
![C3 Supermini Wiring Image](WiringC3.jpg)
| Pin / Source | Wire Color In Image | Destination |
| :--- | :---: | :--- |
| **GND** | Black |  Button1 `Terminal 1` |
| **GND** | Black | Button2 `Terminal 1` |
| **GPIO 4** | Yellow | Button1 `Terminal 2` |
| **GPIO 7** | Yellow | Button2 `Terminal 2` |

### Setup

* Click green "Code" button and copy the HTTPS URL (ensure to use the correct branch for your esp32 board)
* Open VS Code, press <kbd>Ctrl+Shift+P</kbd> or <kbd>Cmd+Shift+P</kbd> then type <kbd>Git: Clone</kbd> and press Enter
* Paste the GitHub URL, press Enter, and select a folder on your computer where you want to save the project.
* When VS Code prompts you with "Would you like to open the cloned repository?", click Open.
* Wait for Setup: PlatformIO should automatically detect the platformio.ini file, install the required board toolchains and libraries, and configure your workspace. (Watch the bottom status bar for progress).

### Uploading
* Double check the defined pinouts match your wiring in src/main
* Connect your esp 32 board & upload the code

It should now show up as "ESP32 Media Rem" in Bluetooth on your personal device

## Usage


Status:
* Blinking consistently = Unconnected
* Short then long blink = Waking from sleep / booting
* Long blink then short blink = Entering deep sleep

Controls:
* Single Press Button1 = Volume Up
* Single Press Button2 = Volume Down
* Long Press Button1 = Skip Track
* Long Press Button2 = Play Previous Track

* Deep Sleep mode can be entered by holding the volume-up/play-next button for more than 4 seconds, to wake up, press the volume-down/play-previous button.



## Help

If you have any questions, feel free to contact me [here](pandag300@gmail.com)

## Acknowledgments

Inspiration, code snippets, etc.
* [ESP32 BLE Keyboard library](https://github.com/T-vK/ESP32-BLE-Keyboard)
* [Random Nerd Tutorials - ESP32 External Wake Up from Deep Sleep](https://esp32io.com/tutorials/esp32-button)
* [esp32io - ESP32 Button](https://esp32io.com/tutorials/esp32-button-debounce)
* [README-Template](https://gist.github.com/DomPizzie/7a5ff55ffa9081f2de27c315f5018afc)