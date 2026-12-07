# Practical 18: TCP Multithreaded Chat

## Problem Statement
Write a program using TCP Berkeley socket primitives for wired/wireless network for Multithreaded chat. Demonstrate the packets captured traces using Wireshark/Fiddler traffic analysis tool in peer-to-peer mode.

## Objective
To build a multi-client real-time chat application over TCP using Windows multithreading (`CreateThread`).

## Theory (Simple Explanation)
- In a single-threaded program, `recv()` blocks execution so a user cannot type while waiting for incoming messages.
- **Multithreading solves this:**
  - **Server:** Listens on port `5018` and spawns a separate thread (`handleClient`) for every client that connects, broadcasting each received message to all other connected clients.
  - **Client:** Runs a background thread (`receiveMessages`) to listen for incoming messages while the main thread reads user input (`cin.getline()`).

## Files in this Folder
- `server.cpp` — Multithreaded TCP chat server supporting up to 10 clients.
- `client.cpp` — Multithreaded TCP chat client for simultaneous sending and receiving.

## How to Run (Simple Step-by-Step)
1. **Optional (Wireshark):** Capture on **Adapter for loopback traffic capture** -> apply filter:
   ```text
   tcp.port == 5018
   ```
2. **Terminal 1 — Compile and start the Server first:**
   ```bash
   g++ server.cpp -o server.exe -lws2_32
   .\server.exe
   ```
3. **Terminal 2 (Client 1) & Terminal 3 (Client 2) — Compile and start two Clients:**
   ```bash
   g++ client.cpp -o client.exe -lws2_32
   .\client.exe
   ```
4. **Chat:** Enter different usernames (e.g., `Alice` and `Bob`), type messages in both terminals simultaneously, and type `exit` to quit.
5. **Wireshark Check:** Inspect the TCP `[PSH, ACK]` chat packets on port `5018`.
