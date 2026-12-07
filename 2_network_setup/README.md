# Practical 2: Small Wired/Wireless Network, Commands, Switch & Router Config

*(This is a Cisco Packet Tracer + Windows Command Prompt practical — no C++ code is required.)*

## Problem Statement
Setting up small computer networks and hands-on networking commands:
- **a)** Set up a small wired and wireless network of 2 to 4 computers using Hub/Switch/Access point. It includes installation of LAN Cards, Preparation of Cables / Installation and Configuration of Access Point, Assigning unique IP addresses and use of `ping` utility. Hands-on for network commands: `ping`, `pathping`, `ipconfig`/`ifconfig`, `arp`, `netstat`, `nbtstat`, `nslookup`, `route`, `traceroute`/`tracert`, `nmap`.
- **b)** Switch and Router Configuration using Cisco Packet Tracer and Switch Port Assignment.

## Objective
To design a small wired and wireless Local Area Network (LAN), test network connectivity using basic OS networking commands, and configure a Cisco Router and Switch (including VLAN port assignment).

## Theory (Simple Explanation)
- **Switch (Layer 2):** Connects wired devices in a LAN and forwards data frames using their **MAC addresses**.
- **Access Point (AP):** Bridges wireless devices (Wi-Fi) to the wired switch using a network name (**SSID**) and password (**WPA2-PSK**).
- **Router (Layer 3):** Connects different networks together and acts as the **Default Gateway** for devices leaving their local LAN.
- **VLAN (Virtual LAN):** Logically groups selected switch ports into separate isolated networks for better security and traffic management.

## Part A: Wired & Wireless LAN (Cisco Packet Tracer)
1. **Place Devices:** Add `2 PCs` (`PC0`, `PC1`), `2 Laptops` (`Laptop0`, `Laptop1`), `1 Switch` (`2960`), and `1 Access Point` (`AP-PT`).
2. **Connect Cables:** Use **Copper Straight-Through** cables:
   - `PC0` -> `Switch Fa0/1`
   - `PC1` -> `Switch Fa0/2`
   - `AP-PT Port 0` -> `Switch Fa0/3`
3. **Configure Access Point:**
   - Click `AP-PT` -> **Config** -> **Port 1**.
   - Set **SSID** to `LabWiFi` and **WPA2-PSK** password to `12345678`.
4. **Connect Laptops Wirelessly:**
   - For both `Laptop0` and `Laptop1`: open the **Physical** tab -> turn power **OFF** -> drag out the wired NIC -> insert the `WPC300N` wireless card -> turn power **ON**.
   - Go to **Desktop** -> **PC Wireless** -> **Connect** -> select `LabWiFi` and enter `12345678`.
5. **Assign Static IP Addresses:** Open **Desktop -> IP Configuration** on each device:
   - `PC0`: `192.168.1.1`
   - `PC1`: `192.168.1.2`
   - `Laptop0`: `192.168.1.3`
   - `Laptop1`: `192.168.1.4`
   - **Subnet Mask (all):** `255.255.255.0`
   - **Default Gateway (all):** `192.168.1.254`
6. **Test Commands in Packet Tracer:** Open `PC0` -> **Desktop -> Command Prompt** and run:
   ```text
   ipconfig
   ping 192.168.1.3
   arp -a
   tracert 192.168.1.3
   netstat
   ```
7. **Test Commands on Real Windows CMD:** Open Command Prompt on your PC and run:
   ```text
   nslookup google.com
   pathping google.com
   route print
   nbtstat -n
   nmap 127.0.0.1
   ```

## Part B: Router & Switch Configuration (Cisco Packet Tracer)
1. **Add Router:** Place a `2911` Router (`Router0`) and connect `Switch0 (Gig0/1)` to `Router0 (Gig0/0)` using a **Copper Straight-Through** cable.
2. **Configure Router CLI:**
   ```text
   enable
   configure terminal
   hostname LabRouter
   interface gigabitEthernet 0/0
   ip address 192.168.1.254 255.255.255.0
   no shutdown
   exit
   exit
   write memory
   ```
3. **Configure Switch CLI (VLAN Port Assignment):**
   ```text
   enable
   configure terminal
   hostname LabSwitch
   vlan 10
   name Wired_Lab
   exit
   interface range fastEthernet 0/1 - 2
   switchport mode access
   switchport access vlan 10
   exit
   exit
   write memory
   show vlan brief
   ```
4. **Verify:** Run `show vlan brief` on the switch to confirm `Fa0/1` and `Fa0/2` are assigned to `VLAN 10 (Wired_Lab)`.
