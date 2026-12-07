#include <iostream>
using namespace std;

int main() {
  char data[100];
  cout << "Enter binary data (e.g., 10110): ";
  cin >> data;

  // 1. Unipolar NRZ
  cout << "\n1. Unipolar NRZ: ";
  for (int i = 0; data[i] != '\0'; i++) {
    if (data[i] == '1')
      cout << "+1 ";
    else
      cout << "0 ";
  }

  // 2. Polar NRZ
  cout << "\n2. Polar NRZ: ";
  for (int i = 0; data[i] != '\0'; i++) {
    if (data[i] == '1')
      cout << "+1 ";
    else
      cout << "-1 ";
  }

  // 3. NRZ Inverted
  cout << "\n3. NRZ Inverted: ";
  int last = 1;
  for (int i = 0; data[i] != '\0'; i++) {
    if (data[i] == '1')
      last = -last;
    cout << (last > 0 ? "+1 " : "-1 ");
  }

  // 4. Bipolar (AMI)
  cout << "\n4. Bipolar (AMI): ";
  last = -1;
  for (int i = 0; data[i] != '\0'; i++) {
    if (data[i] == '1') {
      last = -last;
      cout << (last > 0 ? "+1 " : "-1 ");
    } else {
      cout << "0 ";
    }
  }

  // 5. Manchester
  cout << "\n5. Manchester: ";
  for (int i = 0; data[i] != '\0'; i++) {
    if (data[i] == '1')
      cout << "[+1,-1] ";
    else
      cout << "[-1,+1] ";
  }

  // 6. Differential Manchester
  cout << "\n6. Differential Manchester: ";
  last = 1;
  for (int i = 0; data[i] != '\0'; i++) {
    if (data[i] == '0')
      last = -last;
    cout << "[" << (last > 0 ? "+1," : "-1,");
    last = -last;
    cout << (last > 0 ? "+1] " : "-1] ");
  }

  cout << endl;
  return 0;
}