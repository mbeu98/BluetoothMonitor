#include "Connection.hpp"
#include <sstream>
#include <iomanip>
#include <iostream>


Connection::Connection(BTH_ADDR adapterId, BTH_ADDR deviceId, DateTime start, DateTime end){
    this->start = start;
    this->end = end;
    this->adapterId = adapterId;
    this->deviceId = deviceId;
    this->difference = DateTime(0,0,0,0,0,0,0);
}

DateTime Connection::getStart() const{
    return this->start;
}
DateTime Connection::getEnd() const{
    return this->end;
}
BTH_ADDR Connection::getAdapterId() const{
    return this->adapterId;
}
BTH_ADDR Connection::getDeviceId() const{
    return this->deviceId;
}

void Connection::setEndTime(DateTime timestamp){
    this->end = timestamp;
}

void Connection::calculateDifference(){
    this->difference = DateTime::difference(this->start, this->end);
}
