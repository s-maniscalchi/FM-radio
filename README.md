# FM-radio (p1,p2,p3,p4)

This is a project were I am building my own FM-radio using electrical components and the core is an Arduino Uno.

The idea came to me when I thought of a christmas present to my girlfriend. We live by inspiration from the digital minimalism philosphy and therefore I wanted to give her something I know we both would like but also show my love by doing it by myself. 

## Components:
* **Microcontroller:** Arduino Uno
* **Controls:** KY-040 Rotary Encoder (with push button)
* **FM Receiver:** TEA5767 Stereo FM Module *(arriving soon)*
* **Amplifier:** TDA2822M 2-Channel Stereo Amplifier *(arriving soon)*
* **Speaker:** Visaton FR 10HM (100 mm, 20W) *(arriving soon)*
* **Enclosure & Wiring:** Handcrafted wooden craft-stick enclosure, breadboard, jumper wires, and 4.8 mm flat-spade speaker connectors

## Current Progress

### Stage 0
To create an electrical schema I used the website https://app.cirkitdesigner.com because It had most of my components I the one It didn't have I could create and set the pins. The schema I came upp with looked like this:
![The electrical schema](images/schema.png)


### Stage 1

* **Control interface:** Wired the KY-040 rotary encoder to the Arduino Uno and verified step-by-step frequency tuning (`87.5–108.0 MHz`) and button input via the Serial Monitor.
* **Control logic:** Designed the single-knob interface—rotate to fine-tune frequency, short press to cycle through preset channels, and press and hold to turn the radio off/on.
* **Enclosure planning:** Defined the structural dimensions for the custom craft-stick housing and speaker mounting.

## Pinout (Current Setup)

| KY-040 Pin | Arduino Uno Pin |
| :--- | :--- |
| `+` (VCC) | `5V` |
| `GND` | `GND` |
| `CLK` | `D2` |
| `DT` | `D3` |
| `SW` | `D4` |

