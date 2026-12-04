#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int main() {
  std::vector<std::string> treeMap;
  std::string thisLine;
  std::ifstream input;
  input.open("input.txt");
  int gridSize = 0, squareSum = 0;
  while (std::getline(input, thisLine)) {
    treeMap.push_back(thisLine);
    gridSize++;
  }
  for (int row = 0; row < gridSize; row++) {
    for (int col = 0; col < gridSize; col++) {
      if (treeMap.at(row).at(col) == '#') {                             // hit a tree top left
        for (int colCheck = col + 1; colCheck < gridSize; colCheck++) { // check the rest of the row
          char topRight = treeMap.at(row).at(colCheck);
          char bottomLeft = (row + (colCheck - col) >= gridSize) ? '.' : treeMap.at(row + (colCheck - col)).at(col);
          char bottomRight = (row + (colCheck - col) >= gridSize) ? '.' : treeMap.at(row + (colCheck - col)).at(colCheck);
          if (topRight == '#' && bottomLeft == '#' && bottomRight == '#') {
            squareSum++;
          }
        }
      }
    }
  }
  std::cout << squareSum;
  return 0;
}
