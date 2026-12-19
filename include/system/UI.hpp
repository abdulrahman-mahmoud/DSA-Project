#ifndef UI_H
#define UI_H

#include <iostream>
#include <string>
#include "lists/WaitingUR.hpp"
#include "lists/WaitingNR.hpp"
#include "ds/queue.hpp"
#include "lists/FreeTechnicianList.hpp"
using namespace std;

class UI {
private:
    bool interactive;        
    string inputFile;
    string outputFile;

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
                     Queue<Request*>* completed);

    void waitForEnter();     
    void printSilentStart();
    void printSilentEnd();
};

#endif
