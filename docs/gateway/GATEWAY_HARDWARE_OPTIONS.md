# Gateway hardware options

Prepared 2026-12-01 from manufacturer documentation, for the owner's decision.
**No gateway hardware has been chosen.** Nothing here was tested on hardware.

## What the gateway needs

- An ESP32-S3 (on-chip classical CAN controller, called TWAI, plus Wi-Fi for ESP-NOW).
  The TWAI controller has a listen-only mode that sends no dominant bits, not
  even ACK or error frames. That is a software setting, not a hardware
  guarantee [E2].
- A CAN transceiver that can be held **receive-only in hardware** before any
  vehicle connection ([OG-0021b](../testing/OG-0021b-VEHICLE-SIGNALS-HARDWARE-DECISION.md)).
- Isolation and bus protection, and a supply that can later run from 12 V.

No ESP32 board already on hand has a CAN transceiver, so every route needs at
least one new part.

## Boards already on hand

| Board | CAN | Fit as gateway |
| --- | --- | --- |
| ESP32-S3-DevKitC-1-N8R8 (ordered; arrival not recorded) | None on board. ESP32-S3 TWAI available. 8 MB flash, 8 MB PSRAM; 36 header GPIO, of which GPIO35–37 are used by the PSRAM; powered by USB, 5 V or 3.3 V pins, no 12 V input [E1]. | Good controller for the OG-0021b design, with an added transceiver and a 5 V supply. |
| Heltec WiFi LoRa 32 V4.2 / V4.3 (4) | None listed [H1]. Header pins partly used by GNSS power, Vext and the LED [H2]. | Possible but poor: the boards are needed for MeshTrail, and the LoRa and GNSS parts are of no use here. |
| ELECROW ThinkNode G3 (1) | None. A single-channel LoRaWAN gateway with Wi-Fi/Ethernet; no GPIO header or expansion interface listed [T1]. | Not usable. |
| Waveshare 1.75-inch round displays (2) | None. | They are the gauges, not the gateway. |

## Transceivers

| Part | Receive-only in hardware | Bus rating | Notes |
| --- | --- | --- | --- |
| NXP TJA1051T/3 | Yes: S pin HIGH turns the transmitter off while the receiver keeps working. S has an internal pull-down, so it must be tied HIGH [N1]. | CANH/CANL −58 to +58 V [N1] | VCC 4.5–5.5 V; VIO 2.8–5.5 V suits 3.3 V logic [N1]. |
| Analog Devices ADM3057E (OG-0021b choice) | SILENT pin ignores TXD for listen-only [A1]. | ±40 V [A1] | Isolated signal and power in one package, 5 V supply [A1]. The full datasheet could not be re-read on 2026-12-01; OG-0021b read it on 2026-10-11. No ADM3057E evaluation board was found; ADI points to EVAL-ADM3055EEBZ [A2]. |
| TI SN65HVD230 | Rs HIGH gives a "listen only" standby with the driver off [S1]. Full-speed reception in standby is not documented, and one report says it received nothing [S2]. | −4 to +16 V [S1] | Weak bus rating for a vehicle. Not recommended. |

## Ready-made ESP32-S3 CAN boards

| Board | Transceiver and isolation | Power | Receive-only in hardware |
| --- | --- | --- | --- |
| Waveshare ESP32-S3-RS485-CAN | TJA1051T/3 behind a digital isolator, isolated power, TVS [W1, W2] | 7–36 V screw terminal or USB-C [W3]; DIN-rail case; 16 MB flash, 8 MB PSRAM [W2] | No, as shipped. The schematic drawing shows S (U8 pin 8) tied to isolated ground through R18, a 0 Ω resistor: normal mode, so the board can transmit and ACK [W1]. Confirmed 2026-12-15. A small board change makes it receive-only; see [Receive-only change](#receive-only-change-for-the-waveshare-board). |
| Autosport Labs ESP32-CAN-X2 | Two CAN ports: TWAI on IO6/IO7, plus MCP2515 [X1] | 6–20 V, 40 V maximum [X1] | Transceiver part not published; unknown. |
| LILYGO T-2CAN | 2 × MCP2515 over SPI, not the on-chip TWAI; isolation "supported" [L1, L2] | 12–24 V or USB-C [L2] | Unknown. Would need a new SPI CAN driver. |

## Recommendation

**Waveshare ESP32-S3-RS485-CAN**, with one documented change before it ever
touches a vehicle: the transmit path disabled in hardware (S held HIGH) and
checked with a second CAN node. The steps are below.

Why: it is one ready-made board with an ESP32-S3, an isolated TJA1051, bus
protection, a 7–36 V input and a case. That is the least assembly for a safe
result. Bench work on a synthetic bus can start with software listen-only while
the change is prepared. The existing TWAI receiver and gateway loop code apply
unchanged.

Alternative: the OG-0021b design (DevKitC-1 + ADM3057E + TVS + external 5 V).
It is receive-only by wiring from the start, but it needs a custom carrier
board or hand wiring, and a separate 12 V supply design later.

Either way, buying hardware and every physical step need the owner's OK.

## Receive-only change for the Waveshare board

What the schematic drawing shows (read 2026-12-15 from [W1], one page,
SHA-256 `c6620c0f318166c043733febd0c30835972c9cd09dcda4395fb39526fd5ea915`):

| Item | Drawing | Meaning |
| --- | --- | --- |
| U8 TJA1051T/3 pin 8 (S) | R18 `0R` to SGND (isolated ground) | Normal mode: the board transmits and ACKs. |
| U8 pin 5 (VIO) | Relay-3V3 (isolated 3.3 V) | The level S must be pulled to for silent mode [N1]. |
| U8 pin 1 (TXD) | CAN_TXD from isolator U9 (π163E31) pin 15, driven by ESP32 TXD2 | One-way isolated path; nothing else drives it. |
| R19 120 Ω termination | Selected by a jumper on header H1, between CANH and CANL | Fitted for a bench bus; removed on a vehicle, which is already terminated. |

Removing R18 alone is **not** enough: S has an internal pull-down, so an open
S pin is still normal mode [N1].

Planned change (device steps, after purchase, with the owner's OK; the board
layout is not published, so pad positions are checked on the board first):

1. Photograph both sides of the board and find R18 next to U8. Confirm with a
   meter, power off, that one R18 pad reads 0 Ω to U8 pin 8 and the other 0 Ω
   to the isolated ground (SGND), not to the ESP32 ground.
2. Remove R18.
3. Join R18's S-side pad to Relay-3V3 (U8 pin 5, or the Relay-3V3 pad of
   decoupling capacitor C36), with a short wire or a 0 Ω to 1 kΩ resistor. Use the **isolated**
   3.3 V only; the ESP32-side 3.3 V would bridge the isolation barrier.
4. Check with a meter, power off: U8 pin 8 to U8 pin 5 near 0 Ω (or the fitted
   resistor), and no continuity from pin 8 to SGND or to the ESP32 ground.
5. Power on from USB only (no CAN connection): U8 pin 8 reads about 3.3 V to SGND.
6. Bench proof on a two-node bus (the gateway and one CAN adapter, H1 jumper
   fitted so the bus is terminated): run the gateway firmware with TWAI in
   **normal** mode and have it try to transmit. The adapter must see no frames
   from the gateway, and the adapter's own frames must get **no ACK** (ACK
   errors at the adapter) while the gateway still receives and logs them. That
   shows both transmit and ACK are blocked in hardware.
7. Record the photos, readings and the bench log as device evidence. Mark the
   board as modified (label on the case).

On a vehicle the firmware also keeps TWAI in listen-only mode [E2]. That is a
second layer; the hardware change is the one that must hold if the firmware
is wrong.

## Sources (read 2026-12-01; W1 drawing re-read 2026-12-15)

- E1: [ESP32-S3-DevKitC-1 user guide v1.0](https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32s3/esp32-s3-devkitc-1/user_guide_v1.0.html) and [v1.1](https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32s3/esp32-s3-devkitc-1/user_guide_v1.1.html)
- E2: [ESP-IDF TWAI for ESP32-S3](https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-reference/peripherals/twai.html)
- N1: [NXP TJA1051 datasheet Rev. 9](https://www.nxp.com/docs/en/data-sheet/TJA1051.pdf), sections 7.1.2 and 7.2.2, Table 5
- A1: [ADI ADM3057E product page](https://www.analog.com/en/products/adm3057e.html) and [ADM3055E/ADM3057E datasheet](https://www.analog.com/media/en/technical-documentation/data-sheets/adm3055e-adm3057e.pdf)
- A2: [Würth Elektronik reference for EVAL-ADM3055EEBZ](https://www.we-online.com/en/components/icref/analog-devices/ADM3057E-EVAL-ADM3055EEBZ-Other-1)
- S1: [TI SN65HVD230 datasheet](https://www.ti.com/lit/ds/symlink/sn65hvd230.pdf), section 10.4.3
- S2: [TI E2E thread on SN65HVD230 standby](https://e2e.ti.com/support/interface-group/interface/f/interface-forum/1161897/sn65hvd230-how-to-use-standby-mode)
- W1: [Waveshare ESP32-S3-RS485-CAN schematic](https://files.waveshare.com/wiki/ESP32-S3-RS485-CAN/ESP32-S3-RS485-CAN-Schematic.pdf)
- W2: [Waveshare ESP32-S3-RS485-CAN product page](https://www.waveshare.com/esp32-s3-rs485-can.htm)
- W3: [Waveshare ESP32-S3-RS485-CAN wiki](https://www.waveshare.com/wiki/ESP32-S3-RS485-CAN)
- X1: [Autosport Labs ESP32-CAN-X2 wiki](https://wiki.autosportlabs.com/ESP32-CAN-X2)
- L1: [LILYGO T-2CAN repository](https://github.com/Xinyuan-LilyGO/T-2CAN)
- L2: [CNX Software on the T-2CAN](https://www.cnx-software.com/2025/10/20/lilygo-t-2can-upgrades-ttgo-t-can485-with-esp32-s3-dual-isolated-can-bus/)
- H1: [Heltec WiFi LoRa 32 V4](https://heltec.org/project/wifi-lora-32-v4/)
- H2: [espboards.dev Heltec WiFi LoRa 32 V4 pinout](https://www.espboards.dev/esp32/heltec-wifi-lora-32-v4/)
- T1: [ELECROW ThinkNode G3](https://www.elecrow.com/thinknode-g3-single-channel-lorawan-gateway-esp32-s3-chip-smart-home-smart-iot-solutions.html)
