# Display Project Status, Assumptions, and Open Questions

Status date: 2026-12-01

Public repository: <https://github.com/Limited-Underground/Display>

The repository moved from `nbjelanovic/OpenGauge` to the Limited Underground
organization and was renamed `Display` without changing its immutable GitHub
repository identity, `main` history, pull requests, Actions history, or public
visibility. Git redirects the former URL to the current repository. Stable
`OpenGauge`, `opengauge`, and `OG-` engineering identifiers remain unchanged.
This administrative migration changes no hardware, V1 evidence, or readiness
claim.

## Current state (2026-12-01)

- The project is parked by the owner until gateway hardware is chosen; work that
  needs no hardware continues.
- The full Windows host matrix passes (see the [progress log](PROGRESS_LOG.md)).
- [Gateway hardware options](gateway/GATEWAY_HARDWARE_OPTIONS.md) compares the
  candidates. The owner decides. 2026-12-15: the schematic drawing confirms the
  recommended Waveshare board ships able to transmit (CAN chip S pin tied to
  isolated ground through a 0 Ω resistor); the document now lists the
  receive-only board change and its bench check.

## First vehicle decision proposal

[OG-0021b](testing/OG-0021b-VEHICLE-SIGNALS-HARDWARE-DECISION.md) proposes the
first vehicle and signal matrix (horizontal and vertical angle first), a
receive-only isolated gateway, a stationary external-power profile and a power
budget. RPM, speed, compass and check-engine status stay requested but
unavailable until lawful signal definitions exist. Owner acceptance and all
physical tests are still open.

## Evidence reconciliation

[OG-0021a](testing/OG-0021a-EVIDENCE-RECONCILIATION-2026-09-23.md) maps the five Display outcomes to existing host components, bounded historical physical evidence and missing target/vehicle gates. This evidence reconciliation is owner-accepted. Completed host work is not reopened; no new hardware, support or V1 completion claim is added.

## Conceptual goals

- Separate ESP32 CAN/J1939 gateway and round touchscreen gauge nodes
- Normalized, validated telemetry delivered over ESP-NOW
- Configurable gauges, warnings, local persistence, and stale-data behavior
- Optional GPS, APU/auxiliary, MeshTrail event, and recoverable OTA modules

The product role map now treats the compact 1.75-inch round touch display and a
larger touchscreen as alternative gauge endpoints over the same display-neutral
contracts. The round unit can provide a full compact gauge experience; the
larger display may show more simultaneous widgets and richer navigation but is
not required. Both remain candidate shapes pending separate physical
readability, touch, timing, memory, power, heat, recovery, and independent-
failure acceptance. The vehicle gateway remains a separate required role, while
GNSS, extra displays, MeshTrail bridging, and auxiliary functions are optional.

The owner now reports both round-display candidates on hand. Arrival evidence
shows a package label naming the public `ESP32-S3-Touch-AMOLED-1.75-B` model with
case, an underside case label naming `ESP32-S3 Touch AMOLED 1.75` and printing
a component map, one unit rendering powered-demo screens, and a privacy-safe
Windows Port-class `303A:1001` interface count changing from two to one when one
unit was disconnected. The visible labels do not establish SKU `31262`, board
revision, or a package-to-unit association. Printed component names and the
demo's displayed `Waveshare` manufacturer and `ESP-Brookesia` UI-framework
fields do not prove hardware function, firmware version, source, or
authenticity. A later bounded read-only pass on one still-unassociated unit used
esptool 5.3.1 without its RAM stub: ESP32-S3, 16 MB flash, disabled Secure Boot
and flash encryption. Secure Download Mode was not explicitly captured and
remains unknown in the public record.
The sole privacy-safe USB interface returned after both metadata resets and a
full 16 MiB read through the ESP ROM loader using `--no-stub`; the capture was
hashed and retained privately outside Git. A failed default-stub attempt
retained no partial file. The operator later assigned the active battery-free
USB candidate public-safe ID `OG-DISP-001`, confirmed its powered demo, and
passed cold BOOT recovery. A non-erasing/force-free write of the exact
hash-pinned official HelloWorld combined image verified and visibly rendered
`Hello World`; the exact hash-pinned official factory image then verified and
returned to a visually good demo. Labeled `OG-DISP-002` remained disconnected
and untouched. Touch and other peripherals, resources/timing/stability,
power/heat, paired independence, Display firmware, and compatibility remain
unvalidated. Both displays therefore remain candidate-only. See the
[arrival observation](../tests/hardware/OG-012A-ARRIVAL-2026-08-14.md) and
[Phase-B](../tests/hardware/OG-012A-PHASE-B-2026-08-14.md) and
[Phase-C evidence](../tests/hardware/OG-012A-PHASE-C-2026-08-14.md).

Host tests cover the critical-alert interface in Display and in the
[Trail repository for MeshTrail](https://github.com/Limited-Underground/Trail).
Two role-reversed Heltec/SenseCAP cycles carried 2/2 exact normative `OGA0`
frames and 2/2 correlated `OGK0` responses with no loss, duplicates or errors.
Display's production code checked peer authorization, session binding, replay
and correlation for each ACK, then completed the matching reconstructed
in-flight outbox entry. The host supplied trust and reconstructed state for
these tests. A persistent on-device pipeline remains unverified. A passive Classical CAN receiver interface and
bounded 16-frame fake, the Classical J1939 identifier parser, a
fixed-capacity decoder registry with one EEC1 engine-speed fixture, normalized
signal model, fixed-capacity thread-safe telemetry cache, a fixed 16-rule alarm
engine, bounded full-state cache evaluator, allowlisted alarm-to-critical-alert
exporter, an opaque
encrypted-unicast ESP-NOW transport contract/fake, an explicit 96-byte
telemetry packet codec, a bounded per-gauge publication scheduler, a
cache-cursor-to-radio publisher, bounded CAN-to-radio gateway loop, bounded
gauge receiver/latest-state store, fail-visible eight-widget view model,
fixed-capacity round render-plan compiler and four-series trend buffer,
fixed-memory typed diagnostics core, versioned recoverable two-slot gauge
layout store, transport-neutral GPS fix/quality/age tracker, OTA
trial-confirmation/rollback guard, opaque-handle peer authorization registry
plus its canonical boot-only checkpoint,
authenticated-metadata/replay/outbox critical-alert ACK ingress, its
authorization-epoch-bound replay checkpoint with a recoverable two-slot host
store, and bounded negative-ACK policy now have deterministic host tests.
Physical vehicle acquisition,
normalization from captured/real signals,
on-device performance, authenticated target transport, keys, displays, and
hardware remain unvalidated.

## Decisions captured

- `OpenGauge` remains the stable engineering name. The locked
  working customer hierarchy is **Limited Underground** as parent, **Limited
  Underground Display** as the vehicle firmware/software family, and **Limited
  Underground Display Premium Bundle** only for a fully tested exact hardware
  and software combination. **Display Gateway** is a component unless sold and
  supported separately. The shared customer tool is **Limited Underground
  Firmware Loader**; it remains a Preview with inspection-only wording until
  physical flashing and recovery are verified. All public names are
  provisional pending clearance, no registered-mark symbol is authorized, and
  technical identifiers remain unchanged. See [the canonical naming
  decision](PRODUCT_NAMING.md).
- Gateway and displays are separate roles with independent failure boundaries.
- The initial CAN path is passive/listen-only. Its v0 host interface contains no transmit operation and carries canonical Classical frames, capture time, bus state, and overflow metadata. Eight fake-receiver groups cover lifecycle, policy/filtering, malformed frames, FIFO/clock behavior, overflow, bus-off, hardware failure, restart, and EEC1 receive-to-cache integration. This is not evidence of an electrically passive production adapter.
- Raw J1939 frames are not the default gauge-network payload; the gateway publishes normalized selected signals.
- Hardware adapters are isolated from parsing, decoding, caching, alarms, UI, and protocols.
- J1939 unavailable/error/stale states remain explicit and cannot become plausible numeric readings.
- The v0 J1939 parser is explicitly bounded to 29-bit Classical J1939: standard frames, out-of-range identifiers, and the J1939-22 extended data page fail closed.
- The v0 decoder registry rejects duplicate, over-capacity, noncanonical PDU1, unknown, and malformed dispatch. Its single EEC1/SPN 190 fixture preserves reserved/error/unavailable encodings as nonnumeric quality states and still requires licensed-standard and captured-frame reconciliation.
- The v0 normalized signal model uses fixed-capacity namespaced IDs, integer canonical units, explicit quality, protocol-specific provenance, and an exact `age >= threshold` stale boundary.
- The v0 cache holds 16 latest states, rejects invalid/older/conflicting/full writes, serializes concurrent access, materializes stale transitions for polling subscribers, and invalidates cursors on clear. It is not history, persistence, or a firmware-performance claim.
- The v0 ESP-NOW boundary is opaque, unicast, fixed-capacity, nonblocking, and encrypted-by-default. Radio-delivery completion is explicitly not an application acknowledgement. The fake models channel/security agreement, loss, receiver rejection, and queue backpressure without claiming an ESP-IDF or RF result.
- The v0 telemetry packet is an explicit fixed 96-byte little-endian batch with a four-signal registry, three entries per packet, gateway/session/sequence identity, source age, canonical unused bytes, and CRC corruption detection. The receiver detects gaps, duplicates and out-of-order packets. It adds local elapsed time to source age without comparing unsynchronized clocks. Exact stale boundaries strip numeric display values. The 10 Hz/eight-peer payload estimate is 7,680 bytes/s before radio overhead and is not physical rate evidence.
- The v0 cooperative publisher holds at most eight gauge peers, eight subscriptions each, and sixteen latest signals. It prioritizes first/quality transitions, then deadband changes, then periodic refresh; derives stale state at prepare time; batches three; and enforces a 50 ms minimum peer packet interval (20 packets/s, 1,920 payload bytes/s per peer). Local queue rejection retains the sequence/state for retry; local acceptance advances the peer even if later radio delivery is lost, which receiver gap tests cover. ESP-IDF task/queue integration and physical rate evidence remain.
- The gateway publisher composition polls cache cursors into registered scheduler state, skips/counts unregistered IDs, resets source/publication baselines on cache epoch change without resetting peer sequence, encodes one packet, and commits one local transport enqueue result. Seven host groups cover full/incremental sync, clear/reload, same-sequence local retry, paced initial sync, stale without repoll, accepted radio loss producing a receiver gap, and actual EEC1 `engine.speed` decode through cache to wire code 1. Firmware task ownership and on-device timing remain.
- The gateway telemetry loop composes at most 16 CAN receives, eight decoded signals/frame, cache writes plus one poll, one enqueue attempt for each of eight peers, and one transport service call per cooperative cycle. Nine host groups cover rollback/restart, bounded fairness, bad/unsupported traffic, real EEC1-to-fake-radio delivery, unavailable/stale no-value behavior, bus-off, retry, and overflow diagnostics. ESP-IDF task/ISR ownership, timing, and physical adapters remain.
- After a gateway reboot, the running receiver rejects packets from the new boot until a trusted adapter confirms the change. Only host tests and the preview currently supply that confirmation. See [gateway restart handling](wireless/GAUGE_TELEMETRY_RECEIVER_V0.md#gateway-restarts) and [adapter issue #16](https://github.com/Limited-Underground/Display/issues/16).
- The gauge receiver admits only one configured peer with encrypted metadata, expected channel, and encoded gateway ID; drains at most four datagrams; rejects malformed/unauthorized input without store mutation; tracks duplicate/out-of-order/gap/session sequence state; and stores 16 latest signals with gateway source age plus receiver-local elapsed time. Eight host groups cover trust metadata, fake delivery, exact stale/no-value reads, malformed input, sequence gaps, session clear, drain budget, and freshness errors. ESP-IDF RF/key binding remains.
- The display-neutral gauge view model validates at most eight registered-signal widgets and atomically projects expected type/unit, session/sequence/age, and distinct valid, suspect, missing, stale, unavailable, error, out-of-range, or unknown state. Values survive only valid/suspect state, and all nonvalid state is fail-visible. Seven host groups cover configuration/lifecycle, missing metadata, value/attention behavior, exact staleness, invalid-quality metadata, shared signals, and atomic output preservation on capacity/receiver failure. Rendering, touch, persistence, localization, and physical display performance remain.
- A single-owner gauge dashboard loop now composes the exact selected `OGL0` layout, the bounded telemetry receiver, and its identity-matched view model into one fixed-capacity renderer-neutral frame. Twelve groups plus 100 focused repeats cover safe/newest/degraded/fail-closed layout selection, eight-widget order and metadata, encrypted decode-to-numeric/needle/bar flow, exact stale/no-value behavior, typed rejected traffic, repeated and mixed receiver timestamp errors, caller-time rollback without receiver/transport/view/frame mutation, atomic refresh failure, session clearing, and persisted-layout reload. Rendering, input, ESP-IDF scheduling, concrete-adapter allocation, target storage, RF, and physical display evidence remain.
- A nonblocking renderer boundary and single-owner runtime now connect that dashboard to one renderer without an unbounded frame queue. Each accepted monotonic cycle services the dashboard once, retains or replaces one newest complete pending frame, attempts at most one offer, and services the renderer once. Busy and hard offer failure retain pending work; renderer service failure preserves its in-flight and prior front frames while dashboard aging continues. Primary failure follows execution order while exact nested results remain visible, and caller-clock rollback mutates no downstream state. Eleven groups plus 100 focused repeats cover lifecycle/rollback, semantic comparison, exact order, equivalent and nonunique sequences, backpressure/coalescing, offer/service failure retention, exact stale/no-value under rejected traffic, and pending ownership. Saturation is implemented but was not forced to maximum in tests. Pixels, text/localization, accessibility, input, ESP-IDF scheduling/drivers, concrete target allocation, and physical display performance remain unproved.
- A fixed-capacity round render-plan compiler now maps one complete dashboard frame into at most 25 deterministic primitives for a half-open 466 by 466 logical circular profile. One through eight numeric, needle, or bar widgets receive panel, label, and valid measurement or no-value state geometry; only `valid` carries a measurement, while suspect and every nonvalid state becomes an attention badge. Status fails closed until a Boolean signal is registered. Capacity, malformed input, and geometry failures preserve the caller's prior complete plan; needle/bar normalization is safe across the full signed 64-bit range; publication sequence/time are diagnostics only and receiver-private metadata is excluded. Nine strict C++17 groups pass 100/100 focused repeats, and the complete 52-executable host matrix plus publication-safety scans pass; 53 names compile because one physical CLI is intentionally not executed. Pixel/framework/driver binding, localized and accessible presentation, target scheduling/performance, touch, and physical display evidence remain unproved.
- The display-neutral trend core holds four fixed 2-120-point rings with independent exact sampling intervals, oldest-first reads, coalescing and overwrite counters, and shared-signal support. Valid/suspect points keep values; every nonvalid state is a no-value gap. Eight host groups plus 100 repeat runs cover lifecycle/configuration, values/gaps, interval/ring order, shared signals, malformed/clock atomicity, read capacity, and clear. Renderer axes/decimation, RAM/timing/locking, persistence/privacy, and physical display acceptance remain.
- The typed diagnostics core stores 32 oldest-first fixed events with five-level filtering, monotonic time, reset-cause capture, overwrite accounting, atomic snapshots, and 16 saturating subsystem counters. It accepts no text, byte buffers, addresses, credentials, or identifiers. Eight host groups plus 100 repeat runs cover lifecycle, filtering/time, wrap/order/sequences, counter ownership/saturation, canonical records, snapshot/clear, restart, and fixed pointer-free payload. Adapter binding, concurrency/timing, formatting/persistence, and production redaction audit remain.
- The explicit 576-byte `OGL0` schema-v1 gauge layout record serializes one through eight validated widgets with generation/layout identity, brightness/theme, canonical zero padding, and CRC-32. A two-slot store writes only an empty/invalid or older slot and requires readback, byte equality, and decode before commit; boot selects the unique highest generation and visibly falls back on empty/corrupt/I/O/equal-generation conflict. Its store-owned update path compares canonical content at the active generation, skips unchanged writes, allocates highest-valid plus one for changes, and rejects conflict/I/O/exhaustion first. Thirteen host groups plus 100 repeat runs now also cover atomic canonical export of the selected layout and fail-closed conflict/I/O handling. A shared key/value boundary binds its exact slots; migration, target file/UI adapters, ESP-IDF binding, power-cut/endurance, and configuration authenticity remain.
- Reset now maps any uncertain slot-erase commit to `commit_uncertain` while still attempting both erases. The real key/value adapter covers failure on either of two commit positions with the erase applied and unapplied. Restart selects safe default only after observing both keys absent; otherwise the surviving generation remains selected with recovery required. Eleven adapter and thirteen cumulative core groups pass 100/100 repeats. A reset confirmation workflow, ESP-IDF binding, physical power cuts, and endurance remain.
- A semantic gauge-layout change coordinator now admits only one validated pending request, binds it to an exact nonzero ID, requires strictly newer successfully staged IDs during each start cycle, and accepts confirmation only before the exact monotonic deadline. Mismatched, replayed, cancelled, expired, and clock-regressed requests cannot write. The pending request is consumed before persistence, preventing ordinary failure or uncertain commit from replaying old approval. Ten groups plus 100 repeats prove lifecycle, validation, single-pending behavior, same-boot replay/exhaustion, exact confirmation/expiry, unchanged suppression, mismatch/cancel, clock rollback, ordinary failure, and applied-uncertainty restart reconciliation. Physical-presence proof, renderer/input ownership, cross-boot input flushing, target serialization, authenticated configuration, and hardware evidence remain.
- A display-neutral operator projection maps coherent layout-change coordinator state, one observed operation result, and local time into fixed semantic state/action fields. It exposes the opaque pending request token and remaining time only while confirmation is allowed, flags a rejected stale action without hiding the still-valid prompt, distinguishes applied from unchanged, normal retry from restart reconciliation, and expiry from clock fault, and rejects impossible state/result combinations. Eight groups plus 100 repeats cover stopped/ready/pending time, stage rejection, apply/unchanged, failure/uncertainty, confirm/cancel/service outcomes, and malformed evidence. Rendering, text/localization, diagnostics, concurrent target ownership, and physical input remain.
- A workflow facade now owns the coordinator and returns operation error, persistence evidence, projection error, and the projection derived from immediate post-operation status as one value. Eleven cumulative groups plus 100 repeats now also cover strict confirmed import and independent export/import transfer with destination-local generation allocation and unchanged suppression. It prevents caller-controlled observation/status re-pairing but owns no mutex/task and proves no target concurrency, renderer, input, source authority, diagnostics, or hardware behavior.
- An atomic running-layout activation facade now owns that workflow for the exact store bound to the renderer runtime. Store/running/renderer-in-flight preflight happens before confirmation can write. Successful changed or unchanged persistence reloads only its exact generation and atomically activates model/visible metadata; changed state invalidates the dashboard copy and discards only unoffered pending work, while an exact no-op preserves both. Commit uncertainty latches unknown-generation restart reconciliation and blocks mutation. A definite post-persist activation failure latches the exact generation for retry with zero confirmation or writes. Ten groups pass 100/100 focused repeats plus the complete 51-executable host matrix. Activation is timeless and performs no offer/service; an existing presented front can remain until a later new-generation presentation. Target serialization, source authority, input/physical presence, ESP-IDF storage, pixels, and physical behavior remain unproved.
- Exact-generation presentation completion is now composed after changed running-layout activation. The facade and renderer runtime latch the same generation, block every new layout mutation before token consumption or storage write, and expose `service_presentation` as the sole serialized route while pending. Only a one-shot runtime-tracked receipt for the exact generation completes the gate. Busy/offer/service and clock failures preserve coherent pending state; an exact receipt can still complete despite an unrelated dashboard or frame-observation error. Direct runtime service or stop, latch/generation divergence, and a tracked wrong-generation transition fail closed to restart-required reconstruction, while spurious untracked signals remain pending. Eleven focused groups pass 100/100 repeats, inherited renderer and activation suites pass, and the complete 51-executable host matrix plus publication-safety scans pass; the script compiles 52 names because one physical CLI is intentionally not executed. This is renderer-front evidence, not pixels, target scheduling, physical input, or hardware support.
- The workflow's explicit restore-default entrypoint validates and stages the compiled default through the same confirmation path, writes it as the next generation, restores it after restart, and suppresses an identical repeat. The cumulative ninth workflow group proves invalid defaults do not write and no slot erase occurs. Destructive storage reset remains a service/replacement primitive, not the first-release user restore behavior.
- The workflow now has a strict local `OGL0` import entrypoint. Exact codec errors are preserved before staging; a bounded summary exposes source generation/layout/theme/brightness/widget count without labels; and source generation is ignored when confirmation allocates local storage generation. Short or corrupt input neither consumes a request ID nor changes a live prompt, and successful staging performs no write. Ten cumulative groups pass 100/100 focused repeats plus the complete 51-executable host matrix. Source authorization/authenticity, file/UI binding, and physical target behavior remain.
- The store now has a canonical export boundary that reuses normal load selection and returns source/slot/recovery evidence with the exact 576-byte record. Empty or known-corrupt media can export a validated safe default or surviving valid slot; an unreadable peer slot, equal-generation conflict, invalid safe default, or bad output capacity changes no caller buffer. Thirteen cumulative groups pass 100/100 focused repeats plus the complete 51-executable host matrix. File/download binding, access/confidentiality policy, and physical target behavior remain.
- A cross-store composition now transfers one canonical source record only through export, preview, exact confirmation, destination-local save, restart, and re-export. Source generation 2 becomes destination generation 11 when local state was already 10; preview writes nothing and identical re-import is suppressed. Eleven cumulative workflow groups pass 100/100 focused repeats plus the complete 51-executable host matrix. File transport, source/destination authorization, and physical behavior remain.
- A versioned 32-bit layout-change diagnostic adapter preserves only coarse projected state, action, attention, confirmation-allowed, rejected-action, and mandatory-redaction flags. Request IDs, countdown, generations, layout content, labels, and counters are absent from its public diagnostic structure and wire word. It rejects reserved bits, unknown enums, incoherent flags, and malformed live projection details before recording into the fixed diagnostics ring. Eight groups plus 100 repeats cover exact words, prompt redaction, terminal categories, severity, filtering, invalid live state, malformed words, and diagnostics lifecycle. Target logging, persistent retention/export, and physical failure capture remain.
- The transport-neutral GPS latest-fix tracker validates no-fix/2D/3D/differential/RTK/estimated quality and explicit integer position/altitude/speed/heading/accuracy/UTC presence, tracks source session/sequence/gaps/wrap, combines bounded source age only with receiver-local elapsed time, and strips every position/time value at exact staleness. Eight host groups plus 100 repeat runs cover boundaries, partial/no-fix state, lifecycle, loss/order/restart, clock regression, and age overflow. Candidate topology/rate/privacy are documented; parser/transport/authentication and physical GNSS/antenna/accuracy/power remain.
- The OTA trial guard admits only separately verified newer exact-hardware inactive-slot candidates, requires full-image readback and persisted boot-selection evidence, accumulates target-specific health for a minimum stable interval strictly before an exact deadline, bounds trial boots, and accepts rollback completion only after observing the original version/slot. Eight host groups plus 100 repeat runs cover policy/candidate/write evidence, health/time, timeout, repeated boot, mismatch/rollback, and clocks. Signature/download/write/partition/boot adapters, persistent state, physical interruption/rollback/USB recovery, and fleet acceptance remain.
- The logical peer registry holds eight role-scoped entries and one exact local approval window; stores only opaque logical IDs, secure-key handles, and epochs; authorizes exact peer+handle+channel+permission; and supports revoke/forget/replacement/rotation with atomic snapshots. Its fixed 256-byte `OPA0` record preserves active/revoked peers and authorization epochs, refuses pending approvals, and imports atomically only into a clean boot registry. A 288-byte `OPS0` envelope and two-slot host store now add automatic generations, exact readback, prior-good recovery, visible degradation, conflict/exhaustion refusal, and uncertain-commit reconciliation. Ten store groups, the full 34-executable matrix, and 100 focused repeats pass. Discovery UI/local-presence proof, protected raw-key storage/crypto, coordinated `OPA0`/`OCR0` recovery, rate limits, ESP-NOW binding, rollback protection, and physical provisioning remain.
- The fixed 1280-byte `ORS0` system checkpoint now binds one exact `OPA0` authorization checkpoint and one exact `OCR0` ACK/outbox checkpoint to the same generation. Import restores authorization and outbox only in private candidates, constructs a temporary ACK ingress pointed at those candidates, and revalidates ACK epochs before any live owner changes. Six groups, the full 35-executable matrix, and 100 repeats pass. Recoverable `ORS0` storage, target binding, authenticated integrity, rollback authority, physical interruption, and on-device boot composition remain.
- A two-slot host store now owns normal `ORS0` generation allocation, preserves the newest good slot during replacement, requires exact readback/decode, recovers across eleven interrupted-write boundaries, reconciles full-write I/O failure at boot, exposes degraded reads, and refuses conflict/exhaustion. Eight groups, the full 36-executable matrix, and 100 repeats pass. ESP-IDF protected storage, authenticated integrity, rollback/reset authority, physical power cuts/wear, and on-device boot composition remain.
- The `ORS0` store now exposes caller-owned rollback boundaries: restore rejects a newest valid generation below a supplied trusted floor before any live import, and next-save allocation advances beyond both the supplied last-trusted generation and all valid slots. Ten focused groups, the unchanged 36-executable matrix, and 100 repeats pass. Selection and persistence of the trusted value require a separate target security design and remain unproved.
- The target recovery-adapter plan defines exact two-slot semantics, protected opaque-handle resolution, a separate trusted-generation source, boot and save ordering, reset/replacement coordination, and a physical interruption/endurance acceptance matrix. A backend-neutral key/value adapter now fixes exact `og_state` / `og_recovery` / `ors0_a|b` binding, 1280-byte values, explicit durable commit after write/erase, idempotent missing-key erase, and restart discovery after both applied and unapplied failed commits. Real boot/save composition proves normal restart, applied-uncertain trusted-floor catch-up, and unapplied-uncertain restoration of the prior trusted generation through this adapter. Thirteen groups, 100/100 focused repeats, and the complete 51-executable host matrix pass. The connected MeshCore radios still cannot validate a Display ESP-IDF storage path; no ESP-IDF backend, protected key store, trusted-generation source, physical interruption, or on-device result exists.
- `ORS0` import and two-slot restore now have an injected protected-key validation path. The registry is restored only in a private candidate, active logical peers are presented to the validator with opaque handles, revoked entries are skipped, and unavailable/wrong-purpose/backend failures identify the peer and leave authorization, outbox, and ACK ingress untouched. Eight system groups, eleven store groups, the unchanged 36-executable matrix, and 100 repeats of each focused suite pass. A concrete protected-key backend and on-device evidence remain absent.
- A typed host boot coordinator now composes provisioning state, trusted-generation state, read-only two-slot inspection, key-validating `ORS0` restore, and trusted-floor reconciliation. It distinguishes first boot, restored, degraded, safe-mode, and service-required outcomes; transport remains disabled until restore and any trusted-generation advance pass exact readback. Nine focused groups, the complete 37-executable host matrix, and 100 repeats pass. ESP-IDF task composition, real protected storage/trust, operator presentation, and on-device boot evidence remain absent.
- A host save coordinator now enforces verified persistence ordering: the newest valid local generation must exactly equal trusted state before a normal save; the next `ORS0` must pass store readback/decode before trust advances; and the trust update must pass exact readback before transport remains allowed. Local-ahead or commit-uncertain results require boot reconciliation, local-behind is rollback, and missing/storage/key export failures remain service-visible. Eight focused groups, the complete 38-executable matrix, and 100 repeats pass. Target durability and power-interruption behavior remain unproved.
- Boot recovery now refuses to treat unreadable peer storage as ordinary degradation. If one slot is unreadable, it may conceal a newer committed `ORS0` while trust still names the older visible generation; the visible state may import privately for diagnosis, but the coordinator returns service-required, never advances trust, and keeps transport disabled. Known empty or checksum-invalid peer state can still return operational degraded recovery. Ten boot groups, the complete 38-executable matrix, and 100 repeats pass.
- Known degraded media now has a bounded repair coordinator. It accepts only an operational `restored_degraded` boot result with matching active/trusted generation and current one-valid/one-known-empty-or-invalid slot evidence. It delegates verified save/trust ordering, then independently requires both slots valid at the new generation before reporting repaired. Healthy, unreadable, service-required, or stale evidence cannot write; uncertain commit or trust update requires reboot reconciliation. Five focused groups, the complete 39-executable matrix, and 100 repeats pass. Physical repair durability and operator service for unreadable media remain unproved.
- Boot, save, and repair results now feed a fixed-shape redacted operator-status boundary. The record retains coarse state/reason/action, slot health, observed/trusted generations, protected-key error class, transport permission, and repair attention while structurally excluding peer IDs and key handles. Unknown or inconsistent inputs fail closed. Seven focused groups, the complete 40-executable matrix, and 100 repeats pass locally. Target logging, display rendering, persistent audit retention, and physical service workflows remain unproved.
- The recovery status has a versioned diagnostics adapter. One 32-bit word carries operation, coarse state/reason/action, slot health, protected-key failure class, and transport/attention/repair/redaction flags into the existing ring. Generations and identity-bearing fields are omitted; bad magic/version/enums or incoherent flags are rejected before a record. Eight focused groups, the complete 51-executable matrix, and 100 repeats pass locally. Exact target logger, persistent retention/export, and physical failure capture remain unproved.
- A backend-neutral gauge-layout key/value adapter now binds the two exact 576-byte `OGL0` slots to `og_config` / `gauge_layout` / `ogl0_a|b`. It shares the blob-backend contract used by `ORS0` while keeping namespaces isolated, requires commit after write/present-key erase, treats missing erase as idempotent, and reports commit failure as distinct uncertainty. Restart suppresses a rewrite when inspection finds the new generation and performs one normal update when it does not. The store-owned update path also proves unchanged content causes no backend write or commit. Ten groups, 100/100 focused repeats, and the complete 51-executable host matrix pass. ESP-IDF binding, physical interruption, wear, migration, and configuration authenticity remain unproved.
- Public GitHub Actions validates the full Windows host matrix on `main` pushes and pull requests. The workflow uses Windows 2025, an explicitly located UCRT64 GCC toolchain, least-privilege read-only contents permission, concurrency cancellation, time bounds, and commit-pinned action dependencies; the current 52-executable matrix passes locally under the same host script.
- MeshTrail's [Windows host workflow](https://github.com/Limited-Underground/Trail/blob/main/.github/workflows/host-validation.yml)
  passed its 90-executable matrix in [run `31570072110`](https://github.com/Limited-Underground/Trail/actions/runs/31570072110)
  at commit `9463975`. This run covers MeshTrail platform and transport behavior
  only. Display still needs validation of input, rendering, power, entropy,
  time, storage, CAN, ESP-NOW, critical delivery and vehicle behavior.
  Protected target bindings, authenticated rollback, reset and migration,
  power interruption, wear and outbox durability also remain open.
- The v0 alarm engine holds 16 normalized-signal rules with inclusive above/below/outside-range comparison, exact hysteresis and assert/clear debounce, four severities, nonvalid clear/hold/assert policy, latching/acknowledgement, atomic bounded events, and periodic reminders. Ten host groups cover thresholds, signed-safe hysteresis, chatter, stale/unavailable no-value behavior, latch/ack paths, clock/type/unit rejection, capacity, diagnostics, and restart. Cache-task, display, critical-event, persistence, and reviewed vehicle-rule composition remain.
- The cache-to-alarm evaluator scans all 16 latest snapshots at each monotonic poll rather than only changed generations, so unchanged values advance debounce, exact cache staleness, and reminders. It preflights the whole poll, aggregates up to 16 events, skips unruled signals, and treats a cache epoch as a runtime-reset boundary without inventing clears. Seven host groups cover capacity/lifecycle, unchanged state, stale/reminder boundaries, reset/reassert, aggregation, incompatible input, cache failure, and clock regression. Target-task timing and event consumers remain.
- ESP-NOW and persistent formats use explicit versioned serialization, not raw C/C++ memory layouts.
- Optional GPS and APU behavior remains modular; control functions are outside the initial core.
- MeshTrail receives normalized critical events and never needs J1939 knowledge.
- The MeshTrail v0 critical-alert frame uses 64 bytes, canonical units and separate event and condition IDs. The CRC detects corruption. The transport must authenticate and authorize the sender.
- The alarm-to-critical-alert exporter maps 16 allowlisted rule IDs to only final assert/clear transitions, keeps stable condition and unique event IDs, derives monotonic age, converts six canonical units, and refuses local reminder/ack/latch events, nonvalid assertions, lifecycle conflicts, unsupported values, and codec failures without state/ID commit. Seven host groups cover mapping/capacity, codec round-trip, local-only events, quality/lifecycle, units, rollback, freshness, restart, and exhaustion. Reviewed mappings, persistent ID allocation, and physical authenticated transport remain.
- The eight-entry critical-alert outbox reserves emergency capacity and priority, validates retained `OGA0` event uniqueness, separates local queue rejection/acceptance from exact event+condition+lifecycle application ACK, and bounds abandoned prepare tokens, backoff, attempts, late ACK, lifetime, and terminal failure. Eight host groups plus 100 refined repeat runs cover malformed/capacity/order/priority, two-phase send, exact timers, retry/failure, late/mismatched ACK, and clocks. OG-018I completed accepted physical responses, OG-018J processed terminal stale rejections, OG-018K released rate-limit retries, and OG-018L enforced exact backoff/same-frame preparation before a second physical accepted ACK completed both role-reversed lifecycles. Persistent live target state and authenticated on-device MeshTrail delivery remain.
- OG-018M repeated both four-leg lifecycles with one Display host process already holding the in-flight event before the first send and retaining authorization/replay/outbox state through completion. Both finished with one acknowledgement/retry and zero queued/in-flight/terminal failures. Restart/power-loss durability and target binding remain.
- A canonical 640-byte `OOC0` outbox checkpoint now represents up to eight queued/in-flight exact frames with attempts and remaining lifetime/action time. Its nonzero `OCF0` compatibility fingerprint is derived from all four timers, maximum attempts, and emergency reserve, so callers cannot mislabel incompatible policy. Atomic boot-only live outbox import/export reconstructs queued retry readiness, in-flight ACK timeout, and maximum lifetime against a new monotonic origin; prepared sends, corrupt/incompatible records, nonempty runtime, and unrepresentable timers fail closed. Seven codec plus six integration groups, the full 29-executable matrix, and 100 focused repeats pass. Coordinated ACK/authorization generation, durable two-slot target storage, power-loss, authenticated integrity, and rollback resistance remain.
- A fixed 960-byte `OCR0` generation envelope now holds the exact 280-byte `OAI0` ACK replay/authorization checkpoint and exact 640-byte `OOC0` outbox checkpoint as one canonical unit. Four groups plus 100 repeats validate deterministic layout, nested identity/integrity, outer shape/version/padding/CRC, and atomic decode; the full matrix is now 30 executables. Serialized live dual export, preflighted atomic dual import, two-slot storage, power-loss, authenticated integrity, and rollback resistance remain.
- Serialized live `OCR0` coordination now exports both owners into one generation and decodes/preflights both exact boot imports on private component copies before committing either live state under exclusive ownership. Five groups plus 100 repeats cover same-generation restore, unchanged output on export failures, prepared-send refusal, policy and authorization-epoch mismatch, corruption, exact retry readiness, and retained replay rejection. The full matrix is 31 executables. Recoverable two-slot storage, target binding, physical power-loss, authenticated integrity, and rollback resistance remain.
- A two-slot host store now persists exact `OCR0` records without another wrapper, requires strictly increasing caller-owned generation, full write/readback/byte/decode verification, selects the newest unique valid generation, preserves one good slot across partial/corrupt writes, exposes degraded I/O, and restores through the preflighted dual-owner coordinator. Eight groups plus 100 repeats pass; the full matrix is 32 executables. ESP-IDF/NVS binding, generation allocation, physical power-cut/wear, authenticated integrity, protected authorization persistence, and rollback resistance remain.
- The recovery store now owns normal next-generation allocation: it starts at 1 when empty, advances from the greatest valid slot, rotates monotonically, refuses I/O/conflict baselines, and reports 64-bit exhaustion before export/write. Ten store groups plus 100 repeats pass in the unchanged 32-executable matrix. Factory-reset/replacement authority, ESP-IDF/NVS binding, physical power-cut/wear, authenticated integrity, protected authorization persistence, and rollback resistance remain.
- Storage write errors now return conservative uncertain-commit evidence with intended slot/generation. Sixteen interrupted-overwrite lengths spanning `OCR0` header, both nested records, tail, and CRC preserve the prior newest-good slot; a complete write followed by an I/O error reconciles as committed on boot. Twelve store groups plus 100 repeats pass in the 32-executable matrix. Physical power cuts and backend-specific commit semantics remain unproved.
- The mirrored 64-byte `OGK0` ACK codec carries accepted/rejected disposition and canonical reason, original lifecycle, consumer/producer/event/condition identity, consumer boot session/sequence, observed age, reserved zeros, and CRC. A fixed eight-consumer ingress requires adapter-authenticated metadata, exact logical peer/key-handle/channel/permission authorization, explicit consumer/boot-session binding, configured producer/age checks, a 32-sequence replay window, and exact outbox lifecycle correlation. Its canonical 280-byte checkpoint atomically restores bindings/replay only against the exact live authorization epoch, so rotation/revoke invalidates stale state. A 320-byte generation envelope and two-slot store now recover the newest unique valid checkpoint after one corrupt/interrupted slot and revalidate it through ingress before changing state. Only accepted/none is delivery success. Rate-limited/internal-error rejections release the retained event after normal backoff; unauthorized, stale, duplicate, conflict, malformed, and unsupported rejections terminate with typed correlation/reason/attempt evidence, and retryable responses terminate at the attempt limit. Codec, ingress, checkpoint, storage, and rejection policy total thirty-eight host groups; the storage, checkpoint, and ingress suites each repeat 100 times. OG-018I admitted accepted ACKs, OG-018J admitted stale terminal rejections, and OG-018K admitted retryable rate-limit rejections in both physical endpoint roles. The retryable result left one queued entry, zero acknowledgements/in-flight, and no terminal failure. Host metadata is not physical authentication; ESP-IDF/NVS binding, coordinated durable authorization/outbox persistence, secure rollback resistance, physical retry-to-accept, operator presentation, and authenticated on-device delivery remain.
- OTA is not accepted until rollback and physical recovery are designed and tested.
- Project software and documentation are published under Apache-2.0; external contributions follow `CONTRIBUTING.md`, and sensitive reports follow `SECURITY.md`.

## Candidate but unverified hardware

| Item | Current status | Required evidence |
| --- | --- | --- |
| 2 x Waveshare ESP32-S3-Touch-AMOLED-1.75-B candidates, procurement mapping SKU 31262 | Owner reports two on hand. Active battery-free USB candidate `OG-DISP-001` has bounded ESP32-S3, 16 MB flash, disabled Secure Boot/flash encryption, repeat USB re-enumeration, private exact-size backup evidence, passed cold BOOT recovery, visible official HelloWorld output, and verified official-factory rollback to a visually good demo. Labeled `OG-DISP-002` remained disconnected and untouched. No visible label establishes SKU 31262 or board revision; touch and other peripherals, resource/timing/stability, power/heat, paired independence, Display firmware, and compatibility remain untested | Preserve `OG-DISP-002`; complete vendor touch/PMIC/IMU/RTC/LVGL checks and measurements on `OG-DISP-001`, then test synthetic Display states, paired independence, and repeat recovery |
| Espressif ESP32-S3-DevKitC-1-N8R8 | Owner reports ordered as a bench mule; not received or tested | Exact revision, USB/serial recovery, synthetic telemetry and interface smoke test |
| Seeed Studio Wio Tracker L1 Pro MeshCore companion | Owner reports ordered; not received or tested. Shipping MeshCore/GNSS behavior and Display adapter are unverified | Preserve/record the shipping image, prove USB recovery, baseline MeshCore and GNSS no-fix/fix/reacquisition/rate/power, then test an authenticated normalized adapter without publishing identifiers or coordinates |
| Veepeak OBDCheck BLE, ASIN B073XKQQQW | Owner reports on hand; Display compatibility untested. Vendor documents Classic Bluetooth for Windows and no MS-CAN/SW-CAN | Follow the prepared allowlisted read-only discovery; exact variant/firmware, Windows serial path, vehicle/PID support, rates, and failure behavior; never assume J1939 or raw CAN |
| CAN/J1939 gateway interface | Not selected | MCU/board, TWAI/external controller, transceiver, protection, isolation, connector, power conditioning, environmental suitability |

No hardware is considered supported until repeatable test evidence is recorded.

## Assumptions to validate

- ESP-NOW can meet the required latency, update rate, peer count, and coexistence needs in a vehicle environment.
- The display candidate can render representative layouts within memory, frame-time, boot-time, and power budgets.
- Vehicle data needed by initial gauges is actually present and correctly documented for the target vehicle(s).
- An ESP32 plus suitable automotive interface/power/protection can be engineered safely; a development board alone is not an automotive installation.
- Normalized signal IDs and canonical units can serve J1939 now and other CAN sources later.

## Unresolved decisions

### Use case and hardware

- First target vehicle/engine, desired initial signals/alarms, available database/documentation, bus speed, connector, and electrical environment
- Exact display, gateway MCU, CAN controller/transceiver, isolation/protection, power supply, enclosure, temperature/vibration, and EMC strategy
- Number of gauges/peers, desired update rates, acceptable latency, and power-on behavior

### Data and wireless protocol

- Initial PGNs/SPNs, source-address behavior, transport protocol needs, proprietary PGNs, units, and freshness thresholds
- Signal-ID registry/versioning beyond four v0 entries, subscription negotiation, vehicle/layout-specific deadbands/rates, peer discovery/pairing, security, and Wi-Fi coexistence; batching and bounded local publication policy now have host evidence
- Alarm ownership between gateway and display, acknowledgement/latching behavior, and event history

### UI, persistence, and updates

- Graphics/UI framework, configuration format/workflow, touch gestures, theme/brightness, trends/history capacity, and safe interaction constraints
- OTA transport, signing/key custody, partition plan, rollback health criteria, recovery procedure, and fleet sequencing

### Optional integrations and governance

- GPS topology, APU protocol/control safety, MeshTrail physical event transport/key lifecycle/replay protection, cellular/SMS scope; the semantic v0 schema is host-tested
- Code of conduct, CI, release process, supported hardware/vehicle evidence, and safety/legal disclaimers; Apache-2.0 licensing, contribution guidance, and security reporting are established

## Next decision checkpoint

Bind the completed host gateway and alarm-cache loops to selected ESP-IDF tasks
and CAN/radio adapters
while recording the exact target vehicle/use case and reconciling the EEC1 fixture against
licensed/current J1939 data and legally obtained captured traffic. The
completed OG-004, OG-005, OG-006, OG-007, OG-008, OG-009, OG-010, OG-010B, OG-010C, OG-010D, OG-010E, OG-011A, OG-011B, OG-012B, OG-012C, OG-013A, OG-014, OG-014A, OG-015, OG-016A, OG-017, and completed OG-018-series evidence are inputs to
later layers rather than substitutes for physical CAN, on-device performance,
display, or transport validation. Incoming candidate boards follow
`hardware/INVENTORY.md` before any support claim.
