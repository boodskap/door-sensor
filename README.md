# Door Sensor

A battery sensor for a door or window that you can print and build yourself. It tells you at once when the door opens or shuts, and warns when it was left open.

| On the door frame, with its magnet on the door | Battery pack tipped out to charge |
|---|---|
| ![The sensor on a door frame, with the magnet beside it on the door](docs/images/on_the_door.png) | ![The battery pack tipped out of the case](docs/images/pack_out.png) |

The case is 84 × 83 × 24 mm.

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.

## What it does

- **Tells you when the door opens and shuts,** normally within a few seconds.
- **Warns when it was left open,** after five minutes at first. You can choose another time, or none.
- **Counts the openings,** so a visit is not lost if the receiver was off for a while.
- **Runs for about a year on one charge.** The battery pack snaps out and charges from a USB charger. [More below](#battery).
- **Uses the home receiver or LoRaWAN.** It reports to the [LoRa Receiver](https://github.com/boodskap/lora-receiver), which can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform, or to a LoRaWAN gateway. You can switch later without opening it.

```mermaid
flowchart LR
  D[Magnet on the door] --> S[Door sensor]
  S -- LoRa --> R[Home receiver]
  S -- LoRaWAN --> G[Gateway and network server]
  R -- home Wi-Fi --> B[Boodskap]
  G --> B
```

> [!CAUTION]
> This is a convenience, not a burglar alarm, and it must not be relied on to keep a child or a pet away from a pool, a balcony or a road. A magnet can fool it, and a message can be late or lost.

## How it fits together

![Cutaway of the door sensor above a door, with its magnet on the door](docs/images/cutaway.png)

![Exploded view of the door sensor with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified, and wires and screws are left out.

## Parts and cost

About **₹2,280** for one sensor, before delivery. Prices were on Indian shops' pages in December 2026, and those marked "est." are our estimates. The home receiver is separate and costs about ₹3,100. One receiver serves all your sensors.

| Part | About ₹ |
|---|---|
| Seeed XIAO nRF52840 with Wio-SX1262 radio and antenna, sold as a kit ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1,519 |
| MC-38 door contact with magnet ([Robocraze](https://robocraze.com/products/mc-38-wired-magnetic-house-security-alarm-sensor-for-door-and-windows)) | 32 |
| LiPo cell 103450, 3.7 V 1800 mAh, with protection board, at most 50.5 mm long over everything ([Probots](https://probots.co.in/3-7v-1800mah-lipo-battery-103450-open-ended.html)) | 339 |
| TP4056 charger board, USB-C, with protection: B+, B−, OUT+ and OUT− pads ([Robocraze](https://robocraze.com/products/tp4056-battery-charger-c-type-module-with-protection-1)). Or our own [board with a temperature sensor](https://github.com/boodskap/lora-receiver/tree/main/hardware/battery-pack-pcb), which stops charging when the cell is too hot or cold. Nobody has made or tested that one yet | 18 |
| Magnetic spring contact pair, 2-pin ([Probots](https://probots.co.in/2p-magnetic-spring-loaded-pogo-pin-male-female-connector-socket-2-54-mm-pitch-dip.html)) | 149 |
| Resistor 1 kΩ | 2 (est.) |
| M2.5 × 8 mm screws: 3 pan head, 4 countersunk | 30 (est.) |
| Screws for the frame: two 4 mm pan head, two 3.5 mm countersunk | 10 (est.) |
| About 75 g of PETG or ASA filament | 80 (est.) |
| Wire, heat-shrink tube, foam and mounting tape, epoxy | 100 (est.) |

> **The battery cell's length:** ask the shop for it or measure it before you buy several: many are 51 to 54 mm and do not fit. Never press, bend or fold a cell to make it fit. If yours is longer, take type 103048 (48 x 30 x 10 mm, about 1500 mAh) or 103040 (40 x 30 x 10 mm, 1200 mAh), also with a protection board. The battery then lasts about a sixth or a third less.

## Printing

> [!TIP]
> Measure the spring contacts, the charger board, the door contact and the battery cell before you print. Their sellers do not state every size. If yours differ, change `contact_l`, `contact_w`, `switch_l` and `switch_w` in [`case.part.txt`](hardware/source/case.part.txt) and `board_l` in [`pack.part.txt`](hardware/source/pack.part.txt). The pack is made for a cell of 50 × 34 × 10 mm and leaves about 2 mm above it, because these cells vary and swell a little with age. Do not press in a larger one.

Use PETG or ASA with 4 walls and 0.2 mm layers. Nothing needs supports, and the files already lie the right way up. PLA is not a good choice, because the charger gets warm and the latch bends often.

| File in [`hardware/stl`](hardware/stl) | Copies |
|---|---|
| `case.stl`, `lid.stl` | 1 each |
| `pack_shell.stl`, `pack_cover.stl` | 1 each, and 1 more of each for a spare pack |
| `magnet_riser_5mm.stl`, `magnet_riser_10mm.stl` | Only if the door lies deeper than its frame. Stack them as you need |

[`door_sensor_plate.3mf`](hardware/door_sensor_plate.3mf) holds all of them together, and [`door_sensor.step`](hardware/door_sensor.step) is for changing them in a CAD program.

## Wiring

![Wiring diagram with every part named](docs/images/wiring.png)

| From | To |
|---|---|
| Battery pack +, − | XIAO BAT+, BAT− pads |
| Door contact, one wire | D7 through 1 kΩ |
| Door contact, other wire | GND |

The radio board uses D1 to D5 and D8 to D10, so leave those free. The BAT pads are under the XIAO: solder that lead before the radio board covers them.

The door contact has to be closed while its magnet is near. Sellers call this type normally closed (NC) or normally open (NO), so check yours with a meter: it should beep with the magnet beside it, and be silent without.

## Circuit board

The pictures of the board are [at the top of this page](#door-sensor).

The board replaces the wiring above. The radio boards are the same bought ones, and the program does not change. It also protects the XIAO against a battery that is plugged in the wrong way round. The pictures of the radio boards are simplified.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/door_sensor_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

| File in [`hardware/pcb`](hardware/pcb) | For |
|---|---|
| `door_sensor.kicad_pro`, `.kicad_sch`, `.kicad_pcb` | Editing in KiCad 9 |
| `fabrication/door_sensor_gerbers.zip` | The board maker. Order 2 layers, 1.6 mm thick, with a lead-free finish |
| `fabrication/door_sensor_parts_list.csv`, `door_sensor_placement.csv` | The small parts. The shop's part numbers are left empty, so choose them and check each part's direction in the maker's preview |
| `fabrication/door_sensor_schematic.pdf`, `door_sensor_assembly_drawing.pdf` | Building and reviewing |

| Socket | What goes in |
|---|---|
| BATTERY, JST PH 2-pin | The wires from the case's spring contacts, + and − as marked |
| DOOR, JST XH 2-pin | The two wires of the door contact, either way round |

1. Solder the small parts, or have the board maker do it, and then the two sockets.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Plus and minus are marked on the XIAO and on the board. Put the XIAO on, with the wires through the two inner holes. Check that they do not touch each other or other pads, solder the 14 pins and then the two wires, and cut them short.
3. Solder two 1 × 7 pin rows for the LoRa board. Do not plug it on yet: one of the board's screws sits under it.
4. Check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
5. Plug the LoRa board on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna. Power it from USB only, without the battery, and load the program.
6. Take the LoRa board off again. Screw the board to the three small posts in the case with M2 × 5 mm screws. **Longer ones can come through the floor.** Plug the LoRa board back on.
7. Check the battery wires' polarity with a meter, and plug them in, without USB.

Cut the soldered pins to 2 mm or less, because there is only 2.5 mm under the board. The height of the LoRa board's sockets (8.5 mm) and the thickness of both radio boards (1.2 mm) are our estimates. Measure yours before you order.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/door_sensor`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

The light on the XIAO blinks green once when the radio works, and red five times when it does not.

## Putting it together

First load the firmware and try everything on the table.

![Inside of the case: door contact on the left, radio on the right, magnet outside](docs/images/inside.png)

1. Glue the spring half of the contacts into the case's tower, with its wires led out through the opening.
2. Stick the wired half of the door contact between the small ribs on the floor, with a long side against the far wall. Outside, two short grooves in that wall show where it is.
3. Solder everything as in the wiring diagram, insulate every joint, and stick in the radio between the small round posts. With the [circuit board](#circuit-board), use its steps instead of this wiring. Coil up the contact's spare cable. Keep the antenna flat along a side wall, away from the battery. Leave the lid off until the case is on the door frame.
4. Wire the pack: cell red to B+, black to B−, OUT+ and OUT− to the flat half of the contacts. Keep the cell's bare wires apart all the time, and do not solder onto the cell itself.
5. **Before you glue the pack's contacts, check with a meter that plus meets plus, and that the magnets attract.** Let this half find its place on the other one, and then glue it. Screw on the pack's cover with the three pan head screws.
6. Put the pack's two tabs into the slots, and press the other end down until it clicks.

### Fitting it to the door

1. Hold the case on the frame with the two grooves toward the door. The side of the handle is best, or above the door near that side, as in the picture above. Take the pack out and fix the case with **four screws**: two 4 mm pan head screws behind the pack (32 mm apart), and two 3.5 mm countersunk ones at the ends of the other bay (71.6 mm apart). Then screw on the lid. With the two behind the pack alone, a pull at the lid can crack the floor. Strong mounting tape is the other way, but we have not tested how well it holds.
2. Shut the door. Stick the magnet on the door between the two grooves, with a long side toward the case and about 5 mm from it. If the door lies deeper than the frame, put printed risers under the magnet.
3. Open and shut the door a few times, and look at the receiver's page.

Sellers state that the contact works up to 15 to 25 mm from its magnet, and the case's wall takes 2 mm of that. A steel door or frame shortens the distance. Move the magnet closer, or put a riser under it.

**If the case does not fit beside the door,** keep the contact outside. Drill through the thin round spot in the case's wall (4.5 mm), bring the cable in there with a cable tie round it on the inside, and stick the contact and its magnet to the frame and the door.

In a simulation of the case in PETG at 40 °C, a pull of 20 N at the lid stayed about 8 times below what breaks it, with all four screws. This is an estimate for one printed part. It does not cover the screws, the wood or a poor print.

## Setting it up

Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The sensor has its own card there. Open the card's settings to give it a name.

It reports at once when the door opens or shuts or was left open, and otherwise every hour to show that it still works:

| Name | Meaning |
|---|---|
| `open` | whether the door is open |
| `left_open` | whether it has been open for too long. The receiver warns when this says yes |
| `count` | how often it was opened since the battery pack was put in |
| `battery_mv`, `battery_low` | its battery |

### Settings

| Name | First value | Meaning |
|---|---|---|
| `period_s` | 3600 | Time between reports when nothing happens |
| `door_delay_min` | 5 | Minutes until it warns about an open door, 0 for no warning |

Change them on the receiver's web page, over LoRaWAN, or by USB: connect the XIAO, open the Arduino IDE's Serial Monitor with line ending "New Line", and type `help`. Closing the Serial Monitor starts the sensor again. A setting sent by radio arrives with the sensor's next report.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band.

1. Over USB, type `show` to see the DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. To change a setting, send a downlink on port 1, such as `{"door_delay_min": 10}`. `{"link": "receiver"}` goes back to the home receiver.

LoRaWAN allows only a little sending each hour. On a busy door some reports are therefore late, also a left-open warning, and several openings can come in one report. `count` still has them all. For a busy door, the home receiver is the better choice.

## Battery

**Expected life: about 17 months with 20 openings a day, and 11 months with 100.** This is a calculation and not a measurement, from about 1500 usable mAh:

| Use | mAh a day |
|---|---|
| The cell's own loss | 1.5 |
| Sleeping, and looking at the door twice a second | 0.7 |
| 24 hourly reports | 0.25 |
| 20 openings, which make 40 reports | 0.4 |
| **Together** | **about 2.9** |

Sums like these tend to be hopeful, and a weak radio link shortens the life, so expect less until you have measured it. There is no solar panel, because it is too dark beside most indoor doors. To charge:

1. Press the button at the pack's end toward the pack, and lift that end out. The sensor stays on the wall.
2. Plug a standard USB cable and charger into the pack. It takes two to three hours.
3. Tabs in first, then press the other end down until it clicks.

The sensor does not watch the door while the pack is out, and `count` starts again at 0. A second pack makes this short, or you can charge the pack in place. The receiver says when the battery is low. It cannot show that the pack is charging: the light on the charger board does that.

> [!WARNING]
> - Charge where you can see it, on a hard surface, at room temperature. The charger gets warm, so keep its slots open.
> - Do not carry a loose pack with keys or coins. Its contacts are live.
> - Some of these charger boards do not charge from a USB-C to USB-C cable. A USB-A to USB-C cable works.
> - Do not use a swollen, dented or unprotected cell.

## Limits

- **Dry indoor places only.** Rain, or sun on an outside door, is not for this case.
- **Very short openings.** It looks twice a second, so an opening of less than half a second can be missed.
- **No receiver, no message.** Messages need the receiver, its power and your internet. If the receiver was off, the sensor keeps trying, but it does not tell when each opening happened.
- **Privacy.** A door's times say when people are at home. Readings to the home receiver are signed, so they cannot be forged without your key, but they are not encrypted. LoRaWAN encrypts them. Tell the people who live with it.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the door sensor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 200 x 135 x 75 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

**Untested so far:** the print and its snap fit, the wiring, the radio range, the battery life, how near the magnet has to be on wooden, aluminium and steel doors, and years of use.

**What to improve**

- The next step after the [circuit board](#circuit-board) here: one board with its own certified radio module, the charger and a reed or Hall switch, in place of three bought boards and a wired contact. It would make the case much smaller and cheaper.
- Measure the sleep current first, since it decides the battery life. Waking on the contact, in place of looking twice a second, saves some more.
- A battery and charger with a temperature sensor, and a USB-C socket that works with every cable.
- A different key in each unit, set at the factory, and encryption on the home link too.
- Signs of tampering: the case opened or pulled off, or a second magnet held against it.
- Software updates by radio or Bluetooth, and a test jig for the production line.

**What to look at for approval** (a starting point, not legal advice, so ask a test laboratory)

| For | Look at |
|---|---|
| Radio in India | Equipment Type Approval (ETA) from the WPC wing |
| Battery in India | BIS registration, IS 16046, which follows IEC 62133 |
| Sending batteries | UN 38.3 |
| Europe | CE marking under the Radio Equipment Directive, with EN 300 220 for this kind of radio |
| Use in an intrusion alarm | EN 50131-2-6 for magnetic opening contacts, and EN 50131-5-3 for wireless ones. This design does not claim to meet them |

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/door_sensor`](firmware/door_sensor) | The program. `contact_watch.h` watches the contact and can be used as it is for a gate, a letterbox or a box with a lid. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, the source of the 3D model in `source`, and the circuit board in `pcb` |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has the MIT license too.
