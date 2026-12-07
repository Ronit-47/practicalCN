# Practical 12: TCP Sockets — Audio & Video File Transfer

## Problem Statement
Write a program using TCP Berkeley socket primitives for wired/wireless network for the following. Demonstrate the packets captured traces using Wireshark/Fiddler traffic analysis tool in peer-to-peer mode:
- **a.** Audio file transfer
- **b.** Video file transfer

## Objective
To transfer binary media files (`.mp3`/`.wav` audio and `.mp4` video) reliably between a client and server using TCP sockets.

## Theory (Simple Explanation)
- Unlike plain text, **audio and video files are binary files** where every raw byte matters.
- Opening files with `ios::binary` prevents the OS from altering newline bytes (`\n` / `\r\n`), ensuring media files stay uncorrupted.
- TCP guarantees reliable, in-order delivery of every `4 KB` (`4096`-byte) chunk over port `5012`.

## Files in this Folder
- `server.cpp` — Listens on port `5012`, asks for an output filename, and writes incoming raw chunks to disk.
- `client.cpp` — Reads a chosen audio/video file in `4096`-byte binary chunks and sends it over TCP.

## How to Run (Simple Step-by-Step)
1. Place a small audio file (e.g., `test.mp3`) and/or video file (e.g., `test.mp4`) in this folder.
2. **Optional (Wireshark):** Capture on **Adapter for loopback traffic capture** -> apply filter:
   ```text
   tcp.port == 5012
   ```
3. **Terminal 1 — Compile and start the Server first:**
   ```bash
   g++ server.cpp -o server.exe -lws2_32
   .\server.exe
   ```
   - Enter output filename when prompted (e.g., `recv_audio.mp3`).
4. **Terminal 2 — Compile and start the Client:**
   ```bash
   g++ client.cpp -o client.exe -lws2_32
   .\client.exe
   ```
   - Enter input filename when prompted (e.g., `test.mp3`).
5. **Verify:** Repeat for `test.mp4` -> `recv_video.mp4`. Play the received files to verify they work, and inspect TCP segmentation packets in Wireshark.
