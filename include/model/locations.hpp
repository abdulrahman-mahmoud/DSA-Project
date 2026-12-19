#ifndef LOCATIONS_H
#define LOCATIONS_H

#include <string>
using namespace std;

class Locations {
private:
    string* locationNames;
<<<<<<< HEAD
    int* ticketCounts;      // number of tickets requested from each location
=======
    int* ticketCounts;
>>>>>>> 43d484fe499d0fdedc338c37a76cd730f5507eea
    int count;

public:
    Locations(int numberOfLocations);
    ~Locations();
    Locations(const Locations&) = delete;
    Locations& operator=(const Locations&) = delete;

    void setLocation(int id, const string& name);
    string getLocation(int id) const;

    void addTicket(int id);
    int getTicketCount(int id) const;

    int getCount() const;

    void addTicket(int id);
    int getTicketCount(int id) const;
};

#endif

/* in main function at the runtime there will only be 1 locations object
   that all other functions or operations use*/
