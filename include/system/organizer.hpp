#ifndef ORGANIZER_H
#define ORGANIZER_H

#include <iostream>
#include "ds/queue.hpp"
#include "model/request.hpp"
#include "model/locations.hpp"
#include "system/ITUnit.hpp"
#include "lists/WorkingTechs.hpp"

using namespace std;

class Organizer {
private:
    // requests wait here until their QT minute
    Queue<Request*> pendingArrivals;
    Queue<Request*> CancelRequests;
    Queue<Request*> CompletedTickets;

    Queue<int> cancelRecordCT;
    Queue<int> cancelRecordRID; 

    ITUnit* itUnit;
    WorkingTechs workingTechs;

    // Simulation tracking
    int totalTickets;
    int finishedCount;
    int cancelledCount;
    int tick;

    // added by hassan for organizer loader
    Locations* locations;
    int* serviceDuration;
    char* problemCategory;
    int problemCount;

public:
    Organizer();
    ~Organizer();

    Organizer(const Organizer&) = delete;
    Organizer& operator=(const Organizer&) = delete;

    void addRequest(Request* req);
    void loadSampleData();
    void simulate(bool interactive = false);
    void printState() const;

    // organizer loader function added by hassan
    bool loadInputFile(const string& filename);

    // per-minute steps used by simulate
    void releaseArrivals(int currentTime);
    void processCancellations(int currentTime);
};

#endif
