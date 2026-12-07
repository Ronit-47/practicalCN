#include <iostream>
#include <cstdio>   // For sscanf, printf
#include <cstring>
using namespace std;

int main() {
    char hexStr[4096];
    cout << "Paste raw packet Hex Stream from Wireshark and press Enter:\n";
    cin >> hexStr;

    // Convert continuous hex string (e.g., "005056...") into raw byte array
    unsigned char pkt[2048];
    int len = strlen(hexStr) / 2;
    for (int i = 0; i < len; i++) {
        unsigned int byteVal;
        sscanf(hexStr + (i * 2), "%2x", &byteVal); // Read 2 hex chars as 1 byte
        pkt[i] = (unsigned char)byteVal;
    }

    // --- 1. ETHERNET II HEADER (Bytes 0 to 13) ---
    cout << "\n=== 1. ETHERNET HEADER (14 Bytes) ===\n";
    printf("Destination MAC : %02X:%02X:%02X:%02X:%02X:%02X\n",
           pkt[0], pkt[1], pkt[2], pkt[3], pkt[4], pkt[5]);
    printf("Source MAC      : %02X:%02X:%02X:%02X:%02X:%02X\n",
           pkt[6], pkt[7], pkt[8], pkt[9], pkt[10], pkt[11]);

    int etherType = (pkt[12] << 8) | pkt[13]; // Combine 2 bytes for EtherType
    printf("EtherType       : 0x%04X (%s)\n", etherType, (etherType == 0x0800 ? "IPv4" : "Other"));

    if (etherType != 0x0800) return 0; // Stop if not an IPv4 packet

    // --- 2. IPv4 HEADER (Starts at Byte 14) ---
    cout << "\n=== 2. IPv4 HEADER ===\n";
    int ihl = (pkt[14] & 0x0F) * 4; // Lower 4 bits give header length in 32-bit words
    int ttl = pkt[22];              // Byte 22 is Time-To-Live
    int proto = pkt[23];            // Byte 23 is Transport Protocol (6=TCP, 17=UDP)

    cout << "Header Length   : " << ihl << " bytes\n";
    cout << "TTL             : " << ttl << endl;
    printf("Source IP       : %d.%d.%d.%d\n", pkt[26], pkt[27], pkt[28], pkt[29]);
    printf("Destination IP  : %d.%d.%d.%d\n", pkt[30], pkt[31], pkt[32], pkt[33]);

    // --- 3 & 4. TCP OR UDP HEADER (Starts at Byte 14 + ihl) ---
    int t = 14 + ihl; // Starting index of Layer 4 header
    int srcPort = (pkt[t] << 8) | pkt[t + 1];
    int dstPort = (pkt[t + 2] << 8) | pkt[t + 3];

    if (proto == 6) {
        cout << "\n=== 3. TCP HEADER ===\n";
        cout << "Source Port     : " << srcPort << endl;
        cout << "Destination Port: " << dstPort << endl;
        unsigned int seq = ((unsigned int)pkt[t+4] << 24) | ((unsigned int)pkt[t+5] << 16) |
                           ((unsigned int)pkt[t+6] << 8) | (unsigned int)pkt[t+7];
        cout << "Sequence Number : " << seq << endl;
    } else if (proto == 17) {
        cout << "\n=== 4. UDP HEADER ===\n";
        cout << "Source Port     : " << srcPort << endl;
        cout << "Destination Port: " << dstPort << endl;
        int udpLen = (pkt[t + 4] << 8) | pkt[t + 5];
        cout << "UDP Length      : " << udpLen << " bytes\n";
    }

    return 0;
}
