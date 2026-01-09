#include <bits/stdc++.h>
using namespace std;

enum VehicleType { BIKE, CAR, TRUCK };

class Vehicle {
public:
    VehicleType type;
    string license;
    Vehicle(VehicleType t, string l) : type(t), license(l) {}
    virtual ~Vehicle() {}
};

class Car : public Vehicle {
public:
    Car(string license) : Vehicle(CAR, license) {}
};

class ParkingSpot {
public:
    VehicleType type;
    bool isFree;
    Vehicle* vehicle;

    ParkingSpot(VehicleType t) : type(t), isFree(true), vehicle(nullptr) {}

    bool park(Vehicle* v) {
        if (isFree && v->type == type) {
            vehicle = v;
            isFree = false;
            return true;
        }
        return false;
    }

    void leave() {
        vehicle = nullptr;
        isFree = true;
    }
};

class ParkingLot {
    vector<ParkingSpot*> spots;
public:
    ParkingLot(vector<ParkingSpot*> s) : spots(s) {}

    bool parkVehicle(Vehicle* v) {
        for (auto s : spots)
            if (s->park(v)) return true;
        return false;
    }

    void unparkVehicle(Vehicle* v) {
        for (auto s : spots)
            if (s->vehicle == v) {
                s->leave();
                break;
            }
    }
};

int main() {
    ParkingSpot* s1 = new ParkingSpot(CAR);
    ParkingSpot* s2 = new ParkingSpot(CAR);
    ParkingLot lot({s1, s2});

    Car* c1 = new Car("A123");
    Car* c2 = new Car("B456");

    cout << lot.parkVehicle(c1) << endl;
    cout << lot.parkVehicle(c2) << endl;
    lot.unparkVehicle(c1);
    cout << lot.parkVehicle(c1) << endl;
}
