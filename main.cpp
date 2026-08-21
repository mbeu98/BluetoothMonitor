#include <iostream>
#include "logic/BluetoothAdapterFinder.hpp"
int main() {
    BluetoothAdapterFinder finder;
    const auto adapters = finder.findActiveAdapters();
    for (auto adapter : adapters) {
        adapter.print();
    }
    return 0;
}