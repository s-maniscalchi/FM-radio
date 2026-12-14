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

## Problems:
I don't really know how powering will work. My idea right now is that I will use a powerbank but I have ideas of using batteries and an on/off switch.

## Other:
I will also create my own radio case with popsicles and glue. Right now the front lookes like this:
<img src="images/case/front_1.0.jpg" alt="Front side of posicle radio case" width="200">

## Current Progress

### Stage 0
To create an electrical schema I used the website https://app.cirkitdesigner.com because It had most of my components. The one It didn't have I could create and set the pins right. The schema I came upp with looked like this:
![The electrical schema](images/circuit/schema.png)


### Stage 1

I had only received the USB cable, the jumper wires and the button so in Stage 1 I wanted to test how my button works and if it even does it. 

* **Control interface:** Wired the KY-040 rotary encoder to the Arduino Uno and verified step-by-step frequency tuning (`87.5–108.0 MHz`) and button input via the Serial Monitor.
* **Control logic:** Designed the single-knob interface—rotate to fine-tune frequency, short press to cycle through preset channels, and press and hold to turn the radio off/on.

#### Pinout (Current Setup)

| KY-040 Pin | Arduino Uno Pin |
| :--- | :--- |
| `+` (VCC) | `5V` |
| `GND` | `GND` |
| `CLK` | `D2` |
| `DT` | `D3` |
| `SW` | `D4` |

#### Testing
Test sketch is in [`code/ky040_test/ky040_test_1/ky040_test_1.ino`](code/ky040_test/ky040_test_1/ky040_test_1.ino) and was generated with AI assistance. NOTE: All the code is writted in Swedish.
By going into *serial monitor* I could test by rotating the button and pressing the button if I received what I had expected. I got this:

```code
Frekvens: 99.4 MHz
=== KY-040 Test startad ===
Vrid ratten for att andra frekvens, tryck in knappen for att testa SW.
Frekvens: 99.4 MHz
Medurs (+0.1 MHz) -> Frekvens: 99.5 MHz
Medurs (+0.1 MHz) -> Frekvens: 99.6 MHz
Medurs (+0.1 MHz) -> Frekvens: 99.7 MHz
Medurs (+0.1 MHz) -> Frekvens: 99.8 MHz
Medurs (+0.1 MHz) -> Frekvens: 99.9 MHz
Moturs (-0.1 MHz) -> Frekvens: 99.8 MHz
Moturs (-0.1 MHz) -> Frekvens: 99.7 MHz
Moturs (-0.1 MHz) -> Frekvens: 99.6 MHz
Moturs (-0.1 MHz) -> Frekvens: 99.5 MHz
Knapp tryckt (SW)! Aktuell frekvens: 99.5 MHz
Knapp tryckt (SW)! Aktuell frekvens: 99.5 MHz
Knapp tryckt (SW)! Aktuell frekvens: 99.5 MHz
Knapp tryckt (SW)! Aktuell frekvens: 99.5 MHz
Knapp tryckt (SW)! Aktuell frekvens: 99.5 MHz
Knapp tryckt (SW)! Aktuell frekvens: 99.5 MHz
Moturs (-0.1 MHz) -> Frekvens: 99.4 MHz
Moturs (-0.1 MHz) -> Frekvens: 99.3 MHz
Moturs (-0.1 MHz) -> Frekvens: 99.2 MHz
```
Which is exactly what I wanted.
---
#### My circuit in stage 1
![My electrical circuit in stage 1](images/circuit/circuit_stage_1.jpg)

#### Did some painting on the wood here are the front and one side:
<img src="images/case/front_1.0_painted.jpg" alt="Front side of posicle radio case painted" width="200">
<img src="images/case/side.jpg" alt="Front side of posicle radio case painted" width="200">






