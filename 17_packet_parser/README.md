# Practical 17: Program to Parse Wireshark Packet Headers

## Problem Statement
Write a program to analyze the following packet formats captured through Wireshark for wired network:
1. Ethernet
2. IP
3. TCP
4. UDP

## Objective
To write a C++ program that decodes raw **Ethernet II**, **IPv4**, **TCP**, and **UDP** header fields from a Wireshark hexadecimal byte stream.

## Theory (Simple Explanation)
A captured Wireshark packet is simply a sequence of bytes at fixed offsets:
- **Bytes `0–13` (14 bytes) — Ethernet II Header:** Destination MAC (`0–5`), Source MAC (`6–11`), and EtherType (`12–13`, where `0x0800` = IPv4).
- **Bytes `14+` — IPv4 Header:** Lower 4 bits of byte `14` give the IP Header Length (`IHL * 4`), byte `22` is `TTL`, byte `23` is Protocol (`6` = TCP, `17` = UDP), bytes `26–29` are Source IP, and bytes `30–33` are Destination IP.
- **Bytes `14 + IHL` — TCP or UDP Header:** First 4 bytes are Source Port and Destination Port; next bytes hold the TCP Sequence Number or UDP Length.

## Files in this Folder
- `packet_analyzer.cpp` — Reads a continuous hex stream and prints decoded Layer 2, 3, and 4 header fields.

## How to Run (Simple Step-by-Step)
1. **Get a Hex Stream from Wireshark:**
   - Capture traffic on **Ethernet** or **Wi-Fi**, then click any **TCP** or **UDP** packet.
   - Right-click the packet in the top list -> **Copy -> ...as a Hex Stream**.
2. **Compile and run:**
   ```bash
   g++ packet_analyzer.cpp -o packet_analyzer.exe
   .\packet_analyzer.exe
   ```
3. **Paste & View:** Right-click inside the terminal to paste the hex string and press `Enter` to view the decoded MAC addresses, IP addresses, TTL, and Ports.
