#include "Ship.hpp"
#include <cstring>
#include <iostream>
#include <new>

static char* dupCString(const char* s) {
    if (!s) s = "";
    const std::size_t n = std::strlen(s);
    char* p = new (std::nothrow) char[n + 1];
    if (!p) return nullptr;
    std::memcpy(p, s, n + 1);
    return p;
}

Ship::Ship(const char* shipName, int shipSize)
    : name(nullptr), size(shipSize), hitsTaken(0)
{
    name = dupCString(shipName);
    if (!name) name = dupCString("Ship");
}

Ship::~Ship() {
    delete[] name;
    name = nullptr;
}

void Ship::takeHit() {
    ++hitsTaken;
    std::cout << name << " got hit!" << std::endl;
}

bool Ship::isSunk() const {
    return hitsTaken >= size;
}

Carrier::Carrier() : Ship("Carrier", 5) {}
Battleship::Battleship() : Ship("Battleship", 4) {}
Cruiser::Cruiser() : Ship("Cruiser", 3) {}
Submarine::Submarine() : Ship("Submarine", 3) {}
Destroyer::Destroyer() : Ship("Destroyer", 2) {}
