# Q26 – TCP Arithmetic Calculator

The client sends an expression like `12 + 5` to the server. The server calculates the answer (`+ - * /`) and sends the result back. Division by zero and wrong input give an error message.

Compile `server.cpp` and `client.cpp` separately. Start the server first, then the client. Port 5004.

```
g++ server.cpp -o server
g++ client.cpp -o client
./server        # terminal 1
./client        # terminal 2  ->  Enter expression (e.g. 12 + 5): 12 + 5   ->  Result: 17
```

Each run handles one request, then the server stops.
