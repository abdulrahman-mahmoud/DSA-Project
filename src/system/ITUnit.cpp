#include "system/ITUnit.hpp"

ITUnit::ITUnit(int numberOfST, int numberOfGT) {

    stCount = numberOfST;
    gtCount = numberOfGT;

    for (int i = 0; i < stCount; i++) {
        Technician* technician = new Technician(i + 1, "ST");
        allTechnicians.insert(technician);
        freeST.insert(technician);
    }

    for (int i = 0; i < gtCount; i++) {
        Technician* technician = new Technician(stCount + i + 1, "GT");
        allTechnicians.insert(technician);
        freeGT.insert(technician);
    }
}

Technician* ITUnit::getFreeST(){
    return freeST.remove();
};

Technician* ITUnit::getFreeGT(){
    return freeGT.remove();
};

int ITUnit::getFreeSTCount() const {
    return freeST.getCount();
}

int ITUnit::getFreeGTCount() const {
    return freeGT.getCount();
}

int ITUnit::getSTCount() const {
    return stCount;
}

int ITUnit::getGTCount() const {
    return gtCount;
}

int ITUnit::getTechnicianCount() const {
    return stCount + gtCount;
}

int ITUnit::getTotalBusyTime() const {
    return allTechnicians.getTotalBusyTime();
}

int ITUnit::getTechnicianBusyTime(int id) const {
    return allTechnicians.getBusyTimeByID(id);
}

void ITUnit::returnST(Technician* technician){
    freeST.insert(technician);
}

void ITUnit::returnGT(Technician* technician){
    freeGT.insert(technician);
}

WaitingNR* ITUnit::getWaitingNRList() {
    return &waitingNR;
}

WaitingSR* ITUnit::getWaitingSRList() {
    return &waitingSR;
}

WaitingUR* ITUnit::getWaitingURList() {
    return &waitingUR;
}

FreeTechnicianList* ITUnit::getFreeSTList() {
    return &freeST;
}

FreeTechnicianList* ITUnit::getFreeGTList() {
    return &freeGT;
}

// Waiting NR

void ITUnit::addWaitingNR(Request* request){
    waitingNR.enqueue(request);
}

Request* ITUnit::getWaitingNR(){
    Request* request = nullptr;
    waitingNR.dequeue(request);
    return request;
}

Request* ITUnit::cancelWaitingNR(int rid){
    Request* request = waitingNR.cancelByRID(rid);
    if (request != nullptr) {
        request->setStatus(CANCELLED);
    }
    return request;
}

int ITUnit::getWaitingNRCount() const{
    return waitingNR.getCount();
}

// Waiting SR

void ITUnit::addWaitingSR(Request* request){
    waitingSR.enqueue(request);
}

Request* ITUnit::getWaitingSR(){
    Request* request = nullptr;
    waitingSR.dequeue(request);
    return request;
}

int ITUnit::getWaitingSRCount() const{
    return waitingSR.getCount();
}

// Waiting UR

void ITUnit::addWaitingUR(Request* request){
    waitingUR.enqueue(request);
}

Request* ITUnit::getWaitingUR(){
    Request* request = nullptr;
    waitingUR.dequeue(request);
    return request;
}

int ITUnit::getWaitingURCount() const{
    return waitingUR.getCount();
}

int ITUnit::getDurationByPC(Queue<int>& serviceDuration, int pc) const {
    int count = serviceDuration.getCount();
    int duration = -1;

    for (int i = 1; i <= count; i++) {
        int value = 0;
        serviceDuration.dequeue(value);
        serviceDuration.enqueue(value);
        if (i == pc) {
            duration = value;
        }
    }

    return duration;
}

void ITUnit::assignTickets(WorkingTechs& working,
                           int currentTime,
                           Queue<int>& serviceDuration) {
    if (serviceDuration.isEmpty()) {
        return;
    }

    bool assignedAny = false;
    do {
        assignedAny = false;

        while (!waitingUR.isEmpty() && (!freeGT.isEmpty() || !freeST.isEmpty())) {
            Request* request = nullptr;
            waitingUR.dequeue(request);
            if (request == nullptr) {
                continue;
            }

            Technician* technician = nullptr;
            if (!freeGT.isEmpty()) {
                technician = freeGT.remove();
            } else {
                technician = freeST.remove();
            }
            if (technician == nullptr) {
                waitingUR.enqueue(request);
                break;
            }

            int duration = getDurationByPC(serviceDuration, request->getPC());
            request->setAT(currentTime);
            request->setST(currentTime);
            request->setFT(currentTime + duration);
            request->setTID(technician->getID());
            request->setStatus(IN_SERVICE);
            technician->assign(request);
            working.enqueue(technician);

            assignedAny = true;
        }

        // Specialist requests: FCFS, Specialist Technicians only.
        while (!waitingSR.isEmpty() && !freeST.isEmpty()) {
            Request* request = nullptr;
            waitingSR.dequeue(request);
            if (request == nullptr) {
                continue;
            }

            Technician* technician = freeST.remove();
            if (technician == nullptr) {
                waitingSR.enqueue(request);
                break;
            }

            int duration = getDurationByPC(serviceDuration, request->getPC());
            request->setAT(currentTime);
            request->setST(currentTime);
            request->setFT(currentTime + duration);
            request->setTID(technician->getID());
            request->setStatus(IN_SERVICE);
            technician->assign(request);
            working.enqueue(technician);

            assignedAny = true;
        }

        // Normal requests: FCFS, General Technicians only.
        while (!waitingNR.isEmpty() && !freeGT.isEmpty()) {
            Request* request = nullptr;
            waitingNR.dequeue(request);
            if (request == nullptr) {
                continue;
            }

            Technician* technician = freeGT.remove();
            if (technician == nullptr) {
                waitingNR.enqueue(request);
                break;
            }

            int duration = getDurationByPC(serviceDuration, request->getPC());
            request->setAT(currentTime);
            request->setST(currentTime);
            request->setFT(currentTime + duration);
            request->setTID(technician->getID());
            request->setStatus(IN_SERVICE);
            technician->assign(request);
            working.enqueue(technician);

            assignedAny = true;
        }
    } while (assignedAny);
}

Request* ITUnit::cancelInServiceNR(int rid, WorkingTechs& working, int currentTime) {
    WorkingTechs remaining;
    Technician* foundTechnician = nullptr;
    Technician* technician = nullptr;

    while (working.dequeue(technician)) {
        if (technician == nullptr) {
            continue;
        }

        Request* current = technician->getCurrentRequest();
        if (foundTechnician == nullptr &&
            current != nullptr &&
            current->getType() == NR &&
            current->getRID() == rid) {
            foundTechnician = technician;
        } else {
            remaining.enqueue(technician);
        }
    }

    while (remaining.dequeue(technician)) {
        working.enqueue(technician);
    }

    if (foundTechnician == nullptr) {
        return nullptr;
    }

    Request* request = foundTechnician->getCurrentRequest();
    int busyInterval = currentTime - request->getAT();
    if (busyInterval > 0) {
        foundTechnician->addBusyTime(busyInterval);
    }
    foundTechnician->cancelCurrentRequest();

    if (foundTechnician->isST()) {
        returnST(foundTechnician);
    } else {
        returnGT(foundTechnician);
    }

    return request;
}

Request* ITUnit::cancelNR(int rid, WorkingTechs& working, int currentTime) {
    Request* request = cancelWaitingNR(rid);
    if (request != nullptr) {
        return request;
    }
    return cancelInServiceNR(rid, working, currentTime);
}

ITUnit::~ITUnit() {
    Technician* technician = nullptr;
    while (allTechnicians.dequeue(technician)) {
        delete technician;
    }
}