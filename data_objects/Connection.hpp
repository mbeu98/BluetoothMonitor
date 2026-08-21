#pragma once
#include <windows.h>
#include <bluetoothapis.h>
#include "../utilities/DateTime.hpp"

class Connection {
public:
    Connection(BTH_ADDR adapterAddr, BTH_ADDR deviceAddr, DateTime start, DateTime end);
    Connection() = delete;
    ~Connection() = default;
    [[nodiscard]] DateTime getStart() const;
    [[nodiscard]] DateTime getEnd() const;
    [[nodiscard]] BTH_ADDR getAdapterAddr() const;
    [[nodiscard]] BTH_ADDR getDeviceAddr() const;

    void setEndTime(DateTime timestamp);
    void calculateDifference();

    void print();
    std::string toString();

private:
    DateTime start;
    DateTime end;
    DateTime difference;
    BTH_ADDR adapterAddr;
    BTH_ADDR deviceAddr;


};
