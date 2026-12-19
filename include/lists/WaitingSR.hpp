#ifndef WAITINGSR_H
#define WAITINGSR_H

#include "ds/queue.hpp"
#include "model/request.hpp"

class WaitingSR : public Queue<Request*> {
public:
    WaitingSR() : Queue<Request*>() {}

    ~WaitingSR() {}

};

#endif
