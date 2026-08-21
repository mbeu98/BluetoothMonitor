#include "Device.hpp"
#include <string>
#include <utility>
#include "../utilities/Helperfunctions.hpp"


Device::Device(std::wstring name,BTH_ADDR deviceAddress, ULONG deviceClass,bool isRemembered,bool isAuthenticated, bool isConnected, SYSTEMTIME lastSeen, SYSTEMTIME lastUsed, BTH_ADDR adapterAddress){
    this->deviceName = std::move(name);
    this->deviceAddress = deviceAddress;
    this->adapterAddress = adapterAddress;
    this->deviceClass = deviceClass;
    this->isRemembered = isRemembered;
    this->isAuthenticated = isAuthenticated;
    this->isConnected = isConnected;

    DateTime lastSeenDateTime(lastSeen.wYear, lastSeen.wMonth, lastSeen.wDay, lastSeen.wHour, lastSeen.wMinute, lastSeen.wSecond, lastSeen.wMilliseconds);
    DateTime lastUsedDateTime(lastUsed.wYear, lastUsed.wMonth, lastUsed.wDay, lastUsed.wHour, lastUsed.wMinute, lastUsed.wSecond, lastUsed.wMilliseconds);

    this->lastSeen = lastSeenDateTime;
    this->lastUsed = lastUsedDateTime;

}

bool Device::getRememberedStatus() const{ return isRemembered; }
bool Device::getAuthenticatedStatus() const{ return isAuthenticated; }
bool Device::getConnectedStatus() const{ return isConnected; }
DateTime Device::getLastSeen() const{ return lastSeen; }
DateTime Device::getLastUsed() const{ return lastUsed; }
std::wstring Device::getName() const{ return deviceName; }
BTH_ADDR Device::getDeviceAddr() const{ return deviceAddress; }
BTH_ADDR Device::getAdapterAddr() const{ return adapterAddress; }
ULONG Device::getDeviceClass() const{ return deviceClass; }

void Device::print() {
    std::cout << "Adapter: " << convertBtAddrToStr(adapterAddress) << "\n";
    std::wcout << deviceName << "\n";
    std::cout << (isConnected ? "Connected" : "Disconnected") << "\n";
    std::cout << (isRemembered ? "Remembered" : "Not Remembered") << "\n";
    std::cout << (isAuthenticated ? "Authenticated" : "Not Authenticated") << "\n";
    std::cout << "Device: " << convertBtAddrToStr(deviceAddress) << "\n";
    std::cout << deviceClass << "\n";
    std::cout << "last seen: " << lastSeen.toString() << "\n";
    std::cout << "last used: " << lastUsed.toString() << "\n";

}