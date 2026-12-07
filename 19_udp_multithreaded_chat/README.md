# Practical 19: UDP Multithreaded Chat

## Problem Statement
Write a program using UDP Berkeley socket primitives for wired/wireless network for Multithreaded chat. Demonstrate the packets captured traces using Wireshark/Fiddler traffic analysis tool in peer-to-peer mode.

## Objective
To implement a real-time peer-to-peer chat application using **connectionless UDP sockets** and **multithreading**.

## Theory (Simple Explanation)
- Combines **UDP (`SOCK_DGRAM`)** with Windows multithreading (`CreateThread`) on port `5019`.
- One background thread (`receiveUDP`) continuously waits for incoming datagrams via `recvfrom()`, while the main thread reads user input and transmits datagrams via `sendto()`.
- Because UDP is connectionless, the client sends an initial `"Client joined the UDP chat!"` packet so the OS assigns it an ephemeral port and the server learns the client's IP/port (`peerAddr`) to reply.

## Files in this Folder
- `server.cpp` — Binds UDP port `5019`, listens in a background thread, and replies to the connected peer.
- `client.cpp` — Sends an initial join datagram to `127.0.0.1:5019` and chats simultaneously via two threads.

## How to Run (Simple Step-by-Step)
1. **Optional (Wireshark):** Capture on **Adapter for loopback traffic capture** -> apply filter:
   ```text
   udp.port == 5019
   ```
2. **Terminal 1 — Compile and start the Server first:**
   ```bash
   g++ server.cpp -o server.exe -lws2_32
   .\server.exe
   ```
3. **Terminal 2 — Compile and start the Client:**
   ```bash
   g++ client.cpp -o client.exe -lws2_32
   .\client.exe
   ```
4. **Chat:** Type messages in both terminals simultaneously (note: the client joins automatically so the server can reply right away). Type `exit` to quit.
5. **Wireshark Check:** Right-click a UDP packet -> **Follow -> UDP Stream** to inspect the conversation.
