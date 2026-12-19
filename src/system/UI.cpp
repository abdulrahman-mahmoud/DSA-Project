#include "system/UI.hpp"
#include <cctype>
#include <iostream>

using namespace std;

UI::UI() : interactive(true) {}

string UI::trim(const string& text) {
    size_t start = 0;
    while (start < text.size() &&
           isspace(static_cast<unsigned char>(text[start]))) {
        ++start;
    }
    size_t end = text.size();
    while (end > start &&
           isspace(static_cast<unsigned char>(text[end - 1]))) {
        --end;
    }
    return text.substr(start, end - start);
}

void UI::readMode() {
    string line;
    cout << "Choose mode [I=Interactive, S=Silent]: ";

    while (true) {
        if (!getline(cin, line)) {
            interactive = false; // EOF safety: never loop forever
            return;
        }
        line = trim(line);
        if (line.size() == 1) {
            char ch = static_cast<char>(
                toupper(static_cast<unsigned char>(line[0])));
            if (ch == 'I') {
                interactive = true;
                return;
            }
            if (ch == 'S') {
                interactive = false;
                return;
            }
        }
        cout << "Invalid choice. Please enter I for Interactive or S for Silent: ";
    }
}

void UI::readFileNames() {
    cout << "Input file: ";
    while (getline(cin, inputFile)) {
        inputFile = trim(inputFile);
        if (!inputFile.empty()) break;
        cout << "Input file cannot be empty. Enter input file: ";
    }

    cout << "Output file: ";
    while (getline(cin, outputFile)) {
        outputFile = trim(outputFile);
        if (!outputFile.empty()) break;
        cout << "Output file cannot be empty. Enter output file: ";
    }
}

bool UI::isInteractive() const { return interactive; }
string UI::getInputFile() const { return inputFile; }
string UI::getOutputFile() const { return outputFile; }

void UI::printScreen(int minute,
                     WaitingUR* ur,
                     Queue<Request*>* sr,
                     WaitingNR* nr,
                     FreeTechnicianList* freeST,
                     FreeTechnicianList* freeGT,
                     WorkingTechs* working,
                     Queue<Request*>* completed,
                     Queue<Request*>* cancelled) {
    cout << "\nUniversity IT Support Management System\n";
    cout << "Minute: " << minute << '\n';

    cout << "Waiting UR (priority, QT, RID): ";
    if (!ur || ur->isEmpty()) {
        cout << "none\n";
    } else {
        ur->print();
    }

    cout << "Waiting SR (FCFS): ";
    if (!sr || sr->isEmpty()) {
        cout << "none\n";
    } else {
        sr->print();
    }

    cout << "Waiting NR (FCFS): ";
    if (!nr || nr->isEmpty()) {
        cout << "none\n";
    } else {
        nr->print();
    }

    int stCount = freeST ? freeST->getCount() : 0;
    int gtCount = freeGT ? freeGT->getCount() : 0;
    cout << "Available technicians: ST=" << stCount
         << " GT=" << gtCount << '\n';

    cout << "Working technicians:\n";
    if (!working || working->isEmpty()) {
        cout << "  none\n";
    } else {
        working->print();
    }

    cout << "Completed (FT, RID order): ";
    if (!completed || completed->isEmpty()) {
        cout << "none\n";
    } else {
        completed->print();
    }

    cout << "Accepted cancellations: ";
    if (!cancelled || cancelled->isEmpty()) {
        cout << "0 []\n";
    } else {
        cout << cancelled->getCount() << ": ";
        cancelled->print();
    }
}

void UI::waitForEnter() {
    cout << "Press Enter to advance to the next minute.";
    string dummy;
    getline(cin, dummy);
}

void UI::printSilentStart() {
    cout << "\nSilent Mode\n";
    cout << "Simulation Starts...\n";
}

void UI::printSilentEnd() {
    cout << "\nSimulation ends, Output file created.\n";
}
