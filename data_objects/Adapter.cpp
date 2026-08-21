#include "Adapter.hpp"
Adapter::Adapter(BTH_ADDR  btAddr, const WCHAR* name, ULONG adapterClass, USHORT manufacturer, HANDLE adapterHandle) : btAddr(btAddr), name(name), adapterClass(adapterClass), manufacturer(manufacturer), adapterHandle(adapterHandle) {}

BTH_ADDR  Adapter::getAddr() const{return btAddr;}
const WCHAR* Adapter::getName() const{return name;}
ULONG Adapter::getClass() const{return adapterClass;}
USHORT Adapter::getManufacturer() const{return manufacturer;}
HANDLE Adapter::getHandle() const{return adapterHandle;}



 std::string Adapter::toString() const {
     return std::string{};
 }

