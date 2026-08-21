#include "Helperfunctions.hpp"
#include <sstream>
#include <iomanip>
#include <iostream>

std::string convertBtAddrToStr(BTH_ADDR addr) {
    std::ostringstream oss;
    oss << std::hex << std::uppercase << std::setfill('0');
    for(int i = 5; i >= 0; i--){
        oss << std::setw(2) << (static_cast<int>((addr >> (i * 8)) & 0xFF));
        if(i > 0) oss << ":";
    }
    return oss.str();

}