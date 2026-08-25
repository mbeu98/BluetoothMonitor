#include "Connection.hpp"
#include <sstream>
#include <iomanip>
#include <iostream>
#include "../utilities/Helperfunctions.hpp"


Connection::Connection(BTH_ADDR adapterAddr, BTH_ADDR deviceAddr, DateTime start, DateTime end){
    this->start = start;
    this->end = end;
    this->adapterAddr = adapterAddr;
    this->deviceAddr = deviceAddr;
    this->difference = DateTime(0,0,0,0,0,0,0);
}

DateTime Connection::getStart() const{
    return this->start;
}
DateTime Connection::getEnd() const{
    return this->end;
}
BTH_ADDR Connection::getAdapterAddr() const{
    return this->adapterAddr;
}
BTH_ADDR Connection::getDeviceAddr() const{
    return this->deviceAddr;
}

void Connection::setEndTime(DateTime timestamp){
    this->end = timestamp;
}

void Connection::calculateDifference(){
    this->difference = DateTime::difference(this->start, this->end);
}

void Connection::print(){
  std::cout << "Connection: " << '\n';
  std::cout << "Adapter: " << convertBtAddrToStr(adapterAddr) << '\n';
  std::cout << "Device: " << convertBtAddrToStr(deviceAddr) << '\n';
  std::cout << "Start: " << start.toString() << '\n';
  std::cout << "End: " << end.toString() << '\n';
  std::cout << "Time: " << difference.toString() << '\n';
}

std::string Connection::toString() {
    std::stringstream stream;
    stream << "Connection: " << '\n';
    stream << "Adapter: " << convertBtAddrToStr(adapterAddr) << '\n';
    stream << "Device: " << convertBtAddrToStr(deviceAddr) << '\n';
    stream << "Start: " << start.toString() << '\n';
    stream << "End: " << end.toString() << '\n';
    stream << "Time: " << difference.toString() << '\n';

    return stream.str();
}

bool Connection::isMember(const std::span<Connection>& list) const {
    for (const Connection& connection : list) {
        if (connection.getAdapterAddr() == adapterAddr && connection.getDeviceAddr() == deviceAddr) {
            return true;
        }
    }
    return false;
}
