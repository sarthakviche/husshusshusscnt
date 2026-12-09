# Q14 – TCP File Transfer (text/audio/video)

Compile `server.cpp` and `client.cpp`. Start server, then run client with a filename argument:
`./client sample.txt` or `./client song.mp3` or `./client clip.mp4`.
Server writes the received bytes to `received_<filename>`. TCP is a byte stream; the same program transfers all file types. This lab implementation sends filename and file size as a simple header, then exact file bytes. Use only trusted filenames.
