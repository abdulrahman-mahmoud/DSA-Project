#include "system/organizer.hpp"
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <string>

Organizer::Organizer() {
    totalTickets   = 0;
    finishedCount  = 0;
    cancelledCount = 0;
    tick       = 0;
    srand(0);
    itUnit = nullptr;
    locations = nullptr;
    serviceDuration = nullptr;
    problemCategory = nullptr;
    problemCount = 0;
}

Organizer::~Organizer() {
    Request* req = nullptr;
    while (pendingArrivals.dequeue(req))  { delete req; }
    while (CompletedTickets.dequeue(req)) { delete req; }
    while (CancelRequests.dequeue(req))   { delete req; }

    if (itUnit != nullptr) {
        while ((req = itUnit->getWaitingUR()) != nullptr) { delete req; }
        while ((req = itUnit->getWaitingSR()) != nullptr) { delete req; }
        while ((req = itUnit->getWaitingNR()) != nullptr) { delete req; }
    }

    // requests still in service belong to the working technicians
    Technician* tech = nullptr;
    while (workingTechs.dequeue(tech)) {
        if (tech != nullptr) {
            delete tech->getCurrentRequest();
        }
    }

    delete itUnit;
    delete locations;
    delete[] serviceDuration;
    delete[] problemCategory;
}

void Organizer::addRequest(Request* req) {
    if (req == nullptr) return;

    pendingArrivals.enqueue(req);
    totalTickets++;

    if (locations != nullptr) {
        locations->addTicket(req->getLID());
    }
}

void Organizer::loadSampleData() {
    addRequest(new Request(101, 1, 1, 10, SR, 0));
    addRequest(new Request(102, 1, 2, 15, NR, 0));
    addRequest(new Request(103, 2, 1, 20, UR, 3));
    addRequest(new Request(104, 2, 3, 25, SR, 0));
    addRequest(new Request(105, 3, 2, 10, NR, 0));
}

bool Organizer::loadInputFile(const string& filename) {
    ifstream in(filename.c_str());
    if (!in) return false;

    int L;
    in >> L;
    locations = new Locations(L);
    for (int i = 1; i <= L; i++) {
        string name;
        in >> name;
        locations->setLocation(i, name);
    }

    in >> problemCount;
    serviceDuration = new int[problemCount + 1];
    problemCategory = new char[problemCount + 1];
    serviceDuration[0] = 0;
    problemCategory[0] = ' ';
    for (int i = 1; i <= problemCount; i++) {
        char cat;
        int dur;
        in >> cat >> dur;
        problemCategory[i] = cat;
        serviceDuration[i] = dur;
    }

    int stCount, gtCount;
    in >> stCount >> gtCount;
    delete itUnit;
    itUnit = new ITUnit(stCount, gtCount);

    // every request is created once and waits in pendingArrivals until its QT
    int R;
    in >> R;
    for (int i = 0; i < R; i++) {
        string type;
        in >> type;
        if (type == "NR" || type == "SR") {
            int qt, rid, lid, pc;
            in >> qt >> rid >> lid >> pc;
            RequestType t = (type == "SR") ? SR : NR;
            addRequest(new Request(rid, qt, lid, pc, t, 0));
        } else if (type == "UR") {
            int qt, rid, lid, pc, pr;
            in >> qt >> rid >> lid >> pc >> pr;
            addRequest(new Request(rid, qt, lid, pc, UR, pr));
        }
    }

    int C;
    in >> C;
    for (int i = 0; i < C; i++) {
        int ct, rid;
        in >> ct >> rid;
        cancelRecordCT.enqueue(ct);
        cancelRecordRID.enqueue(rid);
    }

    return true;
}

// moves requests with QT <= currentTime into the ITUnit waiting lists
void Organizer::releaseArrivals(int currentTime) {
    if (itUnit == nullptr) return;

    Request* req = nullptr;
    while (pendingArrivals.peek(req) && req->getQT() <= currentTime) {
        pendingArrivals.dequeue(req);

        if (req->getType() == SR) {
            itUnit->addWaitingSR(req);
        } else if (req->getType() == UR) {
            itUnit->addWaitingUR(req);
        } else {
            itUnit->addWaitingNR(req);
        }
    }
}

// applies cancellation records with CT <= currentTime, in input order
void Organizer::processCancellations(int currentTime) {
    if (itUnit == nullptr) return;

    int ct = 0;
    int rid = 0;
    while (cancelRecordCT.peek(ct) && ct <= currentTime) {
        cancelRecordCT.dequeue(ct);
        cancelRecordRID.dequeue(rid);

        Request* req = itUnit->cancelNR(rid, workingTechs, currentTime);
        if (req != nullptr) {
            req->setStatus(CANCELLED);
            CancelRequests.enqueue(req);
            cancelledCount++;
        }
    }
}

void Organizer::printState() const {
    cout << "           [Step " << tick << "]\n";
    cout << "WaitingSR (" << itUnit->getWaitingSRCount() << "): ";
    itUnit->getWaitingSRList()->print();

    cout << "WaitingNR (" << itUnit->getWaitingNRCount() << "): ";
    itUnit->getWaitingNRList()->print();

    cout << "WaitingUR (" << itUnit->getWaitingURCount() << "): ";
    itUnit->getWaitingURList()->print();

    cout << "Completed (" << CompletedTickets.getCount() << "): ";
    CompletedTickets.print();

    cout << "Cancelled (" << CancelRequests.getCount() << "): ";
    CancelRequests.print();

    cout << "Progress: Finished=" << finishedCount
         << " + Cancelled=" << cancelledCount
         << " = " << (finishedCount + cancelledCount)
         << " / " << totalTickets << "\n\n";
}

void Organizer::simulate(bool interactive) {
    WaitingSR& waitingSR = *itUnit->getWaitingSRList();
    WaitingNR& waitingNR = *itUnit->getWaitingNRList();
    WaitingUR& waitingUR = *itUnit->getWaitingURList();

    cout << "       Starting Simulation (Total: " << totalTickets << " Tickets) \n\n";
    printState();

    while (finishedCount + cancelledCount < totalTickets) {
        tick++;
        releaseArrivals(tick);

        int r = (rand() % 100) + 1;

        if (r >= 10 && r < 20) {
            if (!waitingUR.isEmpty()) {
                Request* req = nullptr;
                waitingUR.dequeue(req);
                req->setStatus(COMPLETED);
                req->setFT(tick);
                CompletedTickets.enqueue(req);
                finishedCount++;
                cout << ">> UR #" << req->getRID() << " moved to Finished.\n";
            }
        }
        else if (r >= 20 && r < 30) {
            if (!waitingSR.isEmpty()) {
                Request* req = nullptr;
                waitingSR.dequeue(req);
                req->setStatus(COMPLETED);
                req->setFT(tick);
                CompletedTickets.enqueue(req);
                finishedCount++;
                cout << ">> SR #" << req->getRID() << " moved to Finished.\n";
            }
        }
        else if (r >= 30 && r < 45) {
            if (!waitingNR.isEmpty()) {
                Request* req = nullptr;
                waitingNR.dequeue(req);
                req->setStatus(COMPLETED);
                req->setFT(tick);
                CompletedTickets.enqueue(req);
                finishedCount++;
                cout << ">> NR #" << req->getRID() << " moved to Finished.\n";
            }
        }
        else if (r >= 45 && r < 50) {
            if (!waitingNR.isEmpty()) {
                Request* req = nullptr;
                waitingNR.dequeue(req);
                if (req != nullptr) {
                    req->setStatus(CANCELLED);
                    CancelRequests.enqueue(req);
                    cancelledCount++;
                    cout << ">> NR #" << req->getRID() << " cancelled.\n";
                }
            }
        }
        else if (r >= 50 && r < 60) {
            Technician* t = itUnit->getFreeST();
            if (t != nullptr) {
                workingTechs.enqueue(t);
                cout << ">> ST #" << t->getID() << " moved to busy.\n";
            }
        }
        else if (r >= 60 && r < 70) {
            Technician* t = itUnit->getFreeGT();
            if (t != nullptr) {
                workingTechs.enqueue(t);
                cout << ">> GT #" << t->getID() << " moved to busy.\n";
            }
        }
        else if (r >= 70 && r < 85) {
            if (!workingTechs.isEmpty()) {
                Technician* t = nullptr;
                workingTechs.dequeue(t);
                if (t != nullptr) {
                    if (t->isST()) itUnit->returnST(t);
                    else itUnit->returnGT(t);
                    cout << ">> Technician #" << t->getID() << " returned to free.\n";
                }
            }
        }

        printState();
        if (interactive) {
            cout << "Press Enter to advance to the next minute.\n";
            cin.get();
        }
    }

    cout << "               Simulation Finished\n";
    cout << "   Finished (" << finishedCount << ") + Cancelled (" << cancelledCount << ") == Total (" << totalTickets << ")\n";
}
