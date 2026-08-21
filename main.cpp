#include <algorithm>
#include "logic/BluetoothAdapterFinder.hpp"
#include "logic/BluetoothDeviceScanner.hpp"
int main() {
    BluetoothAdapterFinder finder;
    BluetoothDeviceScanner deviceScanner;

    std::vector<Adapter> adapters = finder.findActiveAdapters();
    std::vector<Device> allDevices;

    for (auto adapter : adapters) {
        auto devices = deviceScanner.scan(adapter.getHandle(),adapter.getAddr());
        allDevices.insert(allDevices.end(), devices.begin(), devices.end());
    }
    std::ranges::for_each(allDevices, [](Device& device) {device.print();});
    return 0;
}