#include "model/Technician.hpp"
#include <string>
#include <iostream>
using namespace std;

Technician::Technician() {
    id = 0;
    type = "";
    currentRequest = nullptr;
    busyTime = 0;
}

Technician::Technician(int ids, const string techType) {
    id = ids;
    type =  techType;
    currentRequest = nullptr;
    busyTime = 0;
}

int Technician::getID() const {
    return id;
}
int Technician::getBusyTime()const{
    return busyTime;
}
string Technician::getType() const {
    return type;
}
bool Technician::isST()const{
    if(type == "ST" || type == "st"){
        return true;
    }
    else{
        return false;
    }
}
void Technician:: addBusyTime(int minutes){
    if(minutes > 0){
        busyTime += minutes;
    }
}
void Technician:: assign(Request* request){
    currentRequest = request;
}
void Technician:: complete(){
    if(currentRequest != nullptr){
        int finishTime = currentRequest->getFT();
        int assignTime = currentRequest->getAT();
        if(finishTime > assignTime){
            addBusyTime(finishTime - assignTime);
        }
        currentRequest->setStatus(COMPLETED);
        currentRequest = nullptr;
    }
}
void Technician:: complete(int currentTime){
    if(currentRequest != nullptr){
        int assignTime = currentRequest->getAT();
        if(currentTime > assignTime){
            addBusyTime(currentTime - assignTime);
        }
        currentRequest->setStatus(COMPLETED);
        currentRequest = nullptr;
    }
}

void Technician::cancelCurrentRequest() {
    if (currentRequest != nullptr) {
        currentRequest->setStatus(CANCELLED);
        currentRequest = nullptr;
    }
}

// added by hassan
Request* Technician::getCurrentRequest() const {
    return currentRequest;
}

ostream& operator<<(ostream& os, const Technician& technician) {  // ID of a technician object
    os << technician.getID();
    return os;
}

ostream& operator<<(ostream& os, const Technician* technician) {
    if (technician != nullptr) {
        os << technician->getID();
    } else {
        os << "null";
    }

    return os;
}