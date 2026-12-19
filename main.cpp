#include <iostream>
#include <string>

#include "system/organizer.hpp"
#include "system/UI.hpp"

using namespace std;

int main() {
    cout << "IT SUPPORT\n\n";
    cout << "University IT Support Management System\n";

    UI ui;
    ui.readMode();
    ui.readFileNames();

    string inputFile = ui.getInputFile();
    bool interactive = ui.isInteractive();

    Organizer org;
    if (!org.loadInputFile(inputFile)) {
        cout << "Failed to load input file: " << inputFile << "\n";
        cout << "Press Enter to close...";
        cin.get();
        return 1;
    }

    if (!interactive) {
        ui.printSilentStart();
    }

    string outputFile = ui.getOutputFile();
    bool outputCreated = org.simulate(interactive, &ui, outputFile);

    if (!interactive) {
        if (outputCreated) {
            ui.printSilentEnd();
        } else {
            cout << "\nFailed to create output file: " << outputFile << "\n";
        }
    } else if (!outputCreated) {
        cout << "\nFailed to create output file: " << outputFile << "\n";
    }

    cout << "Simulation ends.\n";
    cout << "Press Enter to close...";
    cin.get();
    return 0;
}