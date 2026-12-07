# Practical 8: Dynamic Routing Deployment via Single-Area OSPFv2

*(This is a Cisco Packet Tracer practical — no C++ code is required.)*

## Problem Statement
Dynamic Routing Deployment via Single-Area OSPFv2.

## Objective
To configure **Single-Area OSPFv2** dynamic routing between two routers so PCs on different networks can communicate automatically.

## Theory (Simple Explanation)
- **OSPF (Open Shortest Path First)** is a **Link-State** dynamic routing protocol.
- Routers exchange **Link-State Advertisements (LSAs)** to build a map of the network and run **Dijkstra's Shortest Path First (SPF)** algorithm to find the best route based on link **cost** (bandwidth).
- In **Single-Area OSPFv2**, all routers belong to backbone **Area 0** and use **wildcard masks** (the inverse of subnet masks, e.g. `0.0.0.255` for `/24`) in `network` statements.

## Topology Setup (Cisco Packet Tracer)
- **Devices:** `2 Routers` (`2911`: `R1`, `R2`), `2 Switches` (`2960`: `S1`, `S2`), `2 PCs` (`PC1`, `PC2`)
- **Cabling:**
  1. `PC1 (Fa0)` -> `S1 (Fa0/1)` *(Copper Straight-Through)*
  2. `S1 (Gig0/1)` -> `R1 (Gig0/0)` *(Copper Straight-Through)*
  3. `R1 (Gig0/1)` -> `R2 (Gig0/1)` *(Copper Crossover)*
  4. `R2 (Gig0/0)` -> `S2 (Gig0/1)` *(Copper Straight-Through)*
  5. `S2 (Fa0/1)` -> `PC2 (Fa0)` *(Copper Straight-Through)*

## Step-by-Step Configuration
### Step 1: Assign PC IP Addresses
- **PC1:** IP `192.168.1.2` | Subnet Mask `255.255.255.0` | Gateway `192.168.1.1`
- **PC2:** IP `192.168.2.2` | Subnet Mask `255.255.255.0` | Gateway `192.168.2.1`

### Step 2: Configure Router R1 (CLI)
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

router ospf 1
network 192.168.1.0 0.0.0.255 area 0
network 10.0.0.0 0.0.0.3 area 0
exit
exit
write memory
```

### Step 3: Configure Router R2 (CLI)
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

router ospf 1
network 192.168.2.0 0.0.0.255 area 0
network 10.0.0.0 0.0.0.3 area 0
exit
exit
write memory
```

### Step 4: Verification
1. Click **Fast Forward Time (`>>`)** until all link triangles turn green.
2. On `R1` CLI, run `show ip route` — confirm a route marked `O` (OSPF) appears for `192.168.2.0/24`.
3. On `R1` CLI, run `show ip ospf neighbor` — verify `R2` appears in the `FULL` state.
4. Open `PC1` **Command Prompt** and run `ping 192.168.2.2` — confirm replies succeed.
