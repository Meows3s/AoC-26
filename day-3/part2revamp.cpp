#include <fstream>
#include <iostream>
#include <string>
#include <vector>
int main() {
  std::vector<std::string> treeMap;
  std::string line;
  std::ifstream input("input.txt");
  while (std::getline(input, line))
    treeMap.push_back(line);
  int rows = treeMap.size();
  auto isTree = [&](int r, int c) {
    return r >= 0 && r < rows && c >= 0 && c < (int)treeMap[r].size() && treeMap[r][c] == '#';
  };
  long long squareSum = 0;
  for (int r = 0; r < rows; r++) {
    for (int c = 0; c < rows; c++) {
      if (!isTree(r, c)) continue;
      for (int a = 1; a < rows; a++) {
        for (int b = 0; b < rows; b++) { // totally screwy vector addition thing
          if (isTree(r + a, c + b) && isTree(r + a - b, c + b + a) && isTree(r - b, c + a)) {
            squareSum++;
          }
        }
      }
    }
  }
  std::cout << squareSum << std::endl;
}
