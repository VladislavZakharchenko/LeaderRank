#include "LeaderRank.h"
#include <string>
#include <chrono>

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cout << "No input or output file" << std::endl;
        return 0;
    }
    std::string input = argv[1];
    std::string output = argv[2];
    GetLeaderRank(input, output, "");
    return 0;
}