# Q20 – Byte Count Framing

Each frame begins with a count field indicating the frame length. This simple character-level demonstration prints `payload length + 1` followed by the payload. In an actual protocol, the count field has a fixed binary width and must be large enough to represent the frame length. A corrupted count can cause loss of frame synchronization.
