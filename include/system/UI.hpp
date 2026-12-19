#ifndef UI_H
#define UI_H

#include <string>
#include "lists/WaitingUR.hpp"
#include "lists/WaitingNR.hpp"
#include "ds/queue.hpp"
#include "lists/FreeTechnicianList.hpp"
#include "lists/WorkingTechs.hpp"

using namespace std;

class UI {
private:
    bool interactive;
    string inputFile;
    string outputFile;

    static string trim(const string& text);

public:
    UI();
    void readMode();
    void readFileNames();
    bool isInteractive() const;
    string getInputFile() const;
    string getOutputFile() const;

    void printScreen(int minute,
                     WaitingUR* ur,
                     Queue<Request*>* sr,
                     WaitingNR* nr,
                     FreeTechnicianList* freeST,
                     FreeTechnicianList* freeGT,
                     WorkingTechs* working,
                     Queue<Request*>* completed,
                     Queue<Request*>* cancelled = nullptr);
    void waitForEnter();
    void printSilentStart();
    void printSilentEnd();
};

#endif
