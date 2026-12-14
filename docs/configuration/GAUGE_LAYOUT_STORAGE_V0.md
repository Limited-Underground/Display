# Gauge Layout Storage v0

Status: deterministic host-tested codec, recoverable two-slot composition, and
backend-neutral key/value binding, updated 2026-08-12. This is not an
ESP-IDF/NVS binding, flash-endurance result, filesystem, remote import format,
schema migration implementation, or physical power-interruption test.

## Layout record

The `OGL0` record is exactly 576 bytes and explicitly serialized little-endian.
It contains:

- schema version 1 and a fixed 32-byte header;
- nonzero 64-bit caller-owned generation and 32-bit layout ID;
- brightness from 1 through 100 and dark/light/high-contrast theme;
- one through eight validated gauge-widget configurations;
- fixed 64-byte widget slots with canonical zero padding;
- canonical zero unused slots and tail-reserved bytes;
- CRC-32 over the first 572 bytes.

Each widget preserves its stable ID, registered telemetry signal code, kind,
bounded ASCII label, stale threshold, and canonical raw scale. The same widget
validator used by the runtime view model is the codec authority. Duplicate
widget IDs, unsupported signal/kind combinations, invalid scale/status use,
noncanonical padding, malformed length, bad magic/version, and CRC corruption
fail before caller output changes.

CRC is accidental-corruption detection only. It is not authenticity,
authorization, encryption, rollback prevention, or safe remote import.

## Two-slot recovery

`GaugeLayoutStore` reads two fixed backend slots. Boot selection is:

1. choose the valid record with the highest generation;
2. if only one slot is valid, use it and request repair;
3. if neither is valid/available, use a separately validated compiled safe
   default and request repair;
4. if two different records claim the same generation, reject the ambiguity,
   use the safe default, and report `generation_conflict`.

An I/O failure is retained in the result even when a valid slot or safe default
provides a usable layout. Callers can therefore render a conservative layout
while keeping storage degradation visible.

Save validates and encodes the entire record, rejects generations that do not
strictly advance the highest valid stored generation, targets an invalid/empty
slot or the older valid slot, writes the full record, reads it back, compares
every byte, and decodes it again. A partial or corrupt write cannot displace the
other valid slot. No record is declared saved until verification completes.

The strategy alternates writes between slots after both exist. The
`save_next_if_changed` path treats the requested generation as
non-authoritative, compares canonical content at the active generation,
performs no write for an exact semantic match, and otherwise allocates
highest-valid plus one. It rejects unreadable/conflicted baselines and 64-bit
exhaustion before a write. The explicit-generation `save` path remains for
controlled import/tests. Neither path quantifies flash wear or guarantees
backend atomicity.

If a write succeeds but the verification read fails, the store inspects both
slots once using the normal boot selection. Only the intended slot with the
exact canonical record, including its generation, proves success. A fallback
cannot prove the save. If selection cannot confirm the write, the store
returns `commit_uncertain` without writing again. A successful initial read
with different bytes still reports `verification_failure`.

When the key/value adapter reports commit uncertainty, the store returns a
typed `commit_uncertain` result. The caller must restart or otherwise surrender
exclusive ownership before deciding whether to retry. On restart, normal slot
inspection selects an applied newer record; if it was not applied, the prior
generation remains active and a later update can allocate the same next
generation normally.

The target-shaped [key/value adapter](GAUGE_LAYOUT_KV_TARGET_ADAPTER_V0.md)
binds the slots to exact 576-byte `og_config` / `gauge_layout` / `ogl0_a|b`
blobs and requires explicit backend commit after write or present-key erase.
It reports a failed commit as uncertain and leaves it for normal two-slot
selection after restart. This
closes the common byte-binding boundary, not ESP-IDF or physical durability.

## Reset

Reset attempts erase on both slots even when the first operation fails. If
either erase reports `commit_uncertain`, the store returns typed uncertainty in
preference to ordinary storage failure. The caller must restart and inspect
both slots before deciding whether reset applied; it must not blindly retry.

Target-shaped host evidence covers failed commit on the first and second erase,
both applied and unapplied. Applied uncertainty selects safe default only after
restart observes both keys absent. Unapplied uncertainty selects the surviving
prior slot with recovery required.

This is storage behavior only. Reset still requires a separate local
confirmation workflow, clear operator presentation, and physical interruption/
endurance testing on the selected target backend.

Normal “restore default layout” does not use this reset primitive. It stages the
validated compiled default through the regular confirmed save path, persists a
new generation only when content changed, and retains two-slot recovery.

## Canonical export

`GaugeLayoutStore::export_current` reuses the exact `load` selection and returns
its source, both slot states, and recovery flag alongside one exact canonical
record. Known empty/corrupt media may export the separately validated safe
default. One surviving valid slot may be exported with recovery required when
the peer is known empty/invalid.

Export fails without changing caller output for invalid arguments, invalid safe
default, equal-generation conflict, or any unreadable slot. A valid older slot
beside an unreadable peer is not enough because the peer could hide a newer
committed generation. The boundary writes no file and provides no access,
confidentiality, or authenticity policy.

## Host evidence

`tests/host/gauge_layout_tests.cpp` covers thirteen groups:

1. explicit wire offsets plus signed-range and two-widget round trip;
2. layout/range/duplicate validation and output arguments;
3. bad magic/version, corruption, noncanonical unused slots, and atomic decode;
4. empty storage and safe-default validation;
5. slot rotation, strict generations, newest selection, and write counts;
6. equal-generation conflict fallback;
7. interrupted partial write preserving the last good slot;
8. corrupt post-write verification preserving the other good slot;
9. explicit read/erase failure and partial-reset behavior.
10. store-owned generation 1/2 allocation and unchanged-write suppression;
11. invalid input, equal-generation conflict, and generation exhaustion before
    write; and
12. read/write failures remaining explicit in the automatic update path.
13. atomic canonical export of safe default/surviving valid state plus
    fail-closed argument, invalid-default, conflict, and I/O behavior.

The suite also repeated 100 times with zero failures.

The strict [local import boundary](GAUGE_LAYOUT_IMPORT_V0.md) reuses this exact
decoder before staging any change. Source generation never controls local
allocation, and no imported content is persisted before local confirmation.

## Remaining persistence gates

- implement and host-test version migration before introducing schema 2;
- bind canonical export to an access-controlled file/download adapter; define
  reset service confirmation and target UI recovery workflows;
- bind the key/value backend to the exact board storage API with task ownership,
  synchronization, size/alignment, erase-block, and commit semantics;
- measure normal-save wear, unchanged-save suppression, rapid user edits,
  brownout at each write phase, corrupt sectors, full storage, and recovery;
- authorize and authenticate any nonlocal configuration source.
