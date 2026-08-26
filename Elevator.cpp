#include <bits/stdc++.h>
using namespace std;

enum class Direction {
    UP,
    DOWN,
    IDLE
};

class Elevator {
private:
    int id;
    int currentFloor;
    Direction direction;
    queue<int> requests;

public:
    Elevator(int id, int currentFloor = 1)
        : id(id),
          currentFloor(currentFloor),
          direction(Direction::IDLE) {}

    int getId() {
        return id;
    }

    int getCurrentFloor() {
        return currentFloor;
    }

    Direction getDirection() {
        return direction;
    }

    void addRequest(int floor) {
        requests.push(floor);

        if (floor > currentFloor)
            direction = Direction::UP;
        else if (floor < currentFloor)
            direction = Direction::DOWN;
    }

    void move() {

        if (requests.empty()) {
            direction = Direction::IDLE;
            return;
        }

        int target = requests.front();

        if (currentFloor < target) {
            currentFloor++;
        }
        else if (currentFloor > target) {
            currentFloor--;
        }
        else {
            cout << "Elevator " << id
                 << " reached floor "
                 << currentFloor << endl;

            requests.pop();

            if (requests.empty()) {
                direction = Direction::IDLE;
            }
        }
    }

    void display() {

        cout << "Elevator " << id
             << " | Floor: " << currentFloor
             << " | Direction: ";

        if (direction == Direction::UP)
            cout << "UP";
        else if (direction == Direction::DOWN)
            cout << "DOWN";
        else
            cout << "IDLE";

        cout << endl;
    }
};


class ElevatorSystem {
private:
    vector<Elevator*> elevators;

public:

    void addElevator(Elevator* elevator) {
        elevators.push_back(elevator);
    }

    Elevator* findNearestElevator(int floor) {

        Elevator* best = nullptr;
        int minDistance = INT_MAX;

        for (Elevator* elevator : elevators) {

            int distance =
                abs(elevator->getCurrentFloor() - floor);

            if (distance < minDistance) {
                minDistance = distance;
                best = elevator;
            }
        }

        return best;
    }

    void request(int floor) {

        Elevator* elevator =
            findNearestElevator(floor);

        if (elevator == nullptr) {
            cout << "No elevator available\n";
            return;
        }

        cout << "Elevator "
             << elevator->getId()
             << " assigned to floor "
             << floor << endl;

        elevator->addRequest(floor);
    }

    void move() {

        for (Elevator* elevator : elevators) {
            elevator->move();
        }
    }

    void display() {

        for (Elevator* elevator : elevators) {
            elevator->display();
        }
    }
};


int main() {

    ElevatorSystem system;

    Elevator* e1 = new Elevator(1, 1);
    Elevator* e2 = new Elevator(2, 5);
    Elevator* e3 = new Elevator(3, 10);

    system.addElevator(e1);
    system.addElevator(e2);
    system.addElevator(e3);

    cout << "Initial Status:\n";
    system.display();

    // Request floor 7
    cout << "\nRequesting floor 7:\n";
    system.request(7);

    // Request floor 3
    cout << "\nRequesting floor 3:\n";
    system.request(3);

    // Move elevators
    cout << "\nMoving:\n";

    for (int i = 0; i < 8; i++) {
        system.move();
    }

    cout << "\nFinal Status:\n";
    system.display();

    delete e1;
    delete e2;
    delete e3;

    return 0;
}