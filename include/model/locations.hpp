#ifndef LOCATIONS_H
#define LOCATIONS_H

#include <string>
using namespace std;

class Locations {
private:
    string* locationNames;
    int* ticketCounts;      // number of tickets requested from each location
    int count;

public:
    Locations(int numberOfLocations);
    ~Locations();

    void setLocation(int id, const string& name);
    string getLocation(int id) const;

    void addTicket(int id);
    int getTicketCount(int id) const;

    int getCount() const;
};

#endif

/* in main function at the runtime there will only be 1 locations object
   that all other functions or operations use*/