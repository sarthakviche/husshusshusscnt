# Q2 – TCP Client/Server Hello

**Aim:** Create a TCP client and server to send a Hello message.

Files: `server.cpp`, `client.cpp`.

Compile: `g++ server.cpp -o server` and `g++ client.cpp -o client`.
Run `./server` in terminal 1, then `./client` in terminal 2.
Both use TCP (`SOCK_STREAM`) on port 5000. Change `127.0.0.1` to the server's LAN IP for two machines.
