#include "BluetoothDeviceScanner.hpp"


BluetoothDeviceScanner::BluetoothDeviceScanner(){
    deviceSearchParam_fReturnAuthenticated = true;
    deviceSearchParam_fReturnRemembered = true;
    deviceSearchParam_fReturnUnknown = true;
    deviceSearchParam_fReturnConnected = true;
    deviceSearchParam_fIssueInquiry = true;
    deviceSearchParam_cTimeoutMultiplier = 4;
}


/**
 *
 * @param hRadio the handle of an adapter
 * @param adapterAddress the bluetooth address of the adapter
 * @return vector with DeviceInfo objects that contain information about the devices of the adapter
 */
std::vector<Device> BluetoothDeviceScanner::scan(const HANDLE hRadio, const BTH_ADDR adapterAddress){
    std::vector<Device> devices;

    BLUETOOTH_DEVICE_SEARCH_PARAMS deviceSearchParams{};
    deviceSearchParams.dwSize = sizeof(deviceSearchParams);

    BLUETOOTH_DEVICE_INFO deviceInfoStruct = {};
    deviceInfoStruct.dwSize = sizeof(deviceInfoStruct);

    deviceSearchParams.fReturnAuthenticated = deviceSearchParam_fReturnAuthenticated;
    deviceSearchParams.fReturnRemembered = deviceSearchParam_fReturnRemembered;
    deviceSearchParams.fReturnUnknown = deviceSearchParam_fReturnUnknown;
    deviceSearchParams.fReturnConnected = deviceSearchParam_fReturnConnected;
    deviceSearchParams.fIssueInquiry = deviceSearchParam_fIssueInquiry;
    deviceSearchParams.cTimeoutMultiplier = deviceSearchParam_cTimeoutMultiplier;
    deviceSearchParams.hRadio = hRadio;

    HBLUETOOTH_DEVICE_FIND deviceFind = BluetoothFindFirstDevice(&deviceSearchParams,&deviceInfoStruct);

    if (deviceFind) {
        do {
            auto deviceInfo = createDeviceInfo(deviceInfoStruct,adapterAddress);
            devices.push_back(deviceInfo);
        }while (BluetoothFindNextDevice(deviceFind,&deviceInfoStruct));

        BluetoothFindDeviceClose(deviceFind);
    }

    return devices;

}


/**
 *
 * @param deviceInfoStruct The struct of a device which contains information
 * @return DeviceInfo that contains information of a device
 */
Device BluetoothDeviceScanner::createDeviceInfo(const BLUETOOTH_DEVICE_INFO& deviceInfoStruct,const BTH_ADDR adapterAddress){
    auto name = deviceInfoStruct.szName;
    auto address = deviceInfoStruct.Address.ullLong;
    auto deviceClass = deviceInfoStruct.ulClassofDevice;
    auto isRemembered = deviceInfoStruct.fRemembered;
    auto isAuthenticated = deviceInfoStruct.fAuthenticated;
    auto isConnected = deviceInfoStruct.fConnected;
    auto lastSeen = deviceInfoStruct.stLastSeen;
    auto lastUsed = deviceInfoStruct.stLastUsed;

    auto deviceInfo = Device(name,address,deviceClass,isRemembered,isAuthenticated,isConnected,lastSeen,lastUsed,adapterAddress);
    return deviceInfo;

}

/**
* Set the params of the DeviceSearchParams struct
*/
void BluetoothDeviceScanner::setDeviceSearchParams(const bool authenticated, const bool remembered, const bool unknown, const bool  connected, const bool issueInquiry, const int timeoutMultiplier){
  deviceSearchParam_fReturnAuthenticated = authenticated;
  deviceSearchParam_fReturnRemembered = remembered;
  deviceSearchParam_fReturnUnknown = unknown;
  deviceSearchParam_fReturnConnected = connected;
  deviceSearchParam_fIssueInquiry = issueInquiry;
  deviceSearchParam_cTimeoutMultiplier = timeoutMultiplier;
}

/**
* Set the timout multiplier -> how long to scan
*/
void BluetoothDeviceScanner::setTimeoutMultiplier(const int multiplier){ deviceSearchParam_cTimeoutMultiplier = multiplier; }
