#include <iostream>
#include <string>
#include <cstring>

/*
add/control devices, turn on/off, track power consumption, number of devices (static)

devices:    uniqueID, name, type, powerConsumptionRating, status
            in a dynamic memory
*/

// using std::cout; using std::cin; using std::endl; using std::string;
using namespace std;

class SmartDevice{
    public:
        static inline int deviceCount;

        SmartDevice();
        SmartDevice(const char* deviceName, const char* deviceType, double devicePowerConsumption);
        SmartDevice(const SmartDevice&);    //name ve type için different dynamic memory allocation
        ~SmartDevice();                     // delete dynamic memory

        void operator=(const SmartDevice& in_object);

        void togglePower();
        void showStatus() const;
        int getUsageCount() const;
        static int getDeviceCount();    // static SADECE BURADA yazılır. Aşağıda implementasyonda yazılmaz! (Ln 115)
        char* getName() const;
        void setName(const char* newName);
    private:
        char* name;
        char* type;
        bool status;
        double powerConsumption;
        mutable int usageCount;
};

SmartDevice::SmartDevice() {
    // name = (char *)malloc(sizeof(char) * 11);
    // strcpy(name, "New Device");
    // type = (char *)malloc(sizeof(char) * 9);
    // strcpy(type, "New Type");

    // malloc() ve free() KULLANILMAZ! new ve delete[] önerilir.
    // C++'da new kullanılır. malloc C'den kalma. 
    // malloc boş bir arazi verir, new ise araziyi verip constructor çağırır (binayı diker.).
    name = new char[11];
    strcpy(name, "New Device");
    type = new char[9];
    strcpy(type, "New Type");
    status = false;
    usageCount = 0;
    powerConsumption = 0;
}

SmartDevice::SmartDevice(const char* deviceName, const char* deviceType, double devicePowerConsumption) {
    // name = (char *)malloc(strlen(deviceName) + 1);
    // strcpy(name, deviceName);
    // type = (char *)malloc(strlen(deviceType) + 1);
    // strcpy(type, deviceType);

    // deviceName ve deviceType ptr olduğu için sizeof() her zaman 4 veya 8 byte sonucunu verir.
    // Bu nedenle strlen(deviceName) kullanmak ZORUNLUDUR!
    name = new char[strlen(deviceName) + 1];
    strcpy(name, deviceName);
    type = new char[strlen(deviceType) + 1];
    strcpy(type, deviceType);
    powerConsumption = devicePowerConsumption;
    status = false;
    usageCount = 0;
};

SmartDevice::SmartDevice(const SmartDevice& in_device) {
    // name = (char *)malloc(strlen(in_device.name) + 1);  // in_device.getName() kullanmaya gerek yoktur.
    // strcpy(name, in_device.name);                       // private vs. sınıflar bazındadır, objeler bazında değil.
    // type = (char *)malloc(strlen(in_device.type) + 1);  // SmartDevice class'ının fonksiyonu, o Class'a ait 2 objenin 
    // strcpy(type, in_device.type);                       // private ögelerine erişebilir.
    
    name = new char[strlen(in_device.name) + 1];
    strcpy(name, in_device.name);
    type = new char[strlen(in_device.type) + 1];
    strcpy(type, in_device.type);
    status = in_device.status;
    powerConsumption = in_device.powerConsumption;
    usageCount = in_device.usageCount;
    // static değişkeni kopyalamaya gerek yok.
}

SmartDevice::~SmartDevice() {
    delete[] name;
    delete[] type;
}

void SmartDevice::operator=(const SmartDevice &in_object) {
    if (this == &in_object) {
        return;
    }

    delete[] name;
    delete[] type;

    name = new char[strlen(in_object.name) + 1];
    strcpy(name, in_object.name);
    type = new char[strlen(in_object.type) + 1];
    strcpy(type, in_object.type);
    status = in_object.status;
    powerConsumption = in_object.powerConsumption;
    usageCount = in_object.usageCount;
}

void SmartDevice::togglePower() {
    if (status) { 
        status = false;
    }
    else {
        status = true;
    }
}

void SmartDevice::showStatus() const {
    cout << "\nName: " << name << endl;
    cout << "Type: " << type << endl;
    cout << "Power Consumption: " << powerConsumption << "W" << endl;
    cout << "Status: " << ((status) ? "ON" : "OFF") << endl;
    usageCount++;
}

int SmartDevice::getUsageCount() const {
    return usageCount;
}

int SmartDevice::getDeviceCount() {     // ÇOK ÖNEMLİ: Burada static YAZMIYORUZ!
    return deviceCount;
}

char* SmartDevice::getName() const {
    return name;
}

void SmartDevice::setName(const char* newName) {
    if (name == newName) {
        return;
    }
    delete[] name;
    name = new char[strlen(newName) + 1];
    strcpy(name, newName);
}

class SmartHome {
    public:
        SmartHome(const char* HomeName, const int MaxDevices);
        ~SmartHome();
        void addDevice(SmartDevice &newDevice);
        bool removeDevice(const char* searchName);
        void showDevices() const;
    private:
        char* homeName;
        SmartDevice* devices;
        int deviceIndex;
        const int maxDevices;
};

SmartHome::SmartHome(const char* HomeName, const int MaxDevices) : maxDevices {MaxDevices} {
    homeName = new char[strlen(HomeName) + 1];
    strcpy(homeName, HomeName);
    devices = new SmartDevice[maxDevices];
    deviceIndex = 0;
}

SmartHome::~SmartHome() {
    delete[] homeName;
    delete[] devices;   // new ile oluşturduğumuz için array tutuyoruz. Array'in kendisi silmemiz yeterli.
                        // C++ her elemanın kendi destructor'unu çağıracaktır.
}

void SmartHome::addDevice(SmartDevice &newDevice) {
    if (deviceIndex < maxDevices) {
        devices[deviceIndex] = newDevice;
        deviceIndex++;
        cout << "The addition completed successfully." << endl;
        SmartDevice::deviceCount++;
    } else {
        cout << "Maximum device limit is reached." << endl;
    }
}

bool SmartHome::removeDevice(const char* searchName) {
    for (int i = 0; i < deviceIndex; i++) {
        if (!strcmp(devices[i].getName(),searchName)) {         // String'de strcmp zorunlu, == ile adresleri karşılaştırırsın.
            for (int j = i; j < deviceIndex-1; j++) {             // strcmp, eğer aynılarsa 0 döndürüyor. Başına ! koymak lazım.
                devices[j] = devices[j+1];         // Copy Assignment (=) Operator gerekli.
            }
            deviceIndex--;
            SmartDevice::deviceCount--;
            return true;
        }
    }
    return false;
}

void SmartHome::showDevices() const {
    for (int i=0; i < deviceIndex; i++) {
        devices[i].showStatus();
    }
}

int main() {
    SmartHome myHome{"My Home", 5};
    SmartDevice device1{"Living Room Light 1", "Smart Light", 10};
    SmartDevice device2{device1};
    device2.setName("Living Room Light 2");
    SmartDevice device3{"Bedroom AC", "Smart Thermostat", 1500};
    SmartDevice device4{"Front Door Cam", "Security Camera", 5};

    myHome.addDevice(device1);
    myHome.addDevice(device2);
    myHome.addDevice(device3);
    myHome.addDevice(device4);

    std::cout << "\n--- All Devices ---\n";
    std::cout << "Device count: " << SmartDevice::getDeviceCount() << "\n";
    myHome.showDevices();

    std::cout << "\n--- Removing a Device ---\n";
    if (myHome.removeDevice("Living Room Light 2")) {
        std::cout << "Removed: " << "Living Room Light 2" << "\n";
    }

    std::cout << "Device count: " << SmartDevice::getDeviceCount() << "\n";
    myHome.showDevices();

    return 0;
}