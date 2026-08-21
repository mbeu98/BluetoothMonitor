#pragma once
#include "../utilities/DateTime.hpp"
#include <windows.h>
#include <bluetoothapis.h>
#include <string>
class Device {
public:
    Device(std::wstring name,BTH_ADDR deviceAddress, ULONG deviceClass,bool isRemembered,bool isAuthenticated, bool isConnected, SYSTEMTIME lastSeen, SYSTEMTIME lastUsed, BTH_ADDR adapterAddress);
    ~Device() = default;
    [[nodiscard]] bool getConnectedStatus() const;
    [[nodiscard]] bool getRememberedStatus() const;
    [[nodiscard]] bool getAuthenticatedStatus() const;
    [[nodiscard]] DateTime getLastSeen() const;
    [[nodiscard]] DateTime getLastUsed() const;
    [[nodiscard]] std::wstring getName() const;
    [[nodiscard]] BTH_ADDR getDeviceAddr() const;
    [[nodiscard]] BTH_ADDR getAdapterAddr() const;
    [[nodiscard]] ULONG getDeviceClass() const;

    void print();
private:
    std::wstring deviceName;
    BTH_ADDR deviceAddress;
    BTH_ADDR adapterAddress;
    ULONG deviceClass;
    bool isRemembered;
    bool isAuthenticated;
    bool isConnected;
    DateTime lastSeen;
    DateTime lastUsed;
};
