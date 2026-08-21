#include "BluetoothAdapterFinder.hpp"
#include <bluetoothapis.h>
#include <windows.h>
/**
 * Finds the enabled bluetooth adapters of the computer
 * @return a vector with the AdapterInfo of every adapter found
 */
std::vector<Adapter> BluetoothAdapterFinder::findActiveAdapters(){
    std::vector<Adapter> adapters;
    adapters.reserve(5);
    HANDLE hRadio = nullptr;
    BLUETOOTH_FIND_RADIO_PARAMS radioParams{};
    radioParams.dwSize = sizeof(radioParams);
    HBLUETOOTH_RADIO_FIND hFind = BluetoothFindFirstRadio(&radioParams,&hRadio);

    if (hFind) {
        do {
            auto adapter = createAdapterInfo(hRadio);
            adapters.emplace_back(adapter);
        }while (BluetoothFindNextRadio(hFind,&hRadio));
    }

    return adapters;
}

/**
 *
 * @param hRadio The handle of an adapter/radio
 * @return AdapterInfo that contains information of an adapter
 */
Adapter BluetoothAdapterFinder::createAdapterInfo(const HANDLE& hRadio){
    BLUETOOTH_RADIO_INFO radioInfo{};
    radioInfo.dwSize = sizeof(radioInfo);
    BluetoothGetRadioInfo(hRadio,&radioInfo);
    auto adapterInfo = Adapter(radioInfo.address.ullLong,radioInfo.szName,radioInfo.ulClassofDevice,radioInfo.manufacturer, hRadio);
    return adapterInfo;
}
