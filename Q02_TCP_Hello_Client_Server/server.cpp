#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cstring>
#include <iostream>
#include <string>

int main() {
    int serverFd = socket(AF_INET, SOCK_STREAM, 0);
    if (serverFd < 0) { perror("socket"); return 1; }

    int opt = 1;
    setsockopt(serverFd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(serverFd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0 ||
        listen(serverFd, 5) < 0) {
        perror("bind/listen"); close(serverFd); return 1;
    }

    std::cout << "TCP server waiting on port 5000...\n";
    int clientFd = accept(serverFd, nullptr, nullptr);
    if (clientFd < 0) { perror("accept"); close(serverFd); return 1; }

    char buffer[1024]{};
    ssize_t n = recv(clientFd, buffer, sizeof(buffer) - 1, 0);
    if (n > 0) {
        buffer[n] = '\0';
        std::cout << "Client says: " << buffer << '\n';
        const std::string reply = "Hello Client!";
        send(clientFd, reply.c_str(), reply.size(), 0);
    }
    close(clientFd);
    close(serverFd);
    return 0;
}
