/*
it manges the it dep all , from Waiting NR SR UR and Techniacal 
*/

#ifndef ITUNIT
#define ITUNIT

#include "ds/queue.hpp"
#include "model/Technician.hpp"
#include "lists/FreeTechnicianList.hpp"
#include "lists/WaitingNR.hpp"
#include "lists/WaitingSR.hpp"
#include "lists/WaitingUR.hpp"
#include "lists/WorkingTechs.hpp"

class ITUnit {
private:

    FreeTechnicianList freeST;
    FreeTechnicianList freeGT;

    WaitingNR waitingNR;
    WaitingSR waitingSR;
    WaitingUR waitingUR;

    FreeTechnicianList allTechnicians;

    int stCount;
    int gtCount;

    int getDurationByPC(Queue<int>& serviceDuration, int pc) const;

public:

    ITUnit(int numberOfST, int numberOfGT);
    ITUnit(const ITUnit&) = delete;
    ITUnit& operator=(const ITUnit&) = delete;

    // Technician stuff
    Technician* getFreeST();
    Technician* getFreeGT();
    int getFreeSTCount() const;
    int getFreeGTCount() const;
    int getSTCount() const;
    int getGTCount() const;
    int getTechnicianCount() const;
    int getTotalBusyTime() const;
    int getTechnicianBusyTime(int id) const;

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

    // for UI and Organizer
    WaitingNR* getWaitingNRList();
    WaitingSR* getWaitingSRList();
    WaitingUR* getWaitingURList();
    FreeTechnicianList* getFreeSTList();
    FreeTechnicianList* getFreeGTList();

    // Assign tickets and cancelling
    void assignTickets(WorkingTechs& working,int currentTime,Queue<int>& serviceDuration);
    Request* cancelInServiceNR(int rid, WorkingTechs& working, int currentTime);
    Request* cancelNR(int rid, WorkingTechs& working, int currentTime);

    ~ITUnit();

};

#endif