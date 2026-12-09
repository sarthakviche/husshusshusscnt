# Q25 – Ethernet Frame Analysis

The question's sample bytes are shown in `sample_frame.txt`. Enter them into `main.cpp` when prompted. The program extracts the first six bytes as destination MAC, next six as source MAC, and bytes 12–13 as the Type/Length field. It identifies common EtherTypes IPv4, ARP and IPv6.

The supplied sample includes a leading offset column in the image; omit offsets and enter only the hexadecimal frame bytes. A real capture may include an FCS depending on capture hardware.
