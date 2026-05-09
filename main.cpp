#include <iostream>
#include <string>
using namespace std;
class Vehicle {
private:
    int id;
    string name;
    static int total;      
public:
    Vehicle(int i = 0, string n = "") : id(i), name(n) { total++; }
    virtual ~Vehicle() { total--; }
    int getId() const { return id; }
    string getName() const { return name; }
    void setId(int i) { id = i; }
    void setName(string n) { name = n; }
    virtual void display() const {
        cout << "ID: " << id << ", Name: " << name;
    }
    static int getTotal() { return total; }
};
int Vehicle::total = 0;
class Car : public Vehicle {
private:
    string fuel;
public:
    Car(int i = 0, string n = "", string f = "") : Vehicle(i, n), fuel(f) {}
    string getFuel() const { return fuel; }
    void setFuel(string f) { fuel = f; }
    void display() const override {
        Vehicle::display();
        cout << ", Fuel: " << fuel;
    }
};
class ElectricCar : public Car {
private:
    int battery;
public:
    ElectricCar(int i = 0, string n = "", string f = "Electric", int b = 0)
        : Car(i, n, f), battery(b) {}
    int getBattery() const { return battery; }
    void setBattery(int b) { battery = b; }
    void display() const override {
        Car::display();
        cout << ", Battery: " << battery << "kWh";
    }
};
class Sedan : public Car {
public:
    Sedan(int i = 0, string n = "", string f = "") : Car(i, n, f) {}
    void display() const override {
        cout << "[Sedan] "; Car::display();
    }
};
class SUV : public Car {
public:
    SUV(int i = 0, string n = "", string f = "") : Car(i, n, f) {}
    void display() const override {
        cout << "[SUV] "; Car::display();
    }
};
class Aircraft {
private:
    int range;
public:
    Aircraft(int r = 0) : range(r) {}
    int getRange() const { return range; }
    void setRange(int r) { range = r; }
    void displayAircraft() const { cout << ", Range: " << range << "km"; }
};
class FlyingCar : public Car, public Aircraft {
public:
    FlyingCar(int i = 0, string n = "", string f = "", int r = 0)
        : Car(i, n, f), Aircraft(r) {}
    void display() const override {
        Car::display();
        displayAircraft();
    }
};
class VehicleRegistry {
private:
    Vehicle* list[100];
    int count;
public:
    VehicleRegistry() : count(0) {}
    ~VehicleRegistry() { for (int i = 0; i < count; i++) delete list[i]; }

    void add() {
        if (count >= 100) { cout << "Full!\n"; return; }
        int type;
        cout << "1.Car 2.ElectricCar 3.Sedan 4.SUV 5.FlyingCar: ";
        cin >> type;
        int id, bat, range;
        string name, fuel;
        cout << "ID: "; cin >> id;
        cout << "Name: "; cin >> name;
        switch (type) {
            case 1:
                cout << "Fuel: "; cin >> fuel;
                list[count++] = new Car(id, name, fuel);
                break;
            case 2:
                cout << "Battery (kWh): "; cin >> bat;
                list[count++] = new ElectricCar(id, name, "Electric", bat);
                break;
            case 3:
                cout << "Fuel: "; cin >> fuel;
                list[count++] = new Sedan(id, name, fuel);
                break;
            case 4:
                cout << "Fuel: "; cin >> fuel;
                list[count++] = new SUV(id, name, fuel);
                break;
            case 5:
                cout << "Fuel: "; cin >> fuel;
                cout << "Flight range (km): "; cin >> range;
                list[count++] = new FlyingCar(id, name, fuel, range);
                break;
            default: cout << "Invalid\n";
        }
        cout << "Added. Total vehicles: " << Vehicle::getTotal() << endl;
    }

    void displayAll() {
        if (count == 0) { cout << "No vehicles\n"; return; }
        for (int i = 0; i < count; i++) {
            list[i]->display();
            cout << endl;
        }
    }

    void search(int id) {
        for (int i = 0; i < count; i++)
            if (list[i]->getId() == id) {
                list[i]->display();
                cout << endl;
                return;
            }
        cout << "Not found\n";
    }
};

int main() {
    VehicleRegistry reg;
    int choice, id;
    do {
        cout << "\n1.Add 2.Display 3.Search 4.Exit: ";
        cin >> choice;
        switch (choice) {
            case 1: reg.add(); break;
            case 2: reg.displayAll(); break;
            case 3: cout << "Enter ID: "; cin >> id; reg.search(id); break;
            case 4: cout << "Bye\n"; break;
        }
    } while (choice != 4);
    return 0;
}