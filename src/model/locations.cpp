#include "model/locations.hpp"

// array ds

Locations::Locations(int numberOfLocations) {
    count = numberOfLocations;

    // leave index 0 not used so we can start at index 1 
    locationNames = new string[count + 1];

    ticketCounts = new int[count + 1];
    for (int i = 0; i <= count; i++) {
        ticketCounts[i] = 0;
    }
}

Locations::~Locations() {
    delete[] locationNames;
    delete[] ticketCounts;
<<<<<<< HEAD
}

void Locations::addTicket(int id) {
    if (id < 1 || id > count) {
        return;
    }

    ticketCounts[id]++;
}

int Locations::getTicketCount(int id) const {
    if (id < 1 || id > count) {
        return 0;
    }

    return ticketCounts[id];
=======
>>>>>>> 43d484fe499d0fdedc338c37a76cd730f5507eea
}

void Locations::setLocation(int id, const string& name) {
    if (id < 1 || id > count) {
        return;
    }

    locationNames[id] = name;
}

string Locations::getLocation(int id) const {
    if (id < 1 || id > count) {
        return "";
    }

    return locationNames[id];
}

void Locations::addTicket(int id) {
    if (id < 1 || id > count) {
        return;
    }

    ticketCounts[id]++;
}

int Locations::getTicketCount(int id) const {
    if (id < 1 || id > count) {
        return 0;
    }

    return ticketCounts[id];
}

int Locations::getCount() const {
    return count;
}
