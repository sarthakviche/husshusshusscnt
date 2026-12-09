# Q15 – UDP File Transfer

Compile `server.cpp` and `client.cpp`. Start server, then run:
`./client script.sh`, `./client note.txt`, `./client song.mp3`, or `./client movie.mp4`.

This educational protocol uses numbered datagrams, total-chunk count, and a final ACK. It retransmits each chunk until acknowledged (stop-and-wait). UDP itself does not guarantee delivery. The code is intended for small/medium lab files on a reliable LAN; for robust production transfer add timeouts, checksums, congestion control, duplicate handling and security. Port 5003.
