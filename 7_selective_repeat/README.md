# Practical 7: Selective Repeat ARQ

## Problem Statement
Write a program to simulate Selective Repeat Modes of Sliding Window Protocol in peer-to-peer mode and demonstrate the packets captured traces using Wireshark Packet Analyzer Tool for peer-to-peer mode.

## Objective
To simulate the **Selective Repeat ARQ** protocol over TCP and see how it saves bandwidth compared to Go-Back-N.

## Theory (Simple Explanation)
- Unlike Go-Back-N (which discards out-of-order frames), **Selective Repeat** lets the receiver **accept and buffer** valid out-of-order frames.
- **How it works in this program:**
  1. The sender transmits frames `0` to `5`.
  2. Frame `2` gets corrupted on the first attempt, so the receiver sends a `NAK` (`-1`) only for Frame `2`.
  3. Frames `3, 4, 5` still arrive safely and are **buffered and ACKed** by the receiver.
  4. On the next pass, the sender **only retransmits Frame `2`** instead of resending `2, 3, 4, 5`.

## Files in this Folder
- `sender.cpp` — Tracks which frames (`0`–`5`) are ACKed and selectively resends unacknowledged frames.
- `receiver.cpp` — Simulates corruption of Frame `2` once, buffers all valid frames, and reassembles them.

## How to Run (Simple Step-by-Step)
1. **Optional (Wireshark):** Capture on **Adapter for loopback traffic capture** -> apply filter:
   ```text
   tcp.port == 5004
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
4. **Expected Behavior:** No manual input is needed. Observe that Frame `2` fails once, Frames `3, 4, 5` are still accepted and buffered, and only Frame `2` is retransmitted at the end.
