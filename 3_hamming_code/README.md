# Practical 3: Error Detection & Correction using Hamming Code (Peer-to-Peer)

## Problem Statement
Write a program for error detection and correction for 7/8 bits ASCII codes using Hamming Codes or CRC. Demonstrate the packets captured traces using Wireshark Packet Analyzer Tool for peer-to-peer mode.

## Objective
To implement single-bit error detection and correction using **Hamming(11,7) Code** between a sender and receiver over a TCP socket.

## Theory (Simple Explanation)
- A standard ASCII character uses **7 data bits**.
- **Hamming(11,7)** inserts **4 even-parity bits** at positions that are powers of 2 (`1, 2, 4, 8`), creating an **11-bit codeword**:
  - Parity bits: `1, 2, 4, 8`
  - Data bits: `3, 5, 6, 7, 9, 10, 11`
- The sender can optionally flip 1 bit to simulate transmission noise and sends the 11-bit codeword over TCP (port `5000`).
- The receiver recalculates the 4 parity checks (`c1, c2, c4, c8`) to form a binary **syndrome** (`c8 c4 c2 c1`).
  - If syndrome = `0`, there is no error.
  - Otherwise, its decimal value gives the **exact bit position** of the error, which the receiver flips to fix the data before decoding the ASCII character.

## Files in this Folder
- `sender.cpp` — Encodes a character into 11-bit Hamming code, optionally flips a bit, and sends it.
- `receiver.cpp` — Receives the 11-bit code, detects/corrects any 1-bit error, and decodes the character.

## How to Run (Simple Step-by-Step)
1. **Optional (Wireshark):** Open Wireshark -> double-click **Adapter for loopback traffic capture** -> apply filter:
   ```text
   tcp.port == 5000
   ```
2. **Terminal 1 — Compile and start the Receiver first:**
   ```bash
   g++ receiver.cpp -o receiver.exe -lws2_32
   .\receiver.exe
   ```
3. **Terminal 2 — Compile and start the Sender:**
   ```bash
   g++ sender.cpp -o sender.exe -lws2_32
   .\sender.exe
   ```
4. **Test Input:**
   - Enter character `A`
   - Enter bit position `5` to simulate an error (or `0` for no error).
5. **Expected Output:** The receiver prints the received 11-bit code, detects the error at position `5`, corrects it, and prints `Decoded Character: A`.
6. **Wireshark Check:** Stop capture, right-click the `[PSH, ACK]` packet (`Len=11`) -> **Follow -> TCP Stream** to view the transmitted 11-bit codeword.
