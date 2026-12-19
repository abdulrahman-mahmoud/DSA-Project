/*
it manges the it dep all , from Waiting NR SR UR and Techniacal 
*/

#ifndef ITUNIT
#define ITUNIT

#include "model/Technician.hpp"
#include "lists/FreeTechnicianList.hpp"
#include "lists/WaitingNR.hpp"
#include "lists/WaitingSR.hpp"
#include "lists/WaitingUR.hpp"

class ITUnit {
private:

    FreeTechnicianList freeST;
    FreeTechnicianList freeGT;

    WaitingNR waitingNR;
    WaitingSR waitingSR;
    WaitingUR waitingUR;

    Technician* technicians;

    int stCount;
    int gtCount;

public:

    ITUnit(int numberOfST, int numberOfGT);
    // Technician stuff
    Technician* getFreeST();
    Technician* getFreeGT();
    int getFreeSTCount() const;
    int getFreeGTCount() const;
    
    void returnST(Technician* technician);
    void returnGT(Technician* technician);

    // Tickets stuff 
    void addWaitingNR(Request* request);
    Request* getWaitingNR();
    Request* cancelWaitingNR(int rid);
    int getWaitingNRCount() const;

    void addWaitingSR(Request* request);
    Request* getWaitingSR();
    int getWaitingSRCount() const;

    void addWaitingUR(Request* request);
    Request* getWaitingUR();
    int getWaitingURCount() const;

    ~ITUnit();

};

#endif