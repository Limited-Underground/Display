# OG-0021b vehicle, signals and protected gateway decision

Prepared 2026-10-11 for owner review. **Not accepted by the owner yet.**
Restored to the repository on 2026-12-01: the original was written in a local
checkout and never committed; a verified copy survived in a private backup. The
[progress log](../PROGRESS_LOG.md) already refers to this file.

This is a source-backed proposal, not a supported vehicle or an electrically
validated installation. A host test passing never equals physical acceptance.

Restoration edits: the owner's chosen vehicle is not named in this public copy
(the private original keeps it), workspace paths and tool-run details were
removed, and Trail was renamed MeshTrail. The engineering content is unchanged.
The [gateway hardware options](../gateway/GATEWAY_HARDWARE_OPTIONS.md) page
compares this proposal with hardware already on hand.

## Decision asked for

The owner chose one first vehicle (a gasoline passenger vehicle; no VIN needed)
and asked for horizontal and vertical angle first, then RPM, speed, compass and,
if possible, check-engine/status.

Proposal: one stationary, dry, externally powered bench profile with

- one existing round display as the gauge, using its own motion sensor for angle;
- one separate ESP32-S3 board as the passive (listen-only) gateway;
- the receiver, protection and power parts listed below.

Nothing here allows a vehicle battery connection, permanent installation, road
use, a purchase or a physical connection. Display stays optional to MeshTrail V1.
Optional GNSS/time, the MeshTrail bridge and OTA are left to OG-0023c.

## Requested signals

"Horizontal angle" is proposed as side-to-side roll and "vertical angle" as
fore-aft pitch, relative to a calibrated vehicle-fixed frame. These are proposed
labels, not an accepted rollover or safe-slope limit. Compass heading is never
substituted for either.

| Priority / view | Source | Proposed behavior and unavailable state |
| --- | --- | --- |
| 1a horizontal angle (roll) | The display board's QMI8658 accelerometer/gyro [S1]; inclination method [S2]. Local sensor, not CAN. | Signed degrees while stationary or slow-moving, after rigid mounting, axis mapping and zero calibration. No number before calibration or with a missing, invalid or stale sensor. Acceleration, turning and vibration can spoil a gravity-based angle; dynamic accuracy unknown. |
| 1b vertical angle (pitch) | Same sensor and method, fore-aft axis. | Same rules. No slope warning threshold or accuracy is claimed. |
| 2 RPM | Factory tachometer exists; no lawful vehicle-specific passive CAN ID, bit layout or scaling is available. | Requested, **unavailable** in this passive profile. The synthetic J1939 EEC1 test fixture is not this vehicle's definition. No diagnostic queries. |
| 3 speed | Factory speedometer; passive message, source, scaling and age unknown. | Requested, **unavailable**. Never inferred from another signal. |
| 4 compass | Factory compass exists; the QMI8658 has no magnetometer [S1], and gyro yaw has no north reference. | Requested, **unavailable**. No GNSS course substitute or new compass hardware here. |
| 5 check-engine/status | Lamp behavior is documented by the maker; passive definition and source ECU unknown. | Requested, **unavailable**, shown as unavailable and never as "no faults". No code clearing, no diagnostic requests, no "vehicle healthy" badge. |
| Extra status | Sensor calibration/quality, gateway link and data age, receiver fault state ([architecture](../ARCHITECTURE.md)). | Shown beside the requested views. Missing gateway data must not hide the independent local angle. |

Owner manuals and maker notes give meaning, not permission to copy service
databases or proof of bus traffic. Standard OBD request/response availability
does not show that a value is broadcast passively. The
[Veepeak adapter](../../hardware/VEEPEAK_OBDCHECK_BLE_BRINGUP.md) stays a separate
active diagnostic tool and is not this gateway.

## Proposed hardware and electrical boundary

| Part | Proposed choice | Condition before use |
| --- | --- | --- |
| Gauge and angle | Existing `OG-DISP-001` Waveshare ESP32-S3-Touch-AMOLED-1.75-B (SKU 31262), QMI8658 [S1]. | Board revision and IMU operation unknown; OG-0021c covers identification and recovery. Battery-free USB power, rigid mount. Keep `OG-DISP-002` untouched. |
| Gateway controller | Espressif ESP32-S3-DevKitC-1-N8R8, on-chip classical CAN (TWAI) [S4, S5]. | Separate gateway role. Arrival, revision and pin choice unknown. Run TWAI in listen-only mode with no transmit call. Software alone is not electrical passivity. |
| Transceiver and isolation | Analog Devices **ADM3057E** (ADM3057EBRWZ), datasheet Rev D [S6]: isolated signal and power. | SILENT (pin 6) tied to VIO; TXD (pin 7) tied high and never connected to an MCU transmit pin; STBY low; RXD only to the controller receive pin. SILENT must never float or be under software control. |
| Bus protection, termination | **Nexperia PESD2CANFD24V-T** dual CAN TVS [S7]; ADM3057E bus fault limit ±40 V [S6]. No added termination. | The TVS rating at 1 A is not a universal clamp. Pulse current, parasitics and loading must keep the transceiver inside its limits; not proven here. The bench uses its own correctly terminated synthetic bus. |
| Vehicle connector | High-speed CAN through a keyed J1962 (OBD-II) harness: pin 6 CAN-H, 14 CAN-L, 5 signal ground, from a generic diagram [S8]. Pin 16 (battery) not connected; all other pins isolated. | The vehicle's wiring, bus speed, network visibility and connector are **unknown** until the maker's service information is checked. No assumed 500 kbit/s, J1939 or proprietary IDs. No connection until resolved. |
| Power | **Mean Well GST25B05-P1J** Class II external AC/DC, 5 V / 4 A / 20 W, with short, overload and overvoltage protection [S9], feeding the gauge USB and the gateway 5 V input. | Bench profile only. Polarity, cable ratings, a power-only USB path and measured voltage and current must be checked first. Its overvoltage cut-off is not a 5.5 V clamp for downstream parts. |
| Isolation | Bus ground (GND2) only to the bus reference; logic ground (GND1) stays on the low-voltage side [S6]. | No DC path across the CAN barrier through shields, test gear, USB, chargers or power ground. Part ratings do not prove the assembly is isolated. |
| Environment | Dry, stationary, indoor or covered, 20–30 °C, non-condensing, wiring secured; no engine bay, wet area, hot parked cabin or motion. | An engineering limit, not a certified one. The ADI part is industrial grade; the assembly is not automotive qualified. |
| Vehicle 12 V or permanent power | **Not in this profile.** No battery or J1962 pin 16 supply. | Reverse battery, cranking, jump start, load dump, sleep drain and ignition switching need a separate approved power design before any installation. |

The fixed SILENT wiring comes from the maker's receive-only truth table: RXD
stays active while the transmitter is disabled [S6]. Power-up, brownout,
unpowered attachment, reset, wrong bitrate and damaged-part behavior still need
physical tests. A gateway or display failure must never affect the vehicle.

## Power budget (proposed caps, not measurements)

If a part needs more than its allocation, the profile fails; supply and cable
limits are not quietly raised.

| Load | 5 V allocation | Basis |
| --- | ---: | --- |
| One round gauge (MCU, IMU, PMIC) | 2.000 A / 10.000 W | Engineering cap; vendor peak not published. |
| ESP32-S3 gateway board | 0.750 A / 3.750 W | Board allowance. Espressif recommends at least 500 mA at 3.3 V [S5]; that is not the board maximum. |
| ADM3057E isolated power | 0.040 A / 0.200 W | Datasheet maximum, silent/recessive [S6]. |
| ADM3057E logic supply | 0.005 A / 0.025 W | Datasheet 5 mA maximum [S6], charged at 5 V (VIO is really 3.3 V). |
| Distribution and measurement | 0.100 A / 0.500 W | Engineering allowance. |
| **Total** | **2.895 A / 14.475 W** | At 5 V. |
| **Total plus 25% reserve** | **3.619 A / 18.094 W** | Below the 4 A / 20 W supply rating [S9]. |

Cabling must carry 4 A in total and each branch its own allocation; a generic
USB cable is not assumed to carry it. The supply is ±5% [S9]: check voltage,
ripple and cable drop at both board inputs during startup, radio and brightness
peaks. ADM3057E VCC must stay 4.5–5.5 V [S6].

Proposed targets: angle sampled at 20 Hz, screen refresh 10 Hz, stale after
500 ms. Vehicle signals have no promised rate while unavailable. Missing or
error values stay obvious; a frozen number is never shown as current.

## What stays open

- The owner's acceptance of this whole matrix (or changes to it).
- Vehicle signal definitions, electrical passivity, power and sensor tests.
- Exact units, wiring, bitrate, power and recovery steps before any physical
  test, each with the owner's go-ahead.

Future evidence must separately prove: angle calibration and quality;
receive-only behavior through power, reset and fault states; bus loading and
input protection; power and heat limits; and that failures stay independent.
No physical measurement was made for this document.

## Sources

Read 2026-10-11. Vendor facts are from the sources; the received hardware's
behavior is unknown.

- S1: [Waveshare ESP32-S3-Touch-AMOLED-1.75 documentation](https://docs.waveshare.com/ESP32-S3-Touch-AMOLED-1.75): SKU table and QMI8658 six-axis sensor.
- S2: [Analog Devices AN-1057, inclination sensing](https://www.analog.com/en/resources/app-notes/an-1057.html): gravity method, calibration and acceleration limits.
- S3: The vehicle maker's official owner manual (instruments, compass and check-engine lamp pages). Named in the private original only. It describes the gauges, not CAN payloads.
- S4: [Espressif ESP32-S3 TWAI documentation](https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-reference/peripherals/twai.html): listen-only mode receives without sending dominant ACK or error bits.
- S5: [Espressif ESP32-S3 schematic checklist](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32s3/schematic-checklist.html): 3.3 V supply, at least 500 mA.
- S6: [ADI ADM3055E/ADM3057E datasheet Rev D](https://www.analog.com/media/en/technical-documentation/data-sheets/adm3055e-adm3057e.pdf): electrical table, pins, receive-only truth table, isolation and layout.
- S7: [Nexperia PESD2CANFD24V-T](https://www.nexperia.com/product/PESD2CANFD24V-T): 24 V stand-off, 33 V clamp at 1 A, CAN line protection.
- S8: [Elm Electronics ELM327DSL datasheet](https://elmelectronics.com/wp-content/uploads/2020/05/ELM327DSL.pdf), Figure 9: generic J1962 pin map, used only for connector conventions.
- S9: [Mean Well GST25B datasheet](https://www.meanwell.com/Upload/PDF/GST25B/GST25B-SPEC.PDF): 5 V model, Class II, current, power, tolerance, derating and protection.

The 2026-10-11 checks on the original: whitespace check, publication-safety scan
and all 14 relative links passed; an independent review found nothing to fix.
