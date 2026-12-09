#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>

// Every UDP packet starts with this header, followed by the file data
struct Header {
    uint32_t seq;    // chunk number (0, 1, 2, ...)
    uint32_t total;  // how many chunks the whole file has
};

int main() {
    // Create a UDP socket and bind it to port 5003
    int fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd < 0) {
        perror("socket");
        return 1;
    }
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5003);
    addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(fd, (sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("bind");
        return 1;
    }
    std::cout << "UDP receiver waiting on 5003...\n";

    sockaddr_in sender{};
    socklen_t senderLen = sizeof(sender);
    char packet[1200];
    uint32_t expected = 0;  // the next chunk we want
    uint32_t total = 0;
    std::ofstream out;

    while (true) {
        ssize_t n = recvfrom(fd, packet, sizeof(packet), 0, (sockaddr*)&sender, &senderLen);
        if (n < (ssize_t)sizeof(Header)) continue;

        Header h;
        memcpy(&h, packet, sizeof(h));
        uint32_t seq = ntohl(h.seq);
        total = ntohl(h.total);

        if (seq == 0 && !out.is_open()) out.open("udp_received_file", std::ios::binary);

        // Only accept the chunk we are waiting for (ignores duplicates)
        if (seq == expected && out) {
            out.write(packet + sizeof(Header), n - sizeof(Header));
            expected++;
        }

        // Reply with the number of the next chunk we expect
        uint32_t ack = htonl(expected);
        sendto(fd, &ack, sizeof(ack), 0, (sockaddr*)&sender, senderLen);

        if (total > 0 && expected == total) break;
    }

    if (out) out.close();
    std::cout << "Received " << expected << " chunks into udp_received_file\n";
    close(fd);
}
