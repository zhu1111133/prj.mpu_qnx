# IPPC YAML Configuration

## Registry

Configuration of the global registry.

Do not modify.

## Ports

Port ID is based on a (truncated) hash of: registry, name and type name (or size for non-strict registry).

Changing any of these properties will cause that specific port to **not** be backwards compatible, without affecting the others.

Since the hash is truncated, there is a chance of collision. This case is checked when reading the configuration and prevents generation. This can be fixed by changing the new port name.

### Chunk size

Registries in strict mode (default), do not allow hard coded chunk sizes.

Proper types must be used.

### Chunk count

Chunk counts shall be calculated based on the following formula:

chunk_count = ceil(2 * N) * M + 1 where

N is the slowest receiver port cycle time divided by the sender cycle time

M is the number of times a sender sends per single cycle.

M is generally 1 for most components.

ceil() == round up function

Example: if a sender is sending every 10ms once and a receiver is only receiving every 100ms, that is 2 * ceil(100 / 10) + 1 which is 21 chunks.

In practice this means never use a chunk count below 3 in any use case.

Exception:

A chunk count can be 1 IF AND ONLY IF the sender and all receivers are on the same task or thread AND the sender is only sending a single time per cycle.

Same task or thread here means the same RTAOS task on the same core, or the same thread inside the same process!

This is still not recommended because running MTA on that port reliably will not be possible, so unless we really need to conserve memory always use the formula.

If necessary, higher chunk counts than the formula are acceptable in order to make MTA more reliable.

### Senders

Sender is used for documentation only, and must be a valid SW Component name.

### Receivers

Receivers are used to name the receiver in the code, and must be a valid SW Component name.

Senders and receivers can be anywhere in the system (any AUTOSAR Classic core, any FreeRTOS or any application on QNX).

Note: Multiple receivers on any core (including QNX) are supported, as long as each application is configured separately as a receiver.

Receivers can have a lower ASIL than the port data. In this case metadata_asil must be set, or it will be allocated at the same location as the port data.
