# Socket Programming Master Template

## TCP server sequence
`socket() -> bind() -> listen() -> accept() -> recv()/send() -> close()`

## TCP client sequence
`socket() -> connect() -> send()/recv() -> close()`

## UDP server sequence
`socket(AF_INET, SOCK_DGRAM, 0) -> bind() -> recvfrom()/sendto() -> close()`

## UDP client sequence
`socket(AF_INET, SOCK_DGRAM, 0) -> sendto()/recvfrom() -> close()`

## Important differences
| TCP | UDP |
|---|---|
| `SOCK_STREAM` | `SOCK_DGRAM` |
| Connection-oriented | Connectionless |
| `listen`, `accept`, `connect` | No listen/accept; normally no connect needed |
| Byte stream | Datagram messages |
| Reliable, ordered byte stream | Delivery/order not guaranteed |

## File transfer checklist
- Open files in binary mode (`std::ios::binary`).
- Use a loop; a file may exceed one buffer.
- TCP `send` and `recv` may process fewer bytes than requested; loop until all bytes are handled.
- TCP needs an agreed end-of-file or length convention.
- UDP needs sequence numbers, acknowledgements, retransmission and integrity checks for reliability.
