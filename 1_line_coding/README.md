# Practical 1: Line Coding Schemes (Unipolar, Polar, Bipolar & Manchester)

## Problem Statement
Write a program in C++/Java to implement:
- **a.** Unipolar NRZ, Polar
- **b.** NRZ, NRZ Inverted, Bipolar Encoding
- **c.** Manchester Encoding and Differential Manchester Encoding

## Objective
To understand and implement digital-to-digital **line coding** techniques that convert binary data (`0`s and `1`s) into voltage/signal levels for transmission.

## Theory (Simple Explanation)
Line coding maps a bit stream (`0` and `1`) onto electrical signal levels (`+V`, `0`, `-V`):
- **Unipolar NRZ:** Uses only one non-zero voltage (`1` = `+V`, `0` = `0V`).
- **Polar NRZ (NRZ-L):** Uses two opposite voltages (`0` = `+V`, `1` = `-V`, or vice versa).
- **NRZ Inverted (NRZ-I):** A `1` causes a voltage inversion (transition), while `0` keeps the same voltage level.
- **Bipolar (AMI - Alternate Mark Inversion):** `0` = `0V`, and `1` alternates between `+V` and `-V`.
- **Manchester Encoding:** Every bit has a transition in the middle of the bit period (`0` = high-to-low, `1` = low-to-high, per IEEE 802.3; or vice versa in G.E. Thomas).
- **Differential Manchester:** Always has a mid-bit transition for clocking; `0` has an additional transition at the start of the bit, while `1` has no transition at the start.

## Files in this Folder
- `linecoding.cpp` — C++ source file for implementing the line coding schemes *(currently empty template)*.

## How to Run (Once Implemented)
```bash
g++ linecoding.cpp -o linecoding.exe
.\linecoding.exe
```
