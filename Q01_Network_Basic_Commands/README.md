# Q1 – Network Basic Commands

This question asks for syntax and examples. Run these on Linux; some tools may need installation or administrator privileges.

| Command | Syntax | Example / purpose |
|---|---|---|
| traceroute | `traceroute HOST` | `traceroute example.com` – shows hops toward a destination |
| tracepath | `tracepath HOST` | `tracepath example.com` – traces path and path-MTU information |
| mtr | `mtr HOST` | `mtr example.com` – combines ping and route tracing |
| iftop | `sudo iftop -i INTERFACE` | `sudo iftop -i eth0` – live bandwidth by connection |
| netstat | `netstat -tulnp` | Lists listening TCP/UDP sockets and processes (where supported) |
| tcpdump | `sudo tcpdump -i INTERFACE` | `sudo tcpdump -i eth0` – captures packets |
| ssh | `ssh USER@HOST` | `ssh student@192.168.1.10` – secure remote login |
| nmap | `nmap TARGET` | `nmap 192.168.1.10` – scans a host; scan only systems you are authorized to test |
| iptables | `sudo iptables -L -n -v` | Lists IPv4 firewall rules |
| nftables | `sudo nft list ruleset` | Lists nftables firewall rules |

Useful alternatives: `ss -tulnp` for socket status and `ip addr` / `ip route` for interface and route information.
