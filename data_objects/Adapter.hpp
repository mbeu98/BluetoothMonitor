#pragma once
//#include "Device.hpp"
#include <windows.h>
#include <bluetoothapis.h>
#include <string>

/**
* Holds information about a bluetooth adapter (radio)
*/
class Adapter {
public:
    Adapter(BTH_ADDR btAddr, const WCHAR* name, ULONG adapterClass, USHORT manufacturer, HANDLE adapterHandle);
    Adapter() = delete;
    ~Adapter() = default;
    [[nodiscard]] BTH_ADDR getAddr() const;
    [[nodiscard]] const WCHAR* getName() const;
    [[nodiscard]] ULONG getClass() const;
    [[nodiscard]] USHORT getManufacturer() const;
    [[nodiscard]] HANDLE getHandle() const;

    [[nodiscard]] std::string toString() const;
    void print() const ;

private:
    const BTH_ADDR btAddr;
    const WCHAR* name;
    const ULONG adapterClass;
    const USHORT manufacturer;
    HANDLE adapterHandle;
};



