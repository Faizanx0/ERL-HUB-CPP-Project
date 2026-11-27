#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <queue>
#include <iomanip>
#include <stdexcept>
#include <string>
#include <memory>
using namespace std;

// CIC-211 OOPS Project: Post-Earthquake Multi-Agency Emergency Relief Logistics Hub

namespace ReliefOps {
namespace Inventory {

class ReliefCargo {
    string name;
    int quantity;
    double weightPerUnit;
public:
    ReliefCargo(string n="Water", int q=0, double w=1.0)
        : name(n), quantity(q), weightPerUnit(w) {
        if(q < 0 || w < 0) throw invalid_argument("Invalid cargo quantity/weight");
    }
    const string& getName() const { return name; }
    int getQuantity() const { return quantity; }
    double totalWeight() const { return quantity * weightPerUnit; }
    ReliefCargo& operator+=(int amount) {
        if(amount < 0) throw invalid_argument("Restock amount cannot be negative");
        quantity += amount; return *this;
    }
    ReliefCargo& operator-=(int amount) {
        if(amount < 0 || amount > quantity) throw runtime_error("Insufficient stock");
        quantity -= amount; return *this;
    }
    bool operator==(const ReliefCargo& other) const {
        return name == other.name && quantity == other.quantity;
    }
    friend ostream& operator<<(ostream& out, const ReliefCargo& c) {
        return out << c.name << " | quantity: " << c.quantity
                   << " | total weight: " << c.totalWeight() << " kg";
    }
    friend istream& operator>>(istream& in, ReliefCargo& c) {
        return in >> c.name >> c.quantity >> c.weightPerUnit;
    }
};

class DistributionDepot {
    string depotName;
    unordered_map<string, ReliefCargo> stock;
public:
    static int depotCount;
    DistributionDepot(string n="Central Depot") : depotName(n) { ++depotCount; }
    void restock(const ReliefCargo& c) { stock[c.getName()] = c; }
    bool allocate(const string& item, int qty) {
        auto it = stock.find(item);
        if(it == stock.end() || it->second.getQuantity() < qty) return false;
        it->second -= qty; return true;
    }
    void showStock() const {
        cout << "\nDepot: " << depotName << "\n";
        for(const auto& p : stock) cout << "  " << p.second << "\n";
    }
    ReliefCargo& getCargo(const string& item) { return stock.at(item); }
};
int DistributionDepot::depotCount = 0;

} // Inventory

namespace Logistics {

inline double calculateDistance(double km) { return km < 0 ? 0 : km; }
inline double calculatePayload(double unitWeight, int quantity) {
    return unitWeight * quantity;
}

class IncidentCommander;

class Manifest {
    int* quantities;
    int size;
public:
    Manifest(int n=1) : size(n), quantities(new int[n]()) {}
    Manifest(const Manifest& m) : size(m.size), quantities(new int[m.size]) {
        for(int i=0;i<size;i++) quantities[i]=m.quantities[i];
    }
    Manifest& operator=(const Manifest& m) {
        if(this != &m) {
            int* temp = new int[m.size];
            for(int i=0;i<m.size;i++) temp[i]=m.quantities[i];
            delete[] quantities; quantities=temp; size=m.size;
        }
        return *this;
    }
    ~Manifest() { delete[] quantities; }
    int& operator[](int i) { return quantities[i]; }
    int getSize() const { return size; }
};

class GPSBeacon {
public:
    string location;
    GPSBeacon(string l="Relief Base") : location(l) {}
};
class EmergencyLifeSupportUnit {
public:
    bool operational;
    EmergencyLifeSupportUnit(bool ok=true) : operational(ok) {}
};

class VehicleIdentity {
protected:
    string vehicleId;
public:
    VehicleIdentity(string id="V-00") : vehicleId(id) {}
    virtual ~VehicleIdentity() {}
};

class ReliefVehicle : virtual public VehicleIdentity {
protected:
    double capacityKg;
    double fuel;
    Manifest manifest;
    GPSBeacon gps;                         // containership
    EmergencyLifeSupportUnit lifeSupport; // containership
    static int activeVehicles;
public:
    ReliefVehicle(string id="V-00", double cap=500, double f=100)
        : VehicleIdentity(id), capacityKg(cap), fuel(f), manifest(3),
          gps("Regional Hub"), lifeSupport(true) { ++activeVehicles; }
    virtual ~ReliefVehicle() { --activeVehicles; }
    virtual double evaluateRoute(double km) const = 0;
    virtual string type() const = 0;
    bool loadCargo(double kg) const { return kg <= capacityKg; }
    string getId() const { return vehicleId; }
    static int getActiveVehicles() { return activeVehicles; }
    void setFuel(double f) { fuel = f; }
    double getFuel() const { return fuel; }
};
int ReliefVehicle::activeVehicles = 0;

class GroundConvoy : virtual public ReliefVehicle {
public:
    GroundConvoy(string id="TR-01", double cap=3000, double f=100)
        : VehicleIdentity(id), ReliefVehicle(id,cap,f) {}
    double evaluateRoute(double km) const override {
        if(fuel <= 0) throw runtime_error("Fuel depletion: truck cannot move");
        return calculateDistance(km) * 1.0;
    }
    string type() const override { return "Ground truck"; }
};
class AerialTransport : virtual public ReliefVehicle {
public:
    AerialTransport(string id="HE-01", double cap=500, double f=100)
        : VehicleIdentity(id), ReliefVehicle(id,cap,f) {}
    double evaluateRoute(double km) const override {
        if(fuel <= 0) throw runtime_error("Fuel depletion: helicopter cannot fly");
        return calculateDistance(km) * 0.45;
    }
    string type() const override { return "Medical helicopter"; }
};
class AmphibiousCraft : virtual public ReliefVehicle {
public:
    AmphibiousCraft(string id="BT-01", double cap=1200, double f=100)
        : VehicleIdentity(id), ReliefVehicle(id,cap,f) {}
    double evaluateRoute(double km) const override {
        if(fuel <= 0) throw runtime_error("Fuel depletion: boat cannot travel");
        return calculateDistance(km) * 1.4;
    }
    string type() const override { return "Amphibious boat"; }
};

// Hybrid demonstrates the diamond structure and virtual inheritance.
class HybridMedicalVehicle : public AerialTransport, public AmphibiousCraft {
public:
    HybridMedicalVehicle(string id="HY-01")
        : VehicleIdentity(id), ReliefVehicle(id,1800,100),
          AerialTransport(id,1800,100), AmphibiousCraft(id,1800,100) {}
    double evaluateRoute(double km) const override {
        if(fuel <= 0) throw runtime_error("Fuel depletion in hybrid vehicle");
        return calculateDistance(km) * 0.8;
    }
    string type() const override { return "Hybrid medical vehicle"; }
};

class IncidentCommander {
public:
    void emergencyFuelOverride(ReliefVehicle& v, double newFuel) {
        // Authorized emergency override; normal access is through public operations.
        v.setFuel(newFuel);
    }
};

struct UrgencyFirst {
    bool operator()(const pair<int,string>& a, const pair<int,string>& b) const {
        return a.first < b.first; // larger priority number first
    }
};

template<class T>
class PriorityDispatchQueue {
    priority_queue<T, vector<T>, UrgencyFirst> tasks;
public:
    void push(const T& item) { tasks.push(item); }
    bool empty() const { return tasks.empty(); }
    T pop() {
        if(tasks.empty()) throw runtime_error("Dispatch queue is empty");
        T item=tasks.top(); tasks.pop(); return item;
    }
};

inline ostream& tableRow(ostream& out) {
    return out << left << setw(18);
}
} // Logistics
} // ReliefOps

class CargoOverweightException : public exception {
public: const char* what() const noexcept override { return "Cargo exceeds vehicle capacity."; }
};
class FuelDepletionException : public exception {
public: const char* what() const noexcept override { return "Vehicle fuel is insufficient."; }
};
class DamagedCorridorException : public exception {
public: const char* what() const noexcept override { return "Route corridor is reported damaged."; }
};

// Overloaded allocation: volume-based and urgent medical allocation.
void allocateSupplies(ReliefOps::Inventory::DistributionDepot& depot,
                      const string& item, int quantity) {
    if(!depot.allocate(item, quantity)) throw runtime_error("Not enough stock for allocation.");
    cout << "Allocated " << quantity << " units of " << item << ".\n";
}
void allocateSupplies(ReliefOps::Inventory::DistributionDepot& depot,
                      const string& item, int quantity, int medicalPriority) {
    if(medicalPriority >= 8) cout << "URGENT MEDICAL TRIAGE (priority " << medicalPriority << "): ";
    allocateSupplies(depot, item, quantity);
}

void saveIncident(const string& record) {
    // Append a binary record; remember old position and roll back on write failure.
    fstream file("dispatch.dat", ios::in | ios::out | ios::binary);
    if(!file) {
        ofstream create("dispatch.dat", ios::binary);
        create.close();
        file.open("dispatch.dat", ios::in | ios::out | ios::binary);
    }
    file.seekp(0, ios::end);
    streampos oldPos = file.tellp();
    unsigned int len = static_cast<unsigned int>(record.size());
    file.write(reinterpret_cast<const char*>(&len), sizeof(len));
    file.write(record.data(), len);
    if(!file) {
        file.clear(); file.seekp(oldPos); file.flush();
        throw runtime_error("Incident log write failed; rollback attempted.");
    }
    file.flush();
    file.close();
}
void viewIncidents() {
    ifstream file("dispatch.dat", ios::binary);
    if(!file) { cout << "No saved dispatch records yet.\n"; return; }
    cout << "\n--- Saved Dispatch Records ---\n";
    while(true) {
        unsigned int len=0;
        file.read(reinterpret_cast<char*>(&len), sizeof(len));
        if(!file) break;
        if(len > 100000) { cout << "Invalid log record.\n"; break; }
        string record(len, '\0');
        file.read(&record[0], len);
        if(!file) break;
        cout << record << "\n";
    }
}

struct MissionPriority {
    bool operator()(const pair<int,string>& a, const pair<int,string>& b) const {
        return a.first > b.first;
    }
};

int main() {
    using namespace ReliefOps::Inventory;
    using namespace ReliefOps::Logistics;

    DistributionDepot depot("North Relief Depot");
    depot.restock(ReliefCargo("Water", 500, 1.0));
    depot.restock(ReliefCargo("Food", 300, 0.8));
    depot.restock(ReliefCargo("Medicine", 100, 0.2));
    depot.restock(ReliefCargo("Blankets", 200, 1.5));

    vector<unique_ptr<ReliefVehicle>> fleet;
    fleet.push_back(unique_ptr<ReliefVehicle>(new GroundConvoy("TR-101",3000,100)));
    fleet.push_back(unique_ptr<ReliefVehicle>(new AerialTransport("HE-202",500,90)));
    fleet.push_back(unique_ptr<ReliefVehicle>(new AmphibiousCraft("BT-303",1200,85)));
    fleet.push_back(unique_ptr<ReliefVehicle>(new HybridMedicalVehicle("HY-404")));

    vector<pair<int,string>> missions;
    missions.push_back({10,"Emergency medicine delivery"});
    missions.push_back({6,"Food and water distribution"});
    missions.push_back({8,"Search and rescue support"});
    sort(missions.begin(), missions.end(), UrgencyFirst());

    int choice=0;
    do {
        cout << "\n========== ERL-HUB ==========\n"
             << "1. View inventory\n2. Restock inventory\n3. Allocate supplies\n"
             << "4. View vehicles\n5. Dispatch a vehicle\n6. View saved mission logs\n"
             << "7. View system statistics\n0. Exit\nChoice: ";
        if(!(cin >> choice)) { cin.clear(); cin.ignore(10000,'\n'); choice=-1; }
        try {
            if(choice==1) depot.showStock();
            else if(choice==2) {
                string item; int qty;
                cout << "Item name (one word): "; cin >> item;
                cout << "Quantity to add: "; cin >> qty;
                if(qty < 0) throw invalid_argument("Quantity cannot be negative.");
                try { depot.getCargo(item) += qty; }
                catch(const out_of_range&) { depot.restock(ReliefCargo(item,qty,1.0)); }
                cout << "Inventory updated.\n";
            }
            else if(choice==3) {
                string item; int qty, priority;
                cout << "Item (Water/Food/Medicine/Blankets): "; cin >> item;
                cout << "Quantity: "; cin >> qty;
                cout << "Priority (1-10): "; cin >> priority;
                if(qty<=0) throw invalid_argument("Quantity must be positive.");
                allocateSupplies(depot,item,qty,priority);
            }
            else if(choice==4) {
                cout << "\nVehicle fleet:\n";
                for(const auto& v : fleet)
                    cout << v->getId() << " | " << v->type() << "\n";
            }
            else if(choice==5) {
                int index; double km, cargo;
                cout << "Vehicle index (0-" << fleet.size()-1 << "): "; cin >> index;
                if(index<0 || index>=static_cast<int>(fleet.size())) throw out_of_range("Invalid vehicle index.");
                cout << "Route distance (km): "; cin >> km;
                cout << "Cargo weight (kg): "; cin >> cargo;
                if(km < 0 || cargo < 0) throw invalid_argument("Distance and cargo must be non-negative.");
                if(!fleet[index]->loadCargo(cargo)) throw CargoOverweightException();
                double time=fleet[index]->evaluateRoute(km);
                string record=fleet[index]->getId()+" | "+fleet[index]->type()+
                    " | "+to_string(km)+" km | "+to_string(cargo)+" kg | route score "+to_string(time);
                saveIncident(record);
                cout << "DISPATCH SUCCESSFUL!\n" << record << "\n";
            }
            else if(choice==6) viewIncidents();
            else if(choice==7) {
                cout << "Active depots: " << DistributionDepot::depotCount << "\n";
                cout << "Active vehicles: " << ReliefVehicle::getActiveVehicles() << "\n";
                cout << "Distance utility example (km): " << calculateDistance(25) << "\n";
                cout << "Payload utility example (kg): " << calculatePayload(1.0,50) << "\n";
                cout << "Priority mission queue (highest first):\n";
                PriorityDispatchQueue<pair<int,string>> q;
                for(const auto& m : missions) q.push(m);
                while(!q.empty()) { auto m=q.pop(); cout << m.first << " - " << m.second << "\n"; }
            }
            else if(choice==0) cout << "Thank you. Relief operations closed.\n";
            else cout << "Invalid choice. Please try again.\n";
        } catch(const exception& e) {
            cout << "OPERATION ERROR: " << e.what() << "\n";
        }
    } while(choice != 0);
    return 0;
}
