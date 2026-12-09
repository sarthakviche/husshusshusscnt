# Q27 – TCP Trigonometry Calculator

The client sends a function and an angle in degrees, like `sin 30`. The server calculates `sin`, `cos` or `tan` and sends the result back. An unknown function, wrong input, or `tan 90` gives an error message.

Compile `server.cpp` and `client.cpp` separately. Start the server first, then the client. Port 5005.

```
g++ server.cpp -o server
g++ client.cpp -o client
./server        # terminal 1
./client        # terminal 2  ->  Enter function and angle in degrees (e.g. sin 30): sin 30   ->  Result: 0.5
```

Each run handles one request, then the server stops.
