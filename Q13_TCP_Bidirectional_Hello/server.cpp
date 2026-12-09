#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <iostream>
#include <string>

int main() {
    // 1. Create a TCP socket
    int serverFd = socket(AF_INET, SOCK_STREAM, 0);
    if (serverFd < 0) {
        perror("socket");
        return 1;
    }
    int yes = 1;
    setsockopt(serverFd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));

    // 2. Bind it to port 5001 and start listening
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5001);
    addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(serverFd, (sockaddr*)&addr, sizeof(addr)) < 0 || listen(serverFd, 1) < 0) {
        perror("bind/listen");
        close(serverFd);
        return 1;
    }

    // 3. Wait for the client to connect
    std::cout << "Waiting on 5001...\n";
    int clientFd = accept(serverFd, nullptr, nullptr);
    if (clientFd < 0) {
        perror("accept");
        return 1;
    }

    // 4. Send a hello first, then read the client's hello
    std::string hello = "Hello from server";
    send(clientFd, hello.data(), hello.size(), 0);

    char buffer[512] = {};
    int n = recv(clientFd, buffer, sizeof(buffer) - 1, 0);
    if (n > 0) std::cout << "Client: " << std::string(buffer, n) << '\n';

    close(clientFd);
    close(serverFd);
}
