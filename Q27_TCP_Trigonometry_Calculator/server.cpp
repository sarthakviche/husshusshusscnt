#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cmath>
#include <iostream>
#include <sstream>
#include <string>

// Works out the answer for a request like "sin 30" (angle in degrees)
std::string calculate(const std::string& request) {
    std::istringstream in(request);
    std::string function;
    double degrees;
    if (!(in >> function >> degrees)) return "Error: use the format  function angle  (e.g. sin 30)";

    double radians = degrees * acos(-1.0) / 180;  // the math functions need radians

    double result;
    if (function == "sin") {
        result = sin(radians);
    } else if (function == "cos") {
        result = cos(radians);
    } else if (function == "tan") {
        if (fabs(cos(radians)) < 1e-9) return "Error: tan is undefined for this angle";
        result = tan(radians);
    } else {
        return "Error: function must be sin, cos or tan";
    }

    if (fabs(result) < 1e-12) result = 0;  // hide tiny rounding errors like sin(180)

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

    // 2. Bind it to port 5005 and start listening
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5005);
    addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(serverFd, (sockaddr*)&addr, sizeof(addr)) < 0 || listen(serverFd, 1) < 0) {
        perror("bind/listen");
        close(serverFd);
        return 1;
    }

    // 3. Wait for the client to connect
    std::cout << "Trigonometry server waiting on port 5005...\n";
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
