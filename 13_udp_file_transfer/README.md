# Practical 13: UDP Sockets — File Transfer (Script, Text, Audio, Video)

## Problem Statement
Write a program using UDP Berkeley Sockets for wired/wireless network to enable file transfer (Script, Text, Audio, and Video — one file each) between two machines. Demonstrate the packets captured traces using Wireshark/Fiddler traffic analysis tool in peer-to-peer mode.

## Objective
To transfer different types of files (`.py`/`.cpp` script, `.txt` text, `.mp3` audio, and `.mp4` video) using connectionless **UDP sockets**.

## Theory (Simple Explanation)
- **UDP (User Datagram Protocol)** is a fast, **connectionless** transport protocol (`SOCK_DGRAM`).
- Unlike TCP, UDP does not perform a 3-way handshake; it sends independent packets directly using `sendto()` and receives them with `recvfrom()` on port `5013`.
- Because UDP has no built-in end-of-stream signal, the client sends a special `"EOF"` marker packet after all file chunks (`1024` bytes each, with a `1 ms` pause to avoid local buffer overflow) so the server knows when to stop and close the file.
- Opening files in `ios::binary` lets this single program transfer scripts, text, audio, and video identically.

## Files in this Folder
- `server.cpp` — Binds UDP port `5013` and writes incoming datagrams until `"EOF"` arrives.
- `client.cpp` — Reads any file in binary mode and sends it over UDP followed by `"EOF"`.

## How to Run (Simple Step-by-Step)
1. Place sample files in this folder (for example: `script.py`, `notes.txt`, `audio.mp3`, `video.mp4`).
2. **Optional (Wireshark):** Capture on **Adapter for loopback traffic capture** -> apply filter:
   ```text
   udp.port == 5013
   ```
3. **Terminal 1 — Compile and start the Receiver first:**
   ```bash
   g++ server.cpp -o server.exe -lws2_32
   .\server.exe
   ```
   - Enter output filename (e.g., `out.txt`).
4. **Terminal 2 — Compile and start the Sender:**
   ```bash
   g++ client.cpp -o client.exe -lws2_32
   .\client.exe
   ```
   - Enter input filename (e.g., `notes.txt`).
5. **Verify:** Repeat for each file type (`.py`, `.txt`, `.mp3`, `.mp4`) and inspect the UDP datagrams in Wireshark.
