# Practical 6: Go-Back-N ARQ

## Problem Statement
Write a program to simulate Go-Back-N of Sliding Window Protocol in peer-to-peer mode and demonstrate the packets captured traces using Wireshark Packet Analyzer Tool for peer-to-peer mode.

## Objective
To simulate the **Go-Back-N Sliding Window ARQ** protocol over TCP.

## Theory (Simple Explanation)
- **Go-Back-N ARQ** allows the sender to transmit multiple frames (here, **window size = 3**) without waiting for individual acknowledgments before starting the window.
- The receiver expects frames strictly **in order**.
- If frame `k` (here Frame `2`) is lost, the receiver discards frame `k` and requests retransmission from `k`.
- The sender must **"go back"** and retransmit the window starting from frame `k` (`[2, 3, 4]`), even if later frames were sent.

## Files in this Folder
- `sender.cpp` — Sends 6 frames (`0` to `5`) using a sliding window of size `3` and rewinds on `NAK`.
- `receiver.cpp` — Automatically simulates losing Frame `2` the first time it arrives and requests retransmission from `2`.

## How to Run (Simple Step-by-Step)
1. **Optional (Wireshark):** Capture on **Adapter for loopback traffic capture** -> apply filter:
   ```text
   tcp.port == 5003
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
4. **Expected Behavior:** No manual input is needed. Watch Frame `2` get dropped automatically, triggering a Go-Back-N retransmission starting from Frame `2` (`[2, 3, 4]`), followed by Frame `5`.
