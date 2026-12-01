#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <vector>

int main() {
  std::map<int, int> data;
  std::ifstream input;
  input.open("input.txt");

  std::string thisLine;
  while (std::getline(input, thisLine)) {
    int thisInt = std::stoi(thisLine);
    auto itr = data.find(thisInt);

    // if the element has not yet been seen, add it
    if (itr == data.end()) {
      data.insert({thisInt, 1});
    } else { // otherwise increment the count
      itr->second++;
    }
  }

  // code for the bottom 3 (part 2)
  int botMult = 1;
  for (int j = 0; j < 3; j++) {
    auto most = data.begin();
    auto itr = data.begin();

    while (itr != data.end()) {
      if (itr->second < most->second) {
        most = itr;
      }
      itr++;
    }
    std::cout << "the ID was: " << most->first << std::endl;
    botMult *= most->first;
    most->second = 1000; // nuke it
  }
  /*
    //code for the top 3
    int topMult = 1;
    for (int j = 0; j < 3; j++) {
      auto most = data.begin();
      auto itr = data.begin();

      while (itr != data.end()) {
        if (itr->second > most->second) {
          most = itr;
        }
        itr++;
      }
      std::cout << "the ID was: " << most->first << std::endl;
      topMult *= most->first;
      most->second = 0; // nuke it
    }
    // not 9663597 btw

  */

  std::cout << "bottom 3 multiplied together: " << botMult << std::endl;
  return 0;
}
