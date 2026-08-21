cmake_minimum_required(VERSION 3.30)
project(BluetoothMonitor)

set(CMAKE_CXX_STANDARD 26)

add_executable(BluetoothMonitor data_objects/Adapter.cpp logic/BluetoothAdapterFinder.cpp main.cpp)

target_link_libraries(BluetoothMonitor PRIVATE Bthprops)
