# Computer Networks Practical Assignments – C++

This archive contains question-number-wise folders for Q1–Q27 based on the supplied assignment images.

## Build requirements
- C++17 compiler (`g++`)
- Linux for POSIX socket practicals Q2, Q13, Q14, Q15, Q26 and Q27
- Wireshark for packet capture practicals Q18/Q23

Compile a standalone program:
`g++ -std=c++17 main.cpp -o program`

For socket programs, see each folder's README. They are Linux/POSIX socket examples and are not directly portable to Windows without Winsock adaptations.

## Socket assignment count
- Q2: TCP client/server Hello
- Q13: TCP bidirectional Hello
- Q14: TCP file transfer (text/audio/video)
- Q15: UDP file transfer (script/text/audio/video)
- Q26: TCP arithmetic calculator
- Q27: TCP trigonometry calculator

Thus there are **6 socket-programming question numbers: 5 TCP and 1 UDP**. The assignments are related, but Q2 and Q13 are intentionally separate because Q13 has both peers greeting each other.

## Duplicates retained
- Q12 and Q19: same FLSM question
- Q18 and Q23: same Wireshark packet-format question

They are kept in separate question folders as requested.

## Important learning notes
Several programs are teaching simulations rather than full network protocol implementations. The README in each folder states assumptions and limitations. In particular, the routing examples demonstrate algorithmic cores, the wireless examples demonstrate simplified baseband/channel behavior, and the ARQ simulations assume ideal delivery unless stated otherwise.
