# Q18 – Analyse Ethernet, IP, TCP and UDP packets

Capture a wired-network packet in Wireshark, select the packet, and use **Copy → ... as Hex Stream** or copy bytes in spaced hex-pair form. Paste the bytes into this program. It parses Ethernet II MAC addresses and EtherType, then IPv4 addresses, protocol number, and TCP/UDP ports when the captured bytes contain those headers.

This is a teaching parser for Ethernet II + unfragmented IPv4 with basic header-length checks; Wireshark is the authoritative tool for VLAN tags, IPv6, fragments, options and malformed captures.
