#include <iostream>
#include <cstdint>
#include "Logger.hpp"

using namespace std;

int main() {
    uint8_t counter = 10;
    LOG_PRINT(Info, "El día de hoy se tienen: ", static_cast<unsigned>(counter));
    return 0;
}   