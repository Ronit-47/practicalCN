# Practical 15: Subnetting and IP Addressing Schemes

*(This is a Cisco Packet Tracer practical — no C++ code is required.)*

## Problem Statement
Implement Subnetting and Test IP Addressing Schemes using a packet tracer tool.

## Objective
To divide a Class C network (`192.168.10.0/24`) into **4 equal subnets (`/26`)** and verify cross-subnet routing using a router in Cisco Packet Tracer.

## Theory (Simple Explanation)
- **Subnetting** splits one large network into smaller logical subnetworks to reduce broadcast traffic, improve security, and save IP addresses.
- Starting from `192.168.10.0/24`, we borrow **2 host bits** ($2^2 = 4$ subnets), giving a **`/26`** prefix:
  - **Subnet Mask:** `255.255.255.192`
  - **Block Size:** `64` addresses per subnet (`62` usable host IPs each)

| Subnet | Network ID | First Usable IP (Gateway) | Second Usable IP (PC) | Broadcast Address |
| :--- | :--- | :--- | :--- | :--- |
| **Subnet 1 (LAN A)** | `192.168.10.0/26` | `192.168.10.1` | `192.168.10.2` | `192.168.10.63` |
| **Subnet 2 (LAN B)** | `192.168.10.64/26` | `192.168.10.65` | `192.168.10.66` | `192.168.10.127` |
| **Subnet 3** *(Spare)* | `192.168.10.128/26` | `192.168.10.129` | `192.168.10.130` | `192.168.10.191` |
| **Subnet 4** *(Spare)* | `192.168.10.192/26` | `192.168.10.193` | `192.168.10.194` | `192.168.10.255` |

## Topology Setup (Cisco Packet Tracer)
- **Devices:** `1 Router` (`2911`: `R1`), `2 Switches` (`2960`: `S1`, `S2`), `2 PCs` (`PC1` in Subnet 1, `PC2` in Subnet 2)
- **Cabling (all Copper Straight-Through):**
  1. `PC1 (Fa0)` -> `S1 (Fa0/1)` | `S1 (Gig0/1)` -> `R1 (Gig0/0)`
  2. `PC2 (Fa0)` -> `S2 (Fa0/1)` | `S2 (Gig0/1)` -> `R1 (Gig0/1)`

## Step-by-Step Configuration
### Step 1: Assign PC IP Addresses
- **PC1:** IP `192.168.10.2` | Subnet Mask `255.255.255.192` | Gateway `192.168.10.1`
- **PC2:** IP `192.168.10.66` | Subnet Mask `255.255.255.192` | Gateway `192.168.10.65`

### Step 2: Configure Router R1 (CLI)
```text
enable
configure terminal
hostname SubnetRouter

interface gigabitEthernet 0/0
ip address 192.168.10.1 255.255.255.192
no shutdown
exit

interface gigabitEthernet 0/1
ip address 192.168.10.65 255.255.255.192
no shutdown
exit
exit
write memory
```

### Step 3: Verification
1. Click **Fast Forward Time (`>>`)** until all links turn green.
2. On `R1` CLI, run `show ip route` — confirm both connected `/26` subnets (`192.168.10.0/26` and `192.168.10.64/26`) appear.
3. Open `PC1` **Command Prompt** and run `ping 192.168.10.66` — confirm cross-subnet communication succeeds through the router.
