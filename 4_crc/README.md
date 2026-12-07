# Practical 4: Error Detection using Cyclic Redundancy Check (CRC)

## Problem Statement
Write a program for error detection and correction using CRC. Demonstrate the packets captured traces using Wireshark Packet Analyzer Tool for peer-to-peer mode.

## Objective
To detect transmission errors using **CRC (Cyclic Redundancy Check)** over a peer-to-peer TCP connection.

## Theory (Simple Explanation)
- CRC treats binary data as a polynomial and uses **modulo-2 division (XOR without carry)** with a shared **generator polynomial** (`1101`, which represents $x^3 + x^2 + 1$).
- **At the Sender:**
  1. Append `genLen - 1` (`3`) zeros to the end of the binary data.
  2. Divide by `1101` using XOR to find the **3-bit remainder (CRC)**.
  3. Replace the appended zeros with this CRC remainder and send the frame (`Data + CRC`) over TCP (port `5001`).
- **At the Receiver:**
  1. Divide the received frame by the same generator `1101`.
  2. If the remainder is all zeros (`000`), the frame is **error-free**. Any non-zero remainder means an **error occurred**.

## Files in this Folder
- `sender.cpp` — Computes CRC bits, optionally flips a bit to simulate an error, and sends the frame.
- `receiver.cpp` — Verifies the received frame using XOR division and reports whether an error occurred.

## How to Run (Simple Step-by-Step)
1. **Optional (Wireshark):** Capture on **Adapter for loopback traffic capture** -> apply filter:
   ```text
   tcp.port == 5001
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
4. **Test Cases:**
   - **No Error:** Enter binary data `100100`, then enter `0` for bit flip -> Receiver reports `NO error detected (Remainder is 000)`.
   - **With Error:** Run both again, enter `100100`, then enter `2` to flip bit 2 -> Receiver reports `ERROR detected in received frame!`.
5. **Wireshark Check:** Right-click the `[PSH, ACK]` packet -> **Follow -> TCP Stream** to inspect the transmitted frame.
