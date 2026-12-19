#ifndef TECHNICIAN
#define TECHNICIAN
#include <string>
#include <iostream>
#include "model/request.hpp"

using namespace std;


class Technician {
    private:
        int id;
        string type;
        Request* currentRequest;
        int busyTime;

    public:
        Technician();
        Technician(int ids ,const string techType);
        void assign(Request* request);
        void complete();
        void complete(int currentTime);
        void cancelCurrentRequest();
        void addBusyTime(int minutes);
        bool isST() const;
        int getID() const ;
        int getBusyTime() const;
        string getType() const;

        // added by hassan
        Request* getCurrentRequest() const;
};

ostream& operator<<(ostream& os, const Technician& technician);
ostream& operator<<(ostream& os, const Technician* technician);

#endif