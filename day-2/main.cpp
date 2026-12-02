#include <algorithm>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>

int charToIndex(char c) {
  switch (c) {
  case 'r':
    return 0;
  case 'o':
    return 1;
  case 'y':
    return 2;
  case 'g':
    return 3;
  case 'b':
    return 4;
  case 'v':
    return 5;
  }
  return 9999;
}

int sortIndex(char c) {
  switch (c) {
  case 'r':
    return 0;
  case 'v':
    return 1;
  case 'b':
    return 2;
  case 'g':
    return 3;
  case 'y':
    return 4;
  case 'o':
    return 5;
  }
  return 9999;
}

int main() {

  std::ifstream input;
  input.open("input.txt");
  if (!input.is_open()) return 0;

  std::string program;
  std::string sequence = {"roygbv"};
  std::getline(input, program);

  // part 2: rearrange to make the program as long as possible;
  std::sort(program.begin(), program.end(),
            [](char thisChar, char otherChar) { return sortIndex(thisChar) < sortIndex(otherChar); });

  int totalDist = 0;
  for (const char nextTgt : program) {

    int nextDist = 0;
    nextDist = charToIndex(nextTgt) - charToIndex(sequence[totalDist % 6]);
    if (nextDist < 1) nextDist += 6;
    totalDist += nextDist;
  }

  std::cout << "total distance: " << totalDist << std::endl;

  return 0;
}
