#include<bits/stdc++.h>
using namespace std;
enum class VehicleType{
    BIKE,
    CAR,
    TRUCK
};
class Vehicle{
    protected:
    VehicleType type;
    string number;
    public:
    Vehicle(VehicleType t,string n){
        number=n;
        type=t;
    }
    virtual ~Vehicle(){}
    string getNumber() const{
        return number;
    }
    VehicleType getType() const{
        return type;
    }
};
class Bike:public Vehicle{
    public:
    Bike(string num):Vehicle(VehicleType::BIKE,num){}
};
class Car:public Vehicle{
    public:
    Car(string num):Vehicle(VehicleType::CAR,num){}
};
class Truck:public Vehicle{
    public:
    Truck(string num):Vehicle(VehicleType::TRUCK,num){}
};
enum class SpotType{
    BIKE,
    COMPACT,
    LARGE
};
class Spot{
    int spotId;
    Vehicle* v;
    SpotType type;
    public:
    Spot(int sId,SpotType t){
        spotId=sId,
        type=t;
        v=nullptr;
    }
    bool canPark(Vehicle* vh){
        if(v!=nullptr)return false;
        if(vh->getType()==VehicleType::BIKE &&
           type==SpotType::BIKE)
            return true;

        if(vh->getType()==VehicleType::CAR &&
           type==SpotType::COMPACT)
            return true;

        if(vh->getType()==VehicleType::TRUCK &&
           type==SpotType::LARGE)
            return true;
        return false;
    } 
    bool park(Vehicle *vh){
        if(!canPark(vh))return false;
        v=vh;
        return true;
    }
    void removeVehicle(){
        v=nullptr;
    } 
    bool isOccupied() const
    {
        return v!=nullptr;
    }

    SpotType getSpotType() const
    {
        return type;
    }

    int getId() const
    {
        return spotId;
    }

    Vehicle* getVehicle() const
    {
        return v;
    } 
};
class Ticket
{
    int ticketId;
    string vehicleNumber;
    int floorNumber;
    int spotId;
    time_t entryTime;
public:
    Ticket(int id,
           string vehicleNumber,
           int floor,
           int spot)
    {
        ticketId = id;

        this->vehicleNumber = vehicleNumber;

        floorNumber = floor;

        spotId = spot;

        entryTime = time(nullptr);
    }

    int getTicketId() const
    {
        return ticketId;
    }

    time_t getEntryTime() const
    {
        return entryTime;
    }

    int getFloor() const
    {
        return floorNumber;
    }

    int getSpot() const
    {
        return spotId;
    }
};
class ParkingFloor
{
    int floorNo;

    vector<Spot*> spots;

public:

    ParkingFloor(int floorNo)
    {
        this->floorNo = floorNo;
    }

    void addSpot(Spot* spot)
    {
        spots.push_back(spot);
    }

    int getFloorNo() const
    {
        return floorNo;
    }
        Spot* parkVehicle(Vehicle* vehicle)
    {
        for(auto spot : spots)
        {
            if(spot->park(vehicle))
                return spot;
        }

        return nullptr;
    }
        bool removeVehicle(string vehicleNo)
    {
        for(auto spot : spots)
        {
            Vehicle* v = spot->getVehicle();

            if(v && v->getNumber()==vehicleNo)
            {
                spot->removeVehicle();

                return true;
            }
        }

        return false;
    }
        void displayAvailableSpots()
    {
        cout << "Floor " << floorNo << "\n";

        for(auto spot : spots)
        {
            if(!spot->isOccupied())
            {
                cout << "Spot "
                     << spot->getId()
                     << " Available\n";
            }
        }
    }
};
class ParkingLot
{
    vector<ParkingFloor*> floors;

    int nextTicketId;

public:

    ParkingLot()
    {
        nextTicketId = 1;
    }
        void addFloor(ParkingFloor* floor)
    {
        floors.push_back(floor);
    }
        Ticket* parkVehicle(Vehicle* vehicle)
    {
        for(auto floor : floors)
        {
            Spot* spot =
                floor->parkVehicle(vehicle);

            if(spot)
            {
                return new Ticket(
                    nextTicketId++,
                    vehicle->getNumber(),
                    floor->getFloorNo(),
                    spot->getId()
                );
            }
        }

        return nullptr;
    }
        bool removeVehicle(string vehicleNo)
    {
        for(auto floor : floors)
        {
            if(floor->removeVehicle(vehicleNo))
                return true;
        }

        return false;
    }
        void displayAvailability()
    {
        for(auto floor : floors)
            floor->displayAvailableSpots();
    }
};
int main()
{
    ParkingLot lot;

    ParkingFloor* floor1 = new ParkingFloor(1);

    floor1->addSpot(
        new Spot(1, SpotType::BIKE));

    floor1->addSpot(
        new Spot(2, SpotType::COMPACT));

    floor1->addSpot(
        new Spot(3, SpotType::LARGE));

    lot.addFloor(floor1);

    Car car("TN01AB1234");

    Ticket* ticket = lot.parkVehicle(&car);

    if(ticket)
        cout<<"Car Parked\n";
    else
        cout<<"Parking Full\n";

    lot.displayAvailability();

    lot.removeVehicle(car.getNumber());

    cout<<"\nAfter Removal\n";

    lot.displayAvailability();
}
