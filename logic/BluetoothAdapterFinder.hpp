#pragma once
#include <iostream>
#include "../data_objects/Adapter.hpp"


/**
* Detects bluetooth adapters using windows api
*/
class BluetoothAdapterFinder {
public:
    BluetoothAdapterFinder() = default;
    ~BluetoothAdapterFinder() = default;
    std::vector<Adapter> findActiveAdapters();
private:
    Adapter createAdapterInfo(const HANDLE& hRadio);

};
