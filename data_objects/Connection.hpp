#pragma once
#include <bluetoothapis.h>
#include "../utilities/DateTime.hpp"

class Connection {
public:
    Connection(BTH_ADDR adapterId, BTH_ADDR deviceId, DateTime start, DateTime end);
    Connection() = delete;
    ~Connection() = default;
    [[nodiscard]] DateTime getStart() const;
    [[nodiscard]] DateTime getEnd() const;
    [[nodiscard]] BTH_ADDR getAdapterId() const;
    [[nodiscard]] BTH_ADDR getDeviceId() const;

    void setEndTime(DateTime timestamp);
    void calculateDifference();

private:
    DateTime start;
    DateTime end;
    DateTime difference;
    BTH_ADDR adapterId;
    BTH_ADDR deviceId;


};
