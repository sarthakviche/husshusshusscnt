# Q6 – Selective Repeat ARQ

This ideal peer-to-peer simulation prints a timer per frame and an individual ACK per frame. It assumes no loss. In actual Selective Repeat, only missing/unacknowledged frames are retransmitted, and the receiver can buffer out-of-order frames. For m-bit sequence numbers, the sender/receiver window size must not exceed 2^(m-1).
