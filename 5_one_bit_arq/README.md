# Practical 5: One-Bit ARQ (Stop-and-Wait)

## Problem Statement
Write a program to simulate One Bit ARQ of Sliding Window Protocol in peer-to-peer mode and demonstrate the packets captured traces using Wireshark Packet Analyzer Tool for peer-to-peer mode.

## Objective
To simulate the **One-Bit Sliding Window (Stop-and-Wait ARQ)** flow and error control protocol over TCP.

## Theory (Simple Explanation)
- **Stop-and-Wait ARQ** uses a window size of `1` and a **1-bit sequence number** that alternates between `0` and `1`.
- **How it works:**
  1. The sender transmits **one frame** with the current sequence number (`0` or `1`) and stops to wait.
  2. If the receiver gets the frame safely, it sends `ACK` and flips its expected sequence number.
  3. If the frame is lost or corrupted, the receiver sends `NAK` (simulating a timeout), and the sender **retransmits the exact same frame** with the same sequence number.

## Files in this Folder
- `sender.cpp` — Sends 4 frames one by one, waiting for `ACK` or retransmitting on `NAK`.
- `receiver.cpp` — Receives frames, lets you simulate a dropped frame (`y`/`n`), and replies with `ACK` or `NAK`.

## How to Run (Simple Step-by-Step)
1. **Optional (Wireshark):** Capture on **Adapter for loopback traffic capture** -> apply filter:
   ```text
   tcp.port == 5002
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
4. **Interact with Receiver:**
   - When asked `Simulate frame loss/error? (y/n):`, press `n` to accept a frame, or press `y` once to simulate a drop and watch the sender retransmit the same frame.
5. **Wireshark Check:** Inspect `[PSH, ACK]` packets using **Follow -> TCP Stream** to see the frame and `ACK`/`NAK` exchange.
