#ifndef ORGANIZER_H
#define ORGANIZER_H

#include <iostream>
#include "ds/queue.hpp"
#include "model/request.hpp"
#include "model/locations.hpp"
#include "lists/WaitingNR.hpp"
#include "lists/WaitingSR.hpp"
#include "lists/WaitingUR.hpp"
#include "system/ITUnit.hpp"
#include "lists/WorkingTechs.hpp"

using namespace std;

class UI;

class Organizer {
private:
    Queue<Request*> allRequests;      // loaded requests, waiting for their arrival minute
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
    int requestNR;
    int requestSR;
    int requestUR;
    int tick;

    // added by hassan for organizer loader
    Locations* locations;
    int* serviceDuration;
    int problemCount;

    // one function for each step of the minute
    void processCompletions();
    void processArrivals();
    void processCancellations();
    bool allDone() const;

public:
    Organizer();
    ~Organizer();

    void addRequest(Request* req);
    void loadSampleData();
    bool simulate(bool interactive = false, UI* ui = nullptr,const string& outputFile = "");
    bool writeOutputFile(const string& filename);
    void printState() const;

    // organizer loader function added by hassan
    bool loadInputFile(const string& filename);
};

#endif
