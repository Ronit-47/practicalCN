# Practical 10: TCP Sockets — Say Hello & File Transfer

## Problem Statement
Write a program using TCP Berkeley socket primitives for wired/wireless network for the following. Demonstrate the packets captured traces using Wireshark/Fiddler traffic analysis tool in peer-to-peer mode:
- **a.** Say Hello to Each other
- **b.** File transfer

## Objective
To write a TCP client-server program in C++ that exchanges a "Hello" greeting and transfers a text file reliably.

## Theory (Simple Explanation)
- **TCP (Transmission Control Protocol)** is a **connection-oriented, reliable** transport protocol (`SOCK_STREAM`).
- It uses a **3-way handshake** (`connect()` / `accept()`) to establish a session, guarantees in-order delivery without loss, and uses Berkeley socket primitives:
  - Server: `socket()` -> `bind()` -> `listen()` -> `accept()` -> `recv()` / `send()`
  - Client: `socket()` -> `connect()` -> `send()` / `recv()`
- In a single run, this program first exchanges `"Hello"` messages (Part A) and then sends `sample.txt` in `1024`-byte chunks until `closesocket()` signals End-Of-File (Part B).

## Files in this Folder
- `server.cpp` — Listens on port `5010`, exchanges Hello, and saves the received file as `received.txt`.
- `client.cpp` — Connects to localhost `127.0.0.1:5010`, exchanges Hello, and sends `sample.txt`.
- `sample.txt` — Sample text file ready to be transferred.

## How to Run (Simple Step-by-Step)
1. Ensure `sample.txt` exists in this folder (a default one is already provided; feel free to edit it).
2. **Optional (Wireshark):** Capture on **Adapter for loopback traffic capture** -> apply filter:
   ```text
   tcp.port == 5010
   ```
3. **Terminal 1 — Compile and start the Server first:**
   ```bash
   g++ server.cpp -o server.exe -lws2_32
   .\server.exe
   ```
4. **Terminal 2 — Compile and start the Client:**
   ```bash
   g++ client.cpp -o client.exe -lws2_32
   .\client.exe
   ```
5. **Verify:** Check that `received.txt` is created in this folder with the exact same text as `sample.txt`.
6. **Wireshark Check:** Right-click any `[PSH, ACK]` packet -> **Follow -> TCP Stream** to view both the Hello messages and transferred file data.
