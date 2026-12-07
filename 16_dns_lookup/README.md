# Practical 16: DNS Lookup (URL to IP and IP to URL)

## Problem Statement
Write a program for DNS lookup. Given an IP address as input, it should return URL and vice versa.

## Objective
To build a C++ program using Winsock that performs both **Forward DNS Lookup** (domain name -> IP address) and **Reverse DNS Lookup** (IP address -> domain name).

## Theory (Simple Explanation)
- **DNS (Domain Name System)** works like the internet's phonebook, translating human-readable domain names into numerical IP addresses and vice versa.
- **Forward Lookup (`gethostbyname()`):** Sends a hostname (e.g., `www.google.com`) and returns the corresponding IPv4 address.
- **Reverse Lookup (`gethostbyaddr()`):** Converts an IPv4 string into binary form (`inet_addr()`) and queries the DNS PTR record to find the associated hostname (e.g., `8.8.8.8` -> `dns.google`).

## Files in this Folder
- `dns_lookup.cpp` — Menu-driven program for Forward and Reverse DNS lookups.

## How to Run (Simple Step-by-Step)
1. **Make sure you have an active internet connection.**
2. **Compile and run:**
   ```bash
   g++ dns_lookup.cpp -o dns_lookup.exe -lws2_32
   .\dns_lookup.exe
   ```
3. **Test Cases:**
   - **Option 1 (URL to IP):** Enter `1`, then type `www.google.com`.
   - **Option 2 (IP to URL):** Run again, enter `2`, then type `8.8.8.8` (resolves to `dns.google`).
