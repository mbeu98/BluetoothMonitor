#pragma once
#include <windows.h>
#include <bluetoothapis.h>
#include <span>

#include "../utilities/DateTime.hpp"
#include "../utilities/Helperfunctions.hpp"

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
    bool isMember(const std::span<Connection>& list) const;



private:
    DateTime start;
    DateTime end;
    DateTime difference;
    BTH_ADDR adapterAddr;
    BTH_ADDR deviceAddr;


};
