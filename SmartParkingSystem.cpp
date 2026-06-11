
#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <ctime>
#include <iomanip>
#include <cmath>
#include <limits>
#include <cctype>
#include <sstream>

using namespace std;

string trim(const string& value) {
    size_t start = 0;
    while(start < value.size() && isspace(static_cast<unsigned char>(value[start])))
        start++;

    size_t end = value.size();
    while(end > start && isspace(static_cast<unsigned char>(value[end - 1])))
        end--;

    return value.substr(start, end - start);
}

string toUpper(string value) {
    for(size_t i = 0; i < value.size(); i++)
        value[i] = static_cast<char>(toupper(static_cast<unsigned char>(value[i])));
    return value;
}

string removeSpaces(const string& value) {
    string result;
    for(size_t i = 0; i < value.size(); i++)
        if(!isspace(static_cast<unsigned char>(value[i])))
            result += value[i];
    return result;
}

void clearInputLine() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

bool readLineInput(const string& prompt, string& value) {
    cout << prompt;
    if(!getline(cin, value)) {
        clearInputLine();
        return false;
    }

    value = trim(value);
    return !value.empty();
}

bool isValidPlate(const string& plate) {
    string normalized = toUpper(removeSpaces(plate));

    if(normalized.size() != 7)
        return false;

    for(int i = 0; i < 3; i++)
        if(!isalpha(static_cast<unsigned char>(normalized[i])))
            return false;

    for(int i = 3; i < 6; i++)
        if(!isdigit(static_cast<unsigned char>(normalized[i])))
            return false;

    if(!isalpha(static_cast<unsigned char>(normalized[6])))
        return false;

    return true;
}

string normalizePlate(const string& plate) {
    return toUpper(removeSpaces(plate));
}

bool isValidSlotID(const string& slotID) {
    if(slotID.size() < 2 || slotID.size() > 15)
        return false;

    for(size_t i = 0; i < slotID.size(); i++) {
        char c = slotID[i];
        if(!isalnum(static_cast<unsigned char>(c)) && c != '-')
            return false;
    }

    return true;
}

bool isValidZone(const string& zone) {
    if(zone.size() < 2 || zone.size() > 30)
        return false;

    for(size_t i = 0; i < zone.size(); i++) {
        char c = zone[i];
        if(!isalpha(static_cast<unsigned char>(c)) && c != ' ' && c != '-')
            return false;
    }

    return true;
}

bool isValidVehicleTypeInput(string& type) {
    type = toUpper(trim(type));

    if(type == "CAR") type = "Car";
    else if(type == "TRUCK") type = "Truck";
    else if(type == "MOTORCYCLE") type = "Motorcycle";

    return type == "Car" || type == "Truck" || type == "Motorcycle";
}

bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int daysInMonth(int year, int month) {
    static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if(month == 2 && isLeapYear(year))
        return 29;
    return days[month - 1];
}

bool isValidDate(int year, int month, int day) {
    if(year < 2000 || year > 2100)
        return false;
    if(month < 1 || month > 12)
        return false;
    if(day < 1 || day > daysInMonth(year, month))
        return false;
    return true;
}

bool readPositiveInt(const string& prompt, int minValue, int maxValue, int& value) {
    while(true) {
        cout << prompt;

        if(!(cin >> value)) {
            if(cin.eof())
                return false;

            cout << "Invalid number. Please try again.\n";
            clearInputLine();
            continue;
        }

        if(value >= minValue && value <= maxValue)
            return true;

        cout << "Value must be between " << minValue << " and " << maxValue << ".\n";
        clearInputLine();
    }
}

bool readDateTime(const string& prompt, time_t& outTime) {
    int year, month, day, hour, minute;

    cout << prompt << " (manual entry for testing)\n";

    if(!readPositiveInt("  Year (2000-2100): ", 2000, 2100, year))
        return false;
    if(!readPositiveInt("  Month (1-12): ", 1, 12, month))
        return false;
    if(!readPositiveInt("  Day (1-31): ", 1, 31, day))
        return false;

    if(!isValidDate(year, month, day)) {
        cout << "Invalid date. Check month/day combination.\n";
        return false;
    }

    if(!readPositiveInt("  Hour (0-23): ", 0, 23, hour))
        return false;
    if(!readPositiveInt("  Minute (0-59): ", 0, 59, minute))
        return false;

    tm timeInfo = {};
    timeInfo.tm_year = year - 1900;
    timeInfo.tm_mon = month - 1;
    timeInfo.tm_mday = day;
    timeInfo.tm_hour = hour;
    timeInfo.tm_min = minute;
    timeInfo.tm_sec = 0;
    timeInfo.tm_isdst = -1;

    outTime = mktime(&timeInfo);
    if(outTime == static_cast<time_t>(-1)) {
        cout << "Could not convert date/time. Please try again.\n";
        return false;
    }

    return true;
}

string formatDateTime(time_t value) {
    tm* localTime = localtime(&value);
    if(localTime == NULL)
        return "Invalid time";

    ostringstream output;
    output << put_time(localTime, "%Y-%m-%d %H:%M");
    return output.str();
}

class ParkingSlot {
private:
    string slotID;
    string vehicleType;
    string zone;
    bool occupied;
public:
    ParkingSlot() {}
    ParkingSlot(string id,string type,string z)
        : slotID(id), vehicleType(type), zone(z), occupied(false) {}

    string getSlotID() const { return slotID; }
    string getVehicleType() const { return vehicleType; }
    string getZone() const { return zone; }
    bool isOccupied() const { return occupied; }

    void setOccupied(bool value) { occupied = value; }
};

class Vehicle {
protected:
    string plateNumber;
    string vehicleType;
public:
    Vehicle() {}
    Vehicle(string p,string t):plateNumber(p),vehicleType(t){}
    virtual ~Vehicle(){}

    string getPlateNumber() const { return plateNumber; }
    string getVehicleType() const { return vehicleType; }

    virtual string getInfo() const {
        return plateNumber + " (" + vehicleType + ")";
    }
};

class Car : public Vehicle {
public:
    Car(string p):Vehicle(p,"Car"){}
};

class Truck : public Vehicle {
public:
    Truck(string p):Vehicle(p,"Truck"){}
};

class Motorcycle : public Vehicle {
public:
    Motorcycle(string p):Vehicle(p,"Motorcycle"){}
};

struct ParkingRecord {
    string plate;
    string type;
    string slotID;
    time_t entryTime;
};

struct Transaction {
    string plate;
    string type;
    string slotID;
    time_t entryTime;
    time_t exitTime;
    int hours;
    double rateUsed;
    double fee;
};

class ParkingManager {
private:
    vector<ParkingSlot> slots;
    map<string, ParkingRecord> parkedVehicles;
    vector<Transaction> history;
    map<string,double> rates;

public:
    ParkingManager() {
        rates["Motorcycle"] = 500;
        rates["Car"] = 1000;
        rates["Truck"] = 2000;
    }

    bool isValidVehicleType(string type) {
        return isValidVehicleTypeInput(type);
    }

    bool readValidatedPlate(const string& prompt, string& plate) {
        while(true) {
            if(!readLineInput(prompt, plate)) {
                cout << "Plate number is required.\n";
                continue;
            }

            if(isValidPlate(plate)) {
                plate = normalizePlate(plate);
                return true;
            }

            cout << "Invalid plate number. Use Rwanda format like RAB 123A (3 letters, 3 digits, 1 letter).\n";
        }
    }

    bool readValidatedVehicleType(const string& prompt, string& type) {
        while(true) {
            if(!readLineInput(prompt, type)) {
                cout << "Vehicle type is required.\n";
                continue;
            }

            if(isValidVehicleTypeInput(type))
                return true;

            cout << "Invalid vehicle type. Enter Car, Truck, or Motorcycle.\n";
        }
    }

    int findSlotIndex(string type) {
        for(size_t i=0;i<slots.size();i++) {
            if(slots[i].getVehicleType()==type && !slots[i].isOccupied())
                return (int)i;
        }
        return -1;
    }

    void addSlot() {
        string id,type,zone;

        while(true) {
            if(!readLineInput("Enter Slot ID (2-15 letters/numbers, hyphen allowed): ", id))
                continue;

            if(isValidSlotID(id))
                break;

            cout << "Invalid slot ID. Use 2-15 letters, numbers, or hyphens only.\n";
        }

        for(size_t i=0;i<slots.size();i++) {
            if(slots[i].getSlotID()==id) {
                cout<<"Slot ID already exists!\n";
                return;
            }
        }

        readValidatedVehicleType("Vehicle Type (Car/Truck/Motorcycle): ", type);

        while(true) {
            if(!readLineInput("Zone (letters/spaces only, 2-30 chars): ", zone))
                continue;

            if(isValidZone(zone))
                break;

            cout << "Invalid zone. Use letters, spaces, or hyphens only.\n";
        }

        slots.push_back(ParkingSlot(id,type,zone));
        cout<<"Parking slot added successfully.\n";
    }

    void registerEntry() {
        string plate,type;
        time_t entryTime;

        readValidatedPlate("Plate Number (e.g. RAB 123A): ", plate);

        if(parkedVehicles.find(plate)!=parkedVehicles.end()) {
            cout<<"Vehicle already parked.\n";
            return;
        }

        readValidatedVehicleType("Vehicle Type (Car/Truck/Motorcycle): ", type);

        int index=findSlotIndex(type);

        if(index==-1) {
            cout<<"No available slot for this vehicle type.\n";
            return;
        }

        while(true) {
            if(readDateTime("Enter entry date and time", entryTime)) {
                break;
            }
        }

        slots[index].setOccupied(true);

        ParkingRecord record;
        record.plate=plate;
        record.type=type;
        record.slotID=slots[index].getSlotID();
        record.entryTime=entryTime;

        parkedVehicles[plate]=record;

        cout<<"Vehicle parked successfully.\n";
        cout<<"Allocated Slot: "<<record.slotID<<endl;
        cout<<"Entry Time    : "<<formatDateTime(record.entryTime)<<endl;
    }

    void registerExit() {
        string plate;
        time_t exitTime;

        readValidatedPlate("Enter Plate Number: ", plate);

        if(parkedVehicles.find(plate)==parkedVehicles.end()) {
            cout<<"Vehicle not found in parked records.\n";
            return;
        }

        ParkingRecord record=parkedVehicles[plate];

        cout<<"Recorded entry time: "<<formatDateTime(record.entryTime)<<endl;

        while(true) {
            if(!readDateTime("Enter exit date and time", exitTime)) {
                continue;
            }

            if(difftime(exitTime, record.entryTime) <= 0) {
                cout<<"Exit time must be later than entry time. Please try again.\n";
                continue;
            }

            break;
        }

        double minutes=difftime(exitTime,record.entryTime)/60.0;
        int hours=(int)ceil(minutes/60.0);
        if(hours<1) hours=1;

        double rate=rates[record.type];
        double fee=hours*rate;

        for(size_t i=0;i<slots.size();i++) {
            if(slots[i].getSlotID()==record.slotID) {
                slots[i].setOccupied(false);
                break;
            }
        }

        Transaction t;
        t.plate=record.plate;
        t.type=record.type;
        t.slotID=record.slotID;
        t.entryTime=record.entryTime;
        t.exitTime=exitTime;
        t.hours=hours;
        t.rateUsed=rate;
        t.fee=fee;

        history.push_back(t);
        parkedVehicles.erase(plate);

        cout<<"\n===== PARKING RECEIPT =====\n";
        cout<<"Plate : "<<record.plate<<endl;
        cout<<"Type  : "<<record.type<<endl;
        cout<<"Entry : "<<formatDateTime(record.entryTime)<<endl;
        cout<<"Exit  : "<<formatDateTime(exitTime)<<endl;
        cout<<"Hours : "<<hours<<endl;
        cout<<"Rate  : "<<rate<<" RWF\n";
        cout<<"Fee   : "<<fee<<" RWF\n";
    }

    void updateRates() {
        string type;
        double rate;

        readValidatedVehicleType("Vehicle Type (Car/Truck/Motorcycle): ", type);

        cout<<"New Rate: ";

        while(!(cin>>rate) || rate<=0) {
            clearInputLine();
            cout<<"Enter a positive number: ";
        }
        clearInputLine();

        rates[type]=rate;
        cout<<"Rate updated successfully.\n";
    }

    void showAvailableSlots() {
        cout<<"\nAVAILABLE SLOTS\n";
        bool found=false;

        for(size_t i=0;i<slots.size();i++) {
            if(!slots[i].isOccupied()) {
                found=true;
                cout<<slots[i].getSlotID()
                    <<" | "<<slots[i].getVehicleType()
                    <<" | "<<slots[i].getZone()<<endl;
            }
        }

        if(!found)
            cout<<"No available slots.\n";
    }

    void showParkedVehicles() {
        cout<<"\nCURRENTLY PARKED VEHICLES\n";

        if(parkedVehicles.empty()) {
            cout<<"No vehicles parked.\n";
            return;
        }

        for(map<string,ParkingRecord>::iterator it=parkedVehicles.begin();
            it!=parkedVehicles.end(); ++it) {

            cout<<it->second.plate
                <<" | "<<it->second.type
                <<" | "<<it->second.slotID
                <<" | Entry: "<<formatDateTime(it->second.entryTime)<<endl;
        }
    }

    void showHistory() {
        cout<<"\nTRANSACTION HISTORY\n";

        if(history.empty()) {
            cout<<"No transactions available.\n";
            return;
        }

        for(size_t i=0;i<history.size();i++) {
            cout<<history[i].plate
                <<" | "<<history[i].type
                <<" | "<<history[i].hours<<" hrs"
                <<" | "<<history[i].fee<<" RWF\n";
        }
    }

    void showRevenue() {
        double total=0;

        for(size_t i=0;i<history.size();i++)
            total+=history[i].fee;

        cout<<"Total Revenue: "<<total<<" RWF\n";
    }

    void showRates() {
        cout<<"\nCURRENT RATES\n";
        cout<<"Motorcycle: "<<rates["Motorcycle"]<<" RWF/hr\n";
        cout<<"Car       : "<<rates["Car"]<<" RWF/hr\n";
        cout<<"Truck     : "<<rates["Truck"]<<" RWF/hr\n";
    }
};

int getChoice() {
    int choice;

    while(true) {
        cout<<"\nEnter Choice: ";

        if(!(cin>>choice)) {
            clearInputLine();
            cout<<"Invalid input! Please enter a valid choice (1-9).\n";
            continue;
        }

        clearInputLine();

        if(choice<1 || choice>9) {
            cout<<"Choice must be between 1 and 9.\n";
            continue;
        }

        return choice;
    }
}

int main() {
    ParkingManager manager;

    int choice;

    do {
        cout<<"\n====================================\n";
        cout<<" SMART PARKING MANAGEMENT SYSTEM\n";
        cout<<"====================================\n";
        cout<<"1. Configure Parking Slot\n";
        cout<<"2. Register Vehicle Entry\n";
        cout<<"3. Register Vehicle Exit\n";
        cout<<"4. Update Parking Prices\n";
        cout<<"5. View Available Slots\n";
        cout<<"6. View Parked Vehicles\n";
        cout<<"7. View Transaction History\n";
        cout<<"8. View Daily Revenue\n";
        cout<<"9. Exit\n";

        choice=getChoice();

        try {
            switch(choice) {
            case 1: manager.addSlot(); break;
            case 2: manager.registerEntry(); break;
            case 3: manager.registerExit(); break;
            case 4: manager.updateRates(); break;
            case 5: manager.showAvailableSlots(); break;
            case 6: manager.showParkedVehicles(); break;
            case 7: manager.showHistory(); break;
            case 8:
                manager.showRevenue();
                manager.showRates();
                break;
            case 9:
                cout<<"Thank you for using Smart Parking System.\n";
                break;
            }
        }
        catch(...) {
            cout<<"Unexpected error occurred. Program recovered safely.\n";
        }

    } while(choice!=9);

    return 0;
}
