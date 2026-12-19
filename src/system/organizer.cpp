#include "system/organizer.hpp"
#include "system/UI.hpp"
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
<<<<<<< HEAD
    itUnit = new ITUnit(1, 2);
=======
    itUnit = nullptr;
>>>>>>> 43d484fe499d0fdedc338c37a76cd730f5507eea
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

<<<<<<< HEAD
    allRequests.enqueue(req);

    if (locations != nullptr) {
        locations->addTicket(req->getLID());
    }

    if (req->getType() == SR)      requestSR++;
    else if (req->getType() == UR) requestUR++;
    else                           requestNR++;
=======
    pendingArrivals.enqueue(req);
    if (req->getType() == SR) {
        requestSR++;
    } else if (req->getType() == UR) {
        requestUR++;
    } else {
        requestNR++;
    }
>>>>>>> 43d484fe499d0fdedc338c37a76cd730f5507eea
    totalTickets++;

    if (locations != nullptr) {
        locations->addTicket(req->getLID());
    }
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

<<<<<<< HEAD
=======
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

>>>>>>> 43d484fe499d0fdedc338c37a76cd730f5507eea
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
    out << "FT RID QT WT ST AT TID LID \n";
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

<<<<<<< HEAD
    // extra line after the required ones: tickets per location
    if (locations != nullptr) {
        out << "Location counts:";
=======
    out << "Location counts:";
    if (locations != nullptr) {
>>>>>>> 43d484fe499d0fdedc338c37a76cd730f5507eea
        for (int i = 1; i <= locations->getCount(); i++) {
            out << " " << locations->getLocation(i) << " = " << locations->getTicketCount(i);
            if (i < locations->getCount()) out << ";";
        }
<<<<<<< HEAD
        out << "\n";
    }
=======
    }
    out << "\n";
>>>>>>> 43d484fe499d0fdedc338c37a76cd730f5507eea

    delete[] completedRows;
    return true;
}

bool Organizer::simulate(bool interactive, UI* ui, const string& outputFile) {
    if (itUnit == nullptr) return false;

    if (interactive) {
        cout << "       Starting Simulation (Total: " << totalTickets << " Tickets) \n\n";
    }

    while (finishedCount + cancelledCount < totalTickets || !pendingArrivals.isEmpty() || !cancelRecordCT.isEmpty()) {
        tick++;

        // 1) Complete services finishing at this minute (WorkingTechs is ordered by FT, then RID)
        Technician* tech = nullptr;
        while (workingTechs.peek(tech) && tech != nullptr &&
               tech->getCurrentRequest() != nullptr &&
               tech->getCurrentRequest()->getFT() <= tick) {
            workingTechs.dequeue(tech);
            Request* req = tech->getCurrentRequest();
            tech->complete();
            if (tech->isST()) itUnit->returnST(tech);
            else itUnit->returnGT(tech);
            CompletedTickets.enqueue(req);
            finishedCount++;
            if (interactive) {
                cout << ">> Ticket #" << req->getRID() << " completed at minute " << tick << ".\n";
            }
        }

        // 2) Release arrivals with QT <= tick into the ITUnit waiting lists
        releaseArrivals(tick);

        // 3) Process cancellations with CT <= tick (NR only, waiting or in service)
        processCancellations(tick);

        // 4) Assign waiting tickets: UR (GT, then ST), SR (ST only), NR (GT only)
        itUnit->assignTickets(workingTechs, tick, serviceDuration, problemCount);

<<<<<<< HEAD
        if (interactive && ui != nullptr) {
            ui->printScreen(tick,
                            itUnit->getWaitingURList(),
                            itUnit->getWaitingSRList(),
                            itUnit->getWaitingNRList(),
                            itUnit->getFreeSTList(),
                            itUnit->getFreeGTList(),
                            &workingTechs,
                            &CompletedTickets,
                            &CancelRequests);
            ui->waitForEnter();
=======
        // 5) Display state in interactive mode
        if (interactive) {
            if (ui != nullptr) {
                ui->printScreen(tick,
                                itUnit->getWaitingURList(),
                                itUnit->getWaitingSRList(),
                                itUnit->getWaitingNRList(),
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
>>>>>>> 43d484fe499d0fdedc338c37a76cd730f5507eea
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
