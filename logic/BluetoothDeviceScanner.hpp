#pragma once
#include <iostream>
#include "../data_objects/Device.hpp"
#include "../data_objects/Adapter.hpp"

class BluetoothDeviceScanner {
public:
    BluetoothDeviceScanner();
    ~BluetoothDeviceScanner() = default;
    void setDeviceSearchParams(bool authenticated, bool remembered, bool unknown, bool  connected, bool issueInquiry, int timeoutMultiplier);
    void setTimeoutMultiplier(int multiplier);
    std::vector<Device> scan(HANDLE hRadio, BTH_ADDR adapterAddress);
private:
    bool deviceSearchParam_fReturnAuthenticated;
    bool deviceSearchParam_fReturnRemembered;
    bool deviceSearchParam_fReturnUnknown;
    bool deviceSearchParam_fReturnConnected;
    bool deviceSearchParam_fIssueInquiry;
    int deviceSearchParam_cTimeoutMultiplier;


    Device createDeviceInfo(const BLUETOOTH_DEVICE_INFO& deviceInfoStruct, BTH_ADDR adapterAddress);


};
