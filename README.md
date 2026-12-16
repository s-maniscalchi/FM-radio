# FM-radio (p1,p2,p3,p4) - Swedish Radio

This is a project were I am building my own FM-radio using electrical components and the core is an Arduino Uno.

The idea came to me when I thought of a christmas present to my girlfriend. We live by inspiration from the digital minimalism philosphy and therefore I wanted to give her something I know we both would like but also show my love by doing it by myself. 

## Components:
* **Microcontroller:** Arduino Uno
* **Controls:** KY-040 Rotary Encoder (with push button)
* **FM Receiver:** TEA5767 Stereo FM Module
* **Amplifier:** TDA2822M 2-Channel Stereo Amplifier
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

---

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
Test code is in [`code/stage1/ky040_test_1.ino`](code/stage1/ky040_test_1.ino) and was generated with AI assistance. NOTE: All the code is writted in Swedish.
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

#### My circuit in stage 1
![My electrical circuit in stage 1](images/circuit/circuit_stage_1.jpg)

#### Did some painting on the wood here are the front and one side:
<img src="images/case/front_1.0_painted.jpg" alt="Front side of posicle radio case painted" width="200">
<img src="images/case/side.jpg" alt="Front side of posicle radio case painted" width="200">

---

### Stage 2
I had now received the TEA5767 FM module and the TDA2822M amplifier, so in this stage I wanted to verify communication and test if I could actually receive real FM radio frequencies. The test code is located in [`code/stage2/stage2.ino`](code/stage2/stage2.ino) and was partly AI-generated.

- **FM Receiver integration:** Wired the TEA5767 module to the Arduino Uno over I2C (`SDA`/`SCL`) alongside the KY-040 rotary encoder, and attached a simple wire antenna to the `ANT` pin.
- **Audio verification:** Since the passive Visaton speaker has not arrived yet, I connected the 3.5 mm line-level output of the TEA5767 directly to the AUX input of an Marshall speaker (which has its own built-in amplifier) to verify actual audio playback alongside the Serial Monitor readings.

#### Pinout (Stage 2 Setup)

| Component Pin | Arduino Uno Pin | Notes |
| :--- | :--- | :--- |
| KY-040 `+` (VCC) | `5V` | Power |
| KY-040 `GND` | `GND` | Ground |
| KY-040 `CLK` | `D2` | Encoder clock |
| KY-040 `DT` | `D3` | Encoder data |
| KY-040 `SW` | `D4` | Push button (preset cycle) |
| TEA5767 `VCC` | `5V` | Power |
| TEA5767 `GND` | `GND` | Ground |
| TEA5767 `SDA` | `A4` | I2C Data |
| TEA5767 `SCL` | `A5` | I2C Clock |

#### Testing
Using the Serial Monitor (`9600` baud) and the Marshall speaker via AUX, I verified both signal strength (`0–15`), stereo lock, and real-time frequency tuning. 

A video of the Stage 2 test (tuning frequencies with the KY-040 and hearing the audio through the Marshall speaker) is available here: https://github.com/user-attachments/assets/4693b84e-fbca-46f2-8e45-765c9c77da4f 

### The case 1.0 is done and hope I don't need to make a 2.0 version...
<img src="images/case/case.JPG" alt="posicle radio case painted" width="200">
<img src="images/case/case1.JPG" alt="posicle radio case painted" width="200">
<img src="images/case/case2.JPG" alt="posicle radio case painted" width="200">


