# Practical 9: Dynamic Routing Deployment via RIP

*(This is a Cisco Packet Tracer practical — no C++ code is required.)*

## Problem Statement
Dynamic Routing Deployment via RIP.

## Objective
To configure **RIPv2 (Routing Information Protocol version 2)** dynamic routing between two routers so PCs on separate LANs can reach each other.

## Theory (Simple Explanation)
- **RIP** is a **Distance-Vector** dynamic routing protocol that chooses the best path based on **hop count** (number of routers to cross; max **15 hops**, `16` = unreachable).
- **RIPv2** supports classless subnetting (VLSM), disables automatic classful summarization with `no auto-summary`, and broadcasts updates every **30 seconds** to multicast address `224.0.0.9`.

## Topology Setup (Cisco Packet Tracer)
Use the **exact same devices, cabling, and PC IPs as Practical 8**:
- `PC1`: `192.168.1.2 /24` (Gateway `192.168.1.1`)
- `PC2`: `192.168.2.2 /24` (Gateway `192.168.2.1`)
- `R1` to `R2` link (`Gig0/1` to `Gig0/1`): `10.0.0.1` and `10.0.0.2` (`/30`)

## Step-by-Step Configuration
### Step 1: Configure Router R1 (CLI)
```text
enable
configure terminal
hostname R1

interface gigabitEthernet 0/0
ip address 192.168.1.1 255.255.255.0
no shutdown
exit

interface gigabitEthernet 0/1
ip address 10.0.0.1 255.255.255.252
no shutdown
exit

router rip
version 2
no auto-summary
network 192.168.1.0
network 10.0.0.0
exit
exit
write memory
```

### Step 2: Configure Router R2 (CLI)
```text
enable
configure terminal
hostname R2

interface gigabitEthernet 0/0
ip address 192.168.2.1 255.255.255.0
no shutdown
exit

interface gigabitEthernet 0/1
ip address 10.0.0.2 255.255.255.252
no shutdown
exit

router rip
version 2
no auto-summary
network 192.168.2.0
network 10.0.0.0
exit
exit
write memory
```

### Step 3: Verification
1. Click **Fast Forward Time (`>>`)** until all links turn green.
2. On `R1` CLI, run `show ip route` — confirm a route marked `R` (RIP) appears for `192.168.2.0/24`.
3. Open `PC1` **Command Prompt** and run `ping 192.168.2.2` — confirm replies succeed.
