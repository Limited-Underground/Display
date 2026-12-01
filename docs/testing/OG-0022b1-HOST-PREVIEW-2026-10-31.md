# OG-0022b1 — Display host preview and V1 engineering review

October 31, 2026 (America/New_York). Host-only candidate; no device operation,
Live-source selection, commit, push, release or physical acceptance.

Restored to the repository on 2026-12-01. The work was finished on 2026-10-31 as a
patch that was never committed; the patch survived in a private backup and was
applied unchanged to `main`, apart from names (Trail is now MeshTrail) and the
removal of private workspace paths from this page.

## Outcome and identity

Display now has a runnable host pixel-preview candidate using its real
telemetry decoder, receiver, view model, persisted-layout dashboard, renderer
runtime and round render-plan compiler. Twelve generated replay states make
startup, invalid traffic, exact staleness, sensor faults, session changes and
recovery inspectable. Synthetic transport/storage remain explicit.

The owning [OG-0022b1 task](https://github.com/orgs/Limited-Underground/projects/6?pane=issue&itemId=289144637)
is a bounded host child of
[OG-0022b](https://github.com/orgs/Limited-Underground/projects/6?pane=issue&itemId=286132272).
Project #6 is the Display task authority. Neither task has an individual GitHub
assignee; the current owner request assigns this host work to this chat.
The parent target-composition task remains Todo. Its target/candidate dependency
OG-0021c and the source-recovery TD-0001 through TD-0005 gates remain open.

Baseline: public `Limited-Underground/Display` commit
`54e85db752fded1286e39ebcc85b6e0cd1119406`, tree
`f1f1d1f1bed75cdc47f787ee3bd5263f1fbaef89`. All 262 source files were independently
checked against the Git blob identities returned for that commit before edits.
The completed source ZIP SHA-256 is
`34a0fcbbe38f7faf74a6e59c2d5da8da18db1ff95b456396070f8b3d6a9c4207`.
This is an isolated ordinary-source snapshot without `.git`, not an active
checkout. Historical dirty C:/D:/Temp source and protected holdings were neither
entered nor changed. Public main is not assumed to include their unique work.

The original manifests, patch, build logs and preview output are kept in a
private archive outside this repository.

## Actual product and V1 boundary

Display is the vehicle-instrumentation product historically called OpenGauge,
with stable `opengauge`, `OG-` and wire identifiers. A separate listen-only
vehicle gateway supplies validated normalized telemetry to at least one gauge.
GNSS, additional gauges, MeshTrail critical-event bridging and auxiliary functions
are optional. MeshTrail Console is a distinct group/navigation product; its dual-LCD
prototype and UI are not Display source or a selected Display target.

The compact candidate is the owner-reported Waveshare
`ESP32-S3-Touch-AMOLED-1.75-B`, procurement SKU 31262. Current
[manufacturer documentation](https://docs.waveshare.com/ESP32-S3-Touch-AMOLED-1.75)
lists ESP32-S3R8, 512 KB SRAM, 8 MB PSRAM, 16 MB flash, 466 × 466 CO5300 QSPI AMOLED,
CST9217 I2C touch and AXP2101 power management. These specifications establish
capabilities to investigate, not compatibility of the owner's exact revision.
See [candidate/recovery evidence](../../hardware/WAVESHARE_31262_BRINGUP.md).

The public snapshot has no `firmware/targets` application, CMake target,
PlatformIO configuration or ESP-IDF display backend despite the README's planned
target layout. Exact board revision, gateway assembly, first supported vehicle,
accepted signal/alarms matrix and power design are not established by this
snapshot. OG-0021b's Done status preserves completed decision-preparation evidence;
it does not independently prove that every hardware choice was accepted.

| Capability | Implemented / current evidence | Remaining gate |
|---|---|---|
| OGT0 decode, authorized receiver, source age, session/sequence policy | Existing portable C++ and host tests; affected suite rerun | Authenticated target ESP-NOW adapter and RF behavior |
| Numeric/needle/bar and explicit quality states | Existing state/plan code; new SVG pixel backend and integrated host replay | Target pixels, fonts, physical readability and timings |
| Settings selection/restart | Existing OGL0 two-slot logic; replay saves/reloads theme and brightness metadata through fake storage | NVS/backend durability, interruption and safe-reset evidence |
| Touch/local settings UI | Vendor touch capability documented; no product input workflow implemented | Exact controller/revision, accepted interaction design and target binding |
| Brightness | Validated 1–100% persisted metadata | CO5300/driver mapping and measured brightness; preview does not alter physical brightness |
| Orientation | Fixed round 466 × 466 logical profile | No orientation field/rotation lifecycle in current layout schema |
| Power/sleep/wake | AXP2101 candidate capability; no Display power adapter | Receive policy while asleep, wake freshness, display-off/on initialization and power budget |
| Vehicle warnings and priority | Alarm components exist separately; preview visibly distinguishes data-quality/settings warnings | Accepted alarm overlay/arbitration and severity priority; do not infer it from `CHECK DATA` |
| Physical evidence | Historical OG-DISP-001 vendor HelloWorld, factory rollback and cold BOOT recovery only | Product firmware, touch, power/heat, timing, endurance and paired independence |

No product firmware was physically proven or advanced on hardware in this task.

## End-to-end state and ownership trace

| Before / owner | Trigger and implementation | Required result / evidence | Failure and recovery |
|---|---|---|---|
| Stopped dashboard/runtime | `GaugeRendererRuntime::start` → dashboard loads OGL0 → receiver/view → SVG renderer | Startup frame has no old measurements; empty slots show settings recovery | Failed renderer start rolls back; unreadable/conflicting settings fail closed |
| Gateway/cache producer | CAN receiver → identifier/decoder → normalized cache → publisher/scheduler | Validated selected signals; source age and quality retained | No physical vehicle/target binding here; raw CAN never enters MeshTrail |
| Gauge receiver | Explicitly serviced fake ESP-NOW delivery → `decode_telemetry_packet` → stream/store | Only accepted OGT0 packets advance session/sequence and data | Malformed/unauthorized/unencrypted traffic cannot overwrite accepted data or renew its deadline |
| View/dashboard | `service(now)` → one bounded receiver drain → atomic widget refresh → complete frame | Missing remains missing; age ≥ threshold removes numbers | No-data still ages state; new session clears absent old sensors; backward caller clock rejected |
| Renderer runtime | Observe newest frame → bounded offer → one renderer service | One copied in-flight frame; newest pending frame coalesces | Busy/failure must not block receiver aging; existing target front-frame caveat below |
| Host pixel backend | Validated frame → round plan → XML-escaped SVG → front string | Exact geometry, unit scaling, labels, no-value badges and recovery status | Invalid frame preserves prior output; clock rollback preserves queue/front; stop clears them |
| Restart/settings owner | Stop → two saved OGL0 slots → restart | Light theme/45% metadata reload; measurements start missing and require fresh packets | This is fake-storage behavior, not physical power-cut durability |

The preview uses a demonstration 1000 ms stale threshold. A good packet at
100 ms remains valid at 1099 ms and becomes stale at 1100 ms. A corrupted packet
at 200 ms does not change that deadline. The pipeline later recovers at 1200 ms,
shows error/suspect without a numeric value, clears absent sensors on gateway
session change, and recovers after receiver restart.

### Unresolved stale-front boundary

The existing renderer contract preserves an accepted in-flight frame and the
previous front frame on service failure. The dashboard can become stale while
those older pixels remain visible. The round plan does not carry per-widget
freshness deadlines, and the runtime has no independent target invalidation or
fault-overlay API. Therefore portable state tests alone do **not** prove that
stale numeric pixels can never look current on delayed/failing hardware.

The new host backend presents synchronously in each serviced cycle and has no
DMA or deferred target queue. Its replay proves the serviced path, not a stalled
target. Before target acceptance, specify and test expiry at actual presentation,
bounded backend progress, a conspicuous failure state, and a watchdog/recovery
policy. Hardware unable to update pixels may require an independent fault
indication or display-off policy. This task does not silently change the existing
renderer failure/ownership contract.

## Protocol compatibility

- Gauge telemetry uses the explicit 96-byte **OGT0 version 0** packet, at most
  three registered signals per packet: engine speed, coolant temperature,
  vehicle speed and electrical voltage. There is no Boolean signal, so status
  widgets deliberately fail closed. CRC is corruption detection, not identity.
- The optional MeshTrail bridge uses **OGA0/OGK0 version 0**, independently encoded
  64-byte critical alerts and acknowledgements. The Display and approved MeshTrail
  checkout normative CSVs match exactly after CRLF→LF normalization. Their raw
  hashes differ only because the working-copy line endings differ; the exact
  hashes are retained in `protocol-fixture-check.json`.
- Display's source contains no generic LUProtocol message consumer or protected
  Packet-v1 target adapter. The inspected MeshTrail `packet_codec.hpp` exposes its
  separate experimental position/probe framing. No code here turns OGT0 into
  that framing, admits arbitrary MeshTrail state, or establishes production Packet-v1
  compatibility. A supported named/versioned adapter contract is still required.
- Raw CAN, VIN, unrestricted text and vehicle control remain outside the MeshTrail
  integration. Host-supplied encrypted flags and trust do not prove production
  cryptographic authentication, replay-resistant session enrollment or key storage.

## Responsiveness, memory and reuse

Existing state is bounded to eight widgets, 25 round primitives and a bounded
receiver drain. The renderer runtime has one in-flight and one newest pending
frame; it coalesces instead of growing a queue. Calls must have one serialized
cooperative owner. ESP-IDF scheduling, driver callbacks, locking, DMA and target
allocation are still absent.

The existing gateway scheduler permits 50–60,000 ms peer packet intervals, with
a hard maximum of 20 packets/s per gauge. This is an application ceiling, not a
selected render refresh rate or measured RF budget. The preview services explicit
monotonic timestamps; its optional two-second replay playback is presentation
navigation and is not a device update-frequency claim.

GCC 16.1.0 Windows host ABI sizes: dashboard frame **872 B**, round plan **2040 B**,
renderer runtime **1872 B**, dashboard loop **1984 B**. These sizes overlap through
contained objects and must not be added as an MCU memory total. A 466 × 466 RGB565
framebuffer needs **434,312 B**, or **868,624 B** for two, before stacks, radio,
fonts, allocator and DMA requirements. The candidate's documented 512 KB internal
SRAM cannot justify a full double framebuffer. PSRAM placement, DMA-compatible
tiles/line buffers, partitions and peak measured target heap remain decisions.

SVG strings/streams and HTML run on the host only; they are not proposed as
firmware or an MCU framework. No touch, GPU or target graphics acceleration is
assumed. Shared state validation and geometry reuse the real round compiler;
scenario setup is shared by the CLI and tests. There was no need to merge Console
and Display UIs or refactor unchanged components. Labels are escaped, values use
exact signed integer milli-unit formatting, and unsupported future unit formatting
fails closed. Dense one-to-eight-widget layouts are host-renderable; physical
legibility and accessibility remain unaccepted.

## Validation and review

Existing `tools/Test-Host.ps1` now accepts an optional named-program filter and
rejects unknown names; its unfiltered route retains the original full-matrix and
publication-scan path and adds the two preview programs. A focused run returns
before unrelated publication checks. It does not silently label a partial run as
the full matrix.

Using existing `-std=c++17 -Wall -Wextra -Wpedantic -Werror -O2` flags:

- Receiver: 8 groups passed; dashboard: 12; round plan: 9; renderer runtime: 11.
- New SVG suite passed: 12 integrated replay states, invalid-frame atomicity,
  all seven nonvalid states, XML escaping, signed numeric boundaries, 24
  layout/theme combinations, bounded queue, copied ownership, clock rejection,
  stop/restart and recovery.
- Six named C++ programs compiled; five test programs executed. The preview CLI
  generated 12 SVGs plus a self-contained HTML replay. After the font/unit review,
  only the two changed preview programs were rebuilt and the new suite rerun.
- Generated controls passed the reproducible Node DOM/timer-surrogate test:
  startup, next/previous, stale slider selection, playback/pause, end/reset and
  hidden-document pause. This is not an interactive-browser pass.
- Actual current/stale SVGs were rasterized locally and visually inspected;
  measurements disappear and text warnings remain. Browser inspection was blocked
  because the browser policy permits HTTP(S), not the local `file:` URL. No
  localhost server, alternate browser surface or policy workaround was used.
- Primary-agent independent readback reviewed the completed code, original
  lifecycle contracts, generated output, source differences and owning task.
  No independent agent review was required or used.
- The source-only patch passes `git apply --check` against the untouched pinned
  baseline. All nine changed source files pass the existing content scanner;
  this is neither publication nor a full Git-tracked-content scan.

Reproduce from the isolated candidate directory in PowerShell:

```powershell
./tools/Test-Host.ps1 -TestName gauge_svg_preview_tests,display_host_preview,gauge_dashboard_loop_tests,gauge_renderer_runtime_tests,gauge_round_render_plan_tests,gauge_telemetry_receiver_tests
# Use the exact build directory printed above; do not reuse an old executable.
& '<printed-build-directory>/display_host_preview.exe' '<new-output-directory>'
node ./tests/host/gauge_preview_controls_tests.cjs '<new-output-directory>/index.html'
```

Open the generated HTML directly in a browser permitted to open local files.
The evidence copy is in `preview-final/index.html` beside this candidate's parent
directory. Static `current.png`, `stale.png`, startup, gateway-restart and
settings-recovered PNGs are in that output directory. The renderer does not
control physical brightness or claim that a replay is current device telemetry.

## Next three implementation milestones

1. **Recover/select the development baseline and exact candidate.** Finish the
   applicable TD-0001–TD-0005 custody/restore/Live-source gates, reconcile this
   host patch with unique historical work, and complete OG-0021c's exact display
   revision/recovery decision. Confirm the first vehicle/signals/gateway matrix.
2. **Compose the actual display target under OG-0022b.** Choose permitted vendor
   CO5300/CST9217/AXP2101 interfaces, build the target, bind the existing state and
   layouts, implement input/brightness/orientation/power lifecycle, and close the
   stale-front expiry/fault policy before any physical acceptance claim. Add
   focused delayed-renderer, wake, absent-sensor and restart regressions.
3. **Complete authenticated runtime/recovery, then prepare physical acceptance.**
   Bind OG-0023a/b peer/key/storage boot lifecycle and target diagnostics; measure
   memory/frame time in the target build. OG-0024a then needs separately authorized
   synthetic bench tests for pixels/touch, loss/reconnect, boot, power/heat and
   independent paired behavior. Vehicle connection and release remain later gates.

## Housekeeping

No historical worktree, dirty source or protected evidence was modified. The
original candidate files and preview output stay in the private archive.
No public website, V1 percentage, device support status or release claim changed.
