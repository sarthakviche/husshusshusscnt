#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <iostream>
#include <sstream>
#include <string>

// Works out the answer for a request like "12 + 5"
std::string calculate(const std::string& request) {
    std::istringstream in(request);
    double a, b;
    char op;
    if (!(in >> a >> op >> b)) return "Error: use the format  number operator number";

    double result;
    if (op == '+') {
        result = a + b;
    } else if (op == '-') {
        result = a - b;
    } else if (op == '*') {
        result = a * b;
    } else if (op == '/') {
        if (b == 0) return "Error: division by zero";
        result = a / b;
    } else {
        return "Error: operator must be + - * /";
    }

    std::ostringstream out;
    out << result;
    return out.str();
}

int main() {
    // 1. Create a TCP socket
    int serverFd = socket(AF_INET, SOCK_STREAM, 0);
    if (serverFd < 0) {
        perror("socket");
        return 1;
    }
    int yes = 1;
    setsockopt(serverFd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));

    // 2. Bind it to port 5004 and start listening
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5004);
    addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(serverFd, (sockaddr*)&addr, sizeof(addr)) < 0 || listen(serverFd, 1) < 0) {
        perror("bind/listen");
        close(serverFd);
        return 1;
    }

    // 3. Wait for the client to connect
    std::cout << "Calculator server waiting on port 5004...\n";
    int clientFd = accept(serverFd, nullptr, nullptr);
    if (clientFd < 0) {
        perror("accept");
        return 1;
    }

    // 4. Read the request, calculate, and send the answer back
    char buffer[512] = {};
    int n = recv(clientFd, buffer, sizeof(buffer) - 1, 0);
    if (n > 0) {
        std::string request(buffer, n);
        std::string reply = calculate(request);
        std::cout << "Request: " << request << "  ->  Reply: " << reply << '\n';
        send(clientFd, reply.data(), reply.size(), 0);
    }

    close(clientFd);
    close(serverFd);
}
