#include <chrono>
#include <string>
#include <iostream>
#include "LeaderRank.h"

int main(int argc, char* argv[]) {
#ifdef Benchmark
  for (std::string dir : {"tests/test1/", "tests/test2/", "tests/test3/"}) {
    auto start = std::chrono::steady_clock::now();
    GetLeaderRank(dir + "test.csv", dir + "result.csv", dir);
    auto end = std::chrono::steady_clock::now();
    std::cout << dir << " " << "Time Execution "
              << std::chrono::duration_cast<std::chrono::milliseconds>(end -
                                                                       start)
                     .count()
              << " ms" << std::endl;
  }
#else
  if (argc < 3) {
    std::cout << "No input or output file" << std::endl;
    return 0;
  }
  std::string input = argv[1];
  std::string output = argv[2];
  GetLeaderRank(input, output, "");
#endif
  return 0;
}