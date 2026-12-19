#ifndef LOCATIONS_H
#define LOCATIONS_H

#include <string>
using namespace std;

class Locations {
private:
    string* locationNames;
    int* ticketCounts;
    int count;

public:
    Locations(int numberOfLocations);
    ~Locations();
    Locations(const Locations&) = delete;
    Locations& operator=(const Locations&) = delete;

    void setLocation(int id, const string& name);
    string getLocation(int id) const;

    int getCount() const;

    // per-location ticket counts (used by the output statistics)
    void addTicket(int id);
    int getTicketCount(int id) const;
};

#endif

/* in main function at the runtime there will only be 1 locations object
   that all other functions or operations use*/
