# Practical 11: TCP Sockets — Arithmetic & Trigonometry Calculator

## Problem Statement
Write a program using TCP Berkeley socket primitives for wired/wireless network for the following. Demonstrate the packets captured traces using Wireshark/Fiddler traffic analysis tool in peer-to-peer mode:
- **a.** Calculator (Arithmetic)
- **b.** Calculator (Trigonometry)

## Objective
To implement an RPC-style client-server **Arithmetic and Trigonometry Calculator** over TCP sockets.

## Theory (Simple Explanation)
- In a **client-server calculation model** (similar to a Remote Procedure Call), the client collects user inputs and sends them across a TCP socket (port `5011`).
- The server reads the mode (`1` = Arithmetic, `2` = Trigonometry), performs the calculation (converting degrees to radians for `sin`, `cos`, `tan` using `<cmath>`), and returns the `double` result over the same TCP connection.

## Files in this Folder
- `server.cpp` — Computes `+`, `-`, `*`, `/` or `sin`, `cos`, `tan` and sends the result back.
- `client.cpp` — Prompts the user for mode and values, sends them to the server, and displays the answer.

## How to Run (Simple Step-by-Step)
1. **Optional (Wireshark):** Capture on **Adapter for loopback traffic capture** -> apply filter:
   ```text
   tcp.port == 5011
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
4. **Test Cases:**
   - **Mode 1 (Arithmetic):** Choose `1`, enter `10 + 5` -> Result: `15`.
   - **Mode 2 (Trigonometry):** Run both again, choose `2`, choose `1` (`sin`), enter `30` -> Result: `0.5`.
5. **Wireshark Check:** Inspect the TCP `[PSH, ACK]` packets on port `5011` to observe the binary data exchange.
