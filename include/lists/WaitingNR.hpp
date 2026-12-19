#ifndef WAITING_NR
#define WAITING_NR

#include "ds/queue.hpp"
#include "model/request.hpp"

class WaitingNR : public Queue<Request*> {
    public:
        Request* cancelByRID(int rid);
};

#endif