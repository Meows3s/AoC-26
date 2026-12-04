#include <fstream>
#include <iostream>
#include <unordered_set>
#include <vector>

using namespace std; // got tired of writing std:: everywhere

int nUnique(string input) {
  unordered_set<char> uniq(input.begin(), input.end());
  uniq.erase('?');
  return uniq.size();
}

template <typename itType> bool hasOverlap(itType str1begin, itType str1end, itType str2begin, itType str2end) {
  while (str1begin != str1end && str2begin != str2end) {
    if (*str1begin != *str2begin && *str1begin != '?' && *str2begin != '?') return true; // non-matching overlap
    str1begin++;
    str2begin++;
  }
  return false; // no overlap!
}

int main() {
  ifstream input;
  string thisLine;
  vector<string> barcodeSet;
  input.open("input.txt");
  while (getline(input, thisLine)) {
    barcodeSet.push_back(thisLine);
  }

  int insCount = 0;
  for (string barcode : barcodeSet) {
    int slice = nUnique(barcode); // start with the smallest possible slice
    cout << "slice has n unique: " << slice << endl;

    if (slice == 0) {
      cout << "-------> min seq is 1" << endl;
      insCount++; // still have to add 1
      continue;
    }

    string slice1 = string(barcode.begin(), barcode.begin() + slice);
    string slice2 = string(barcode.begin() + slice, barcode.end());
    cout << "slice1: " << slice1 << "\nslice2: " << slice2 << endl;

    while (hasOverlap(barcode.begin(), barcode.begin() + slice, barcode.begin() + slice, barcode.end())) {
      // string slice1 = string(barcode.begin(), barcode.begin() + slice);
      // string slice2 = string(barcode.begin() + slice, barcode.end());
      // cout << "slice1: " << slice1 << "\nslice2: " << slice2 << endl;

      slice++;
    }
    cout << "-------> min seq is " << slice << endl;
    insCount += slice;
  }

  cout << "total instructions: " << insCount << endl;
  return 0;
}
