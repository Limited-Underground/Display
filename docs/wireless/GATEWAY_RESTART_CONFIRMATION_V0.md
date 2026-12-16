# Gateway Restart Confirmation v0 (proposal)

Status: **proposed 2026-12-15, not accepted.** No code, wire format or
hardware result exists for it yet. It answers
[issue #16](https://github.com/Limited-Underground/Display/issues/16): how the
trusted adapter can verify a gateway restart before it calls
`GaugeTelemetryReceiver::confirm_gateway_boot`.

## Problem

After a gateway reboot, a running gauge rejects the new boot's packets with
`unconfirmed_boot` until the adapter confirms the new boot
([receiver behavior](GAUGE_TELEMETRY_RECEIVER_V0.md#gateway-restarts)). Boot
IDs are unordered and the gateway keeps no persistent boot counter (owner
decision, 2026-12-14). So a packet that carries a new boot ID proves nothing on
its own: a recorded packet from an earlier boot looks the same. The adapter
needs a proof that is fresh, comes from the approved gateway and names the
gateway's current boot.

## Proposed mechanism: gauge challenge, gateway answer

Both messages travel only over the approved encrypted ESP-NOW unicast link to
the bound gateway ([transport](ESP_NOW_TRANSPORT_V0.md)). They use their own
magic so they can never be confused with `OGT0` telemetry.

1. **Trigger.** The receiver reports `unconfirmed_boot` for a packet from the
   bound gateway that arrived over that gateway's approved encrypted peer.
   Packets from any other radio identity are ignored.
2. **Challenge (gauge to gateway).** The adapter sends a restart challenge:
   gateway ID, the gauge's currently confirmed boot ID and a 16-byte nonce from
   the hardware random source. One challenge per gateway may be outstanding. It
   expires after a short window (proposed 2 s), and a new one may be sent no
   sooner than once per second, so a flood of new-boot packets costs at most one
   challenge per second.
3. **Answer (gateway to gauge).** The gateway echoes the gateway ID and nonce and
   adds its own current boot ID. The gateway draws its boot ID at start-up from
   its hardware random source (nonzero) and keeps it in RAM only.
4. **Check.** The adapter accepts the answer only if all hold:
   - it arrived over the same approved encrypted peer;
   - the nonce matches the outstanding challenge, which has not expired;
   - the gateway ID matches the bound gateway;
   - the boot ID is nonzero, differs from the confirmed one and is not in the
     retired list.
5. **Confirm.** In the same task that services the receiver, the adapter calls
   `confirm_gateway_boot(gateway, confirmed_boot, answered_boot)`. On success it
   adds the old boot ID to the retired list and clears the challenge. On any
   failure it clears the challenge and confirms nothing.

The **retired list** holds the last 8 confirmed boot IDs per gateway, in RAM
only. It is defense in depth: the fresh nonce is what stops replay. If a new
random boot ID collides with a retired one (about 8 in 2^32), confirmation is
refused and the gauge keeps showing the old readings as stale until the gateway
restarts again. That case is recorded as a diagnostic.

## Why this is enough

- The answer is protected by the pair's ESP-NOW encryption key, so only the
  approved gateway can produce it.
- The nonce is new for each challenge, so a recorded answer or telemetry packet
  from an earlier boot cannot pass.
- Delayed packets from the old boot still fail with `unconfirmed_boot` after
  confirmation, and they cannot refresh old readings (existing receiver tests).
- No wire change to `OGT0` and no persistent counter on the gateway.

## Options not recommended

| Option | Why not |
| --- | --- |
| Accept the first encrypted packet with a new boot ID | Encryption alone does not show the packet is fresh: a recorded frame from an earlier boot could be replayed. This is the gap the owner decision closes. |
| Application signature or MAC on every `OGT0` packet plus a signed boot announcement | Needs a wire change, a larger frame and key material in the application; more than this problem requires. |
| Persistent boot counter in the gateway | Ruled out by the owner decision (2026-12-14): boot IDs stay unordered. |

## Work once accepted

Host-only first, with deterministic tests (malformed, boundary, timeout and
replay cases):

1. A versioned codec for the two messages, with exact length, zero reserved
   bytes and CRC, and no raw structs on the wire.
2. A gauge-side `GatewayRestartConfirmer` with an injected clock, random source
   and transport: challenge, timeout, rate limit, retired list and the
   `confirm_gateway_boot` call.
3. A gateway-side responder that answers only over the approved peer.
4. The preview and dashboard tests switch from the simulated confirmation to
   the confirmer.

Hardware binding comes after the authenticated ESP-NOW peer work (OG-0023a):
pairing, encryption key provisioning and protected key storage. Those steps
need the owner's go-ahead. The real-restart checks listed in issue #16 are
then device evidence, kept separate from host results.

## Open questions for the owner

1. Accept the challenge and answer mechanism (recommended)?
2. Timings: 2 s challenge window, at most one challenge per second, 8 retired
   IDs per gateway.
