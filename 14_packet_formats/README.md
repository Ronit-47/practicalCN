# Practical 14: Ethernet, IP, TCP, and UDP Packet Format Analysis

*(This is a Wireshark capture & header inspection practical — no C++ code is required.)*

## Problem Statement
Analyze packet formats of Ethernet, IP, TCP, and UDP captured using Wireshark/Fiddler traffic analysis tool in peer-to-peer mode for wired and wireless networks.

## Objective
To capture live wired/loopback and wireless (Wi-Fi) network traffic in **Wireshark** and inspect protocol headers at **Layer 2 (Ethernet)**, **Layer 3 (IPv4)**, and **Layer 4 (TCP & UDP)**.

## Theory (Simple Explanation)
Every network packet is wrapped in headers as it travels down the protocol stack:

### 1. Ethernet II Header (14 Bytes — Layer 2)
| Field | Size | Description |
| :--- | :--- | :--- |
| **Destination MAC** | 6 Bytes | Physical hardware address of the receiving NIC. |
| **Source MAC** | 6 Bytes | Physical hardware address of the sending NIC. |
| **EtherType** | 2 Bytes | Identifies upper-layer protocol (`0x0800` = IPv4, `0x0806` = ARP). |

### 2. IPv4 Header (20 Bytes — Layer 3)
| Field | Size | Description |
| :--- | :--- | :--- |
| **Version & IHL** | 1 Byte | IP version (`4`) and Header Length (usually `5` x 4 = 20 bytes). |
| **Type of Service** | 1 Byte | QoS / priority flags. |
| **Total Length** | 2 Bytes | Entire IP packet size (header + payload) in bytes. |
| **Identification, Flags, Offset** | 4 Bytes | Used for IP packet fragmentation and reassembly. |
| **TTL (Time to Live)** | 1 Byte | Max router hops before packet is discarded (e.g., `64` or `128`). |
| **Protocol** | 1 Byte | Identifies Layer 4 protocol (`6` = TCP, `17` = UDP, `1` = ICMP). |
| **Header Checksum** | 2 Bytes | Error-checking value for the IPv4 header. |
| **Source & Dest IP** | 8 Bytes | 32-bit sender and receiver IPv4 addresses (4 bytes each). |

### 3. TCP Header (20 Bytes — Layer 4, Connection-Oriented)
| Field | Size | Description |
| :--- | :--- | :--- |
| **Source & Dest Port** | 4 Bytes | 16-bit sender and receiver port numbers (2 bytes each). |
| **Sequence Number** | 4 Bytes | Tracks byte position in the data stream. |
| **Acknowledgment Number** | 4 Bytes | Next byte sequence expected by the receiver. |
| **Header Length & Flags** | 2 Bytes | Control bits (`SYN`, `ACK`, `PSH`, `FIN`, `RST`). |
| **Window Size** | 2 Bytes | Flow-control receive buffer size. |
| **Checksum & Urgent Ptr** | 4 Bytes | Error verification and urgent data offset. |

### 4. UDP Header (8 Bytes — Layer 4, Connectionless)
| Field | Size | Description |
| :--- | :--- | :--- |
| **Source Port** | 2 Bytes | Sender's 16-bit port number. |
| **Destination Port** | 2 Bytes | Receiver's 16-bit port number. |
| **Length** | 2 Bytes | Total length of UDP header (`8B`) + payload. |
| **Checksum** | 2 Bytes | Error detection across header and data. |

## How to Run (Step-by-Step in Wireshark)
1. **Wired / Loopback Capture:**
   - Start a Wireshark capture on **Ethernet** or **Adapter for loopback traffic capture**.
   - Run any TCP or UDP program from Practicals 10–13, then stop the capture.
2. **Wireless Capture:**
   - Start a capture on **Wi-Fi**, open a webpage or ping another device on your Wi-Fi, then stop the capture.
3. **Inspect Headers:**
   - Click any **TCP** packet and any **UDP** packet.
   - In the middle Packet Details pane, expand **Ethernet II**, **Internet Protocol Version 4**, and **Transmission Control Protocol / User Datagram Protocol** to view and record each header field.
