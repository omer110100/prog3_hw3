#pragma once

class Ship {
protected:
    char* name;     // required: char*
    int size;
    int hitsTaken;

public:
    Ship(const char* shipName, int shipSize);
    virtual ~Ship();

    Ship(const Ship&) = delete;
    Ship& operator=(const Ship&) = delete;

    virtual void takeHit();   // prints "<ShipName> got hit!"
    bool isSunk() const;

    const char* getName() const { return name; }
    int getSize() const { return size; }
};

class Carrier : public Ship { public: Carrier(); };
class Battleship : public Ship { public: Battleship(); };
class Cruiser : public Ship { public: Cruiser(); };
class Submarine : public Ship { public: Submarine(); };
class Destroyer : public Ship { public: Destroyer(); };
