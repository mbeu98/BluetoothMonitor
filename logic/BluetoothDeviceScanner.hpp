#pragma once
#include <iostream>
#include "../data_objects/Device.hpp"
#include "../data_objects/Adapter.hpp"

class BluetoothDeviceScanner {
public:
    BluetoothDeviceScanner();
    ~BluetoothDeviceScanner() = default;
    void setDeviceSearchParams(const bool authenticated, const bool remembered, const bool unknown, const bool  connected, const bool issueInquiry, const int timeoutMultiplier);
    void setTimeoutMultiplier(const int multiplier);
    std::vector<Device> scan(const HANDLE hRadio, const BTH_ADDR adapterAddress);
private:
    bool deviceSearchParam_fReturnAuthenticated;
    bool deviceSearchParam_fReturnRemembered;
    bool deviceSearchParam_fReturnUnknown;
    bool deviceSearchParam_fReturnConnected;
    bool deviceSearchParam_fIssueInquiry;
    int deviceSearchParam_cTimeoutMultiplier;


    Device createDeviceInfo(const BLUETOOTH_DEVICE_INFO& deviceInfoStruct, const BTH_ADDR adapterAddress);


};
