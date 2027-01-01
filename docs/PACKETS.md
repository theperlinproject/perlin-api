# Packet control in revision 16

Use the paired Perlin client and SDK. The host exposes game packet IDs and bodies before transport framing, compression and encryption. IDs and body layouts depend on edition, protocol version and direction. The SDK does not translate between them.

## Observe

Declare `packets` and implement `onPacket(const perlin::abi::EventPacket& packet)`. Read `packet.outgoing`, `packet.id` and `packet.body`. The event runs later on the plugin pump. Its return value cannot undo delivery. Events report original traffic, including originals that will be held or dropped. Packets over 64 KiB are skipped. The shared observation buffer allows 2,000 events or 8 MiB per pump.

## Hold and edit

Declare both `packets` and `control`. Use the following helper from a regular client tick. Supply the packet IDs for the connected version and an editor that understands its binary schema.

```cpp
#include <perlin/perlin.hpp>

template<class Edit>
bool process_packets(uint32_t incomingId, uint32_t outgoingId, Edit edit) {
    using namespace perlin::game;
    if (!capture_packets({incomingId}, {outgoingId}, 20))
        return false;
    for (unsigned i = 0; i < 64; ++i) {
        auto head = peek_packet();
        if (!head)
            return false;
        if (!head->token)
            return true;
        auto& packet = head->packet;
        if (edit(packet)) {
            if (!replace_packet(head->token, packet.id, packet.body))
                return false;
        } else if (!release_packet(head->token)) {
            return false;
        }
    }
    return true;
}
```

- Capture starts when the call succeeds. Renew before expiry. Each tick is 50 ms of steady time, including pauses. Another plugin claiming an overlapping direction and ID gets a failure. Old drop rules take priority, so remove overlapping rules first.
- Each plugin has one FIFO per connection. Use `head->ageUs` to defer the oldest packet by returning early. Check `pending` for queue depth and `overflow` for cumulative packets passed through because the queue was full or the body exceeded 1 MiB. Each queue holds at most 2,048 packets and 8 MiB of bodies.
- Peeking is repeatable. Only the current token can be resolved. Release preserves the original, replace keeps direction, and `discard_packet(token)` removes it. Resolution consumes the token before delivery, even if the transport fails. A successful Bedrock injection means submitted for dispatch, with no guarantee that a handler recognized the body.
- To drain, renew with empty lists and a positive duration, then release until empty. Calling `capture_packets({}, {}, 0)`, lease expiry or disconnect discards any remaining packets. A lease lasts at most 200 ticks. Do not hold time-sensitive traffic longer than the peer allows.
- Existing `perlin::net::send_packet` and `perlin::game::inject_packet` submit new packets directly. Like resolved packets, these skip plugin filters and observation to avoid loops. Normal codec and transport checks still apply.
- Bedrock hooks start in game. Java hooks operate on play traffic using native IDs after outgoing translation and before gameplay decoding. Connection setup, transport-only messages and replay capture are outside these hooks. A session can still disconnect on malformed bytes, wrong packet order or expired deadlines.

The generated C operations are PacketCapture (0x0F53), PacketPeek (0x0F54) and PacketResolve (0x0F55). See [wire types and operations](README.md#reference).
