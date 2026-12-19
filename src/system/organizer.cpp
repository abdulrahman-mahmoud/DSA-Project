#include "system/organizer.hpp"
#include "system/UI.hpp"
#include <cstdlib>
#include <fstream>
#include <string>

Organizer::Organizer() {
    totalTickets   = 0;
    finishedCount  = 0;
    cancelledCount = 0;
    requestNR      = 0;
    requestSR      = 0;
    requestUR      = 0;
    tick       = 0;
    srand(0);
    itUnit = new ITUnit(1, 2);
    locations = nullptr;
    serviceDuration = nullptr;
    problemCount = 0;
}

Organizer::~Organizer() {
    Request* req = nullptr;
    while (waitingSR.dequeue(req))        { delete req; }
    while (waitingNR.dequeue(req))        { delete req; }
    while (waitingUR.dequeue(req))        { delete req; }
    while (CompletedTickets.dequeue(req)) { delete req; }
    while (CancelRequests.dequeue(req))   { delete req; }
    delete itUnit;
    delete locations;
    delete[] serviceDuration;
}

void Organizer::addRequest(Request* req) {
    if (req == nullptr) return;

    if (req->getType() == SR) {
        waitingSR.enqueue(req);
        requestSR++;
    } else if (req->getType() == UR) {
        waitingUR.enqueue(req);
        requestUR++;
    } else {
        waitingNR.enqueue(req);
        requestNR++;
    }
    totalTickets++;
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
    for (int i = 1; i <= problemCount; i++) {
        char cat;
        int dur;
        in >> cat >> dur;
        serviceDuration[i] = dur;
    }

    int stCount, gtCount;
    in >> stCount >> gtCount;
    delete itUnit;
    itUnit = new ITUnit(stCount, gtCount);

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
        // Store cancellation records (do not discard input data).
        cancelRecordCT.enqueue(ct);
        cancelRecordRID.enqueue(rid);
    }

    return true;
}

void Organizer::printState() const {
    cout << "           [Step " << tick << "]\n";
    cout << "WaitingSR (" << waitingSR.getCount() << "): ";
    waitingSR.print();

    cout << "WaitingNR (" << waitingNR.getCount() << "): ";
    waitingNR.print();

    cout << "WaitingUR (" << waitingUR.getCount() << "): ";
    waitingUR.print();

    cout << "Completed (" << CompletedTickets.getCount() << "): ";
    CompletedTickets.print();

    cout << "Cancelled (" << CancelRequests.getCount() << "): ";
    CancelRequests.print();

    cout << "Progress: Finished=" << finishedCount
         << " + Cancelled=" << cancelledCount
         << " = " << (finishedCount + cancelledCount)
         << " / " << totalTickets << "\n\n";
}

static void writeTwoDecimals(ofstream& out, double value) {
    if (value < 0.0) {
        out << "-";
        value = -value;
    }

    long long scaled = static_cast<long long>(value * 100.0 + 0.5);
    long long whole = scaled / 100;
    long long fraction = scaled % 100;

    out << whole << ".";
    if (fraction < 10) {
        out << "0";
    }
    out << fraction;
}

bool Organizer::writeOutputFile(const string& filename) {
    ofstream out(filename.c_str());
    if (!out) return false;

    // Take completed tickets out of the queue and restore them after writing.
    int rowCount = CompletedTickets.getCount();
    Request** completedRows = new Request*[rowCount + 1];
    int count = 0;

    Request* req = nullptr;
    while (CompletedTickets.dequeue(req)) {
        if (req != nullptr) {
            completedRows[count++] = req;
        }
    }
    for (int i = 0; i < count; i++) {
        CompletedTickets.enqueue(completedRows[i]);
    }
    rowCount = count;

    // Sort completed tickets by FT ascending, then RID ascending.
    for (int i = 0; i < rowCount; i++) {
        for (int j = i + 1; j < rowCount; j++) {
            if (completedRows[j]->getFT() < completedRows[i]->getFT() ||
                (completedRows[j]->getFT() == completedRows[i]->getFT() &&
                 completedRows[j]->getRID() < completedRows[i]->getRID())) {
                Request* temp = completedRows[i];
                completedRows[i] = completedRows[j];
                completedRows[j] = temp;
            }
        }
    }

    // Write completed rows + collect statistics.
    int completedNR = 0;
    int completedSR = 0;
    int completedUR = 0;
    long long sumWaiting = 0;
    long long sumResolution = 0;

    for (int i = 0; i < rowCount; i++) {
        Request* current = completedRows[i];

        if (current->getType() == NR) completedNR++;
        else if (current->getType() == SR) completedSR++;
        else completedUR++;

        int waitingTime = current->getST() - current->getQT();
        sumWaiting += waitingTime;
        sumResolution += current->getFT() - current->getQT();

        out << current->getFT() << " "
            << current->getRID() << " "
            << current->getQT() << " "
            << waitingTime << " "
            << current->getST() << " "
            << current->getAT() << " "
            << current->getTID() << " "
            << current->getLID() << "\n";
    }

    int technicianCount = itUnit->getTechnicianCount();
    int stCount = itUnit->getSTCount();
    int gtCount = itUnit->getGTCount();
    Technician* technicians = itUnit->getTechnicians();

    int totalBusy = 0;
    for (int i = 0; i < technicianCount; i++) {
        totalBusy += technicians[i].getBusyTime();
    }

    double avgWaiting = 0.0;
    double avgResolution = 0.0;
    double avgBusy = 0.0;
    if (rowCount > 0) {
        avgWaiting = (double)sumWaiting / rowCount;
        avgResolution = (double)sumResolution / rowCount;
    }
    if (technicianCount > 0) {
        avgBusy = (double)totalBusy / technicianCount;
    }

    int simulationTime = tick > 0 ? tick : 1;
    double utilization = 0.0;
    if (technicianCount > 0) {
        utilization = 100.0 * totalBusy / (technicianCount * simulationTime);
    }

    out << "Requests: " << totalTickets
        << " [NR: " << requestNR
        << ", SR: " << requestSR
        << ", UR: " << requestUR << "]\n";
    out << "Completed: " << rowCount
        << " [NR: " << completedNR
        << ", SR: " << completedSR
        << ", UR: " << completedUR << "]\n";
    out << "Cancelled: " << cancelledCount << "\n";
    out << "Locations: " << (locations ? locations->getCount() : 0) << "\n";
    out << "Technicians: " << technicianCount
        << " [Specialist: " << stCount
        << ", General: " << gtCount << "]\n";

    out << "Average waiting time: ";
    writeTwoDecimals(out, avgWaiting);
    out << "\nAverage resolution time: ";
    writeTwoDecimals(out, avgResolution);
    out << "\nAverage busy time: ";
    writeTwoDecimals(out, avgBusy);
    out << "\nSimulation time: " << simulationTime << "\n";
    out << "Average utilisation: ";
    writeTwoDecimals(out, utilization);
    out << "%\n";

    out << "Individual busy times:";
    for (int i = 0; i < technicianCount; i++) {
        out << " technician " << technicians[i].getID()
            << " = " << technicians[i].getBusyTime();
        if (i + 1 < technicianCount) out << ";";
        else out << ".";
    }
    out << " Total = " << totalBusy << " minutes.\n";

    delete[] completedRows;
    return true;
}

bool Organizer::simulate(bool interactive, UI* ui, const string& outputFile) {
    if (interactive) {
        cout << "       Starting Simulation (Total: " << totalTickets << " Tickets) \n\n";
    }

    while (finishedCount + cancelledCount < totalTickets) {
        tick++;

        int r = (rand() % 100) + 1;

        if (r >= 10 && r < 20) {
            if (!waitingUR.isEmpty()) {
                Request* req = nullptr;
                waitingUR.dequeue(req);
                req->setStatus(COMPLETED);
                req->setFT(tick);
                CompletedTickets.enqueue(req);
                finishedCount++;
                if (interactive) {
                    cout << ">> UR #" << req->getRID() << " moved to Finished.\n";
                }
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
                if (interactive) {
                    cout << ">> SR #" << req->getRID() << " moved to Finished.\n";
                }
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
                if (interactive) {
                    cout << ">> NR #" << req->getRID() << " moved to Finished.\n";
                }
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
                    if (interactive) {
                        cout << ">> NR #" << req->getRID() << " cancelled.\n";
                    }
                }
            }
        }
        else if (r >= 50 && r < 60) {
            Technician* t = itUnit->getFreeST();
            if (t != nullptr) {
                workingTechs.enqueue(t);
                if (interactive) {
                    cout << ">> ST #" << t->getID() << " moved to busy.\n";
                }
            }
        }
        else if (r >= 60 && r < 70) {
            Technician* t = itUnit->getFreeGT();
            if (t != nullptr) {
                workingTechs.enqueue(t);
                if (interactive) {
                    cout << ">> GT #" << t->getID() << " moved to busy.\n";
                }
            }
        }
        else if (r >= 70 && r < 85) {
            if (!workingTechs.isEmpty()) {
                Technician* t = nullptr;
                workingTechs.dequeue(t);
                if (t != nullptr) {
                    if (t->isST()) itUnit->returnST(t);
                    else itUnit->returnGT(t);
                    if (interactive) {
                        cout << ">> Technician #" << t->getID() << " returned to free.\n";
                    }
                }
            }
        }

        if (interactive) {
            if (ui != nullptr) {
                ui->printScreen(tick,
                                &waitingUR,
                                &waitingSR,
                                &waitingNR,
                                itUnit->getFreeSTList(),
                                itUnit->getFreeGTList(),
                                &workingTechs,
                                &CompletedTickets,
                                &CancelRequests);
                ui->waitForEnter();
            } else {
                printState();
                cout << "Press Enter to advance to the next minute.\n";
                cin.get();
            }
        }
    }

    if (interactive) {
        cout << "               Simulation Finished\n";
        cout << "   Finished (" << finishedCount << ") + Cancelled (" << cancelledCount << ") == Total (" << totalTickets << ")\n";
    }

    if (!outputFile.empty()) {
        return writeOutputFile(outputFile);
    }
    return true;
}