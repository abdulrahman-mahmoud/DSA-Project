#ifndef FREE_TECHNICIAN_LIST
#define FREE_TECHNICIAN_LIST

#include "ds/PriQueue.hpp"
#include "model/Technician.hpp"

class FreeTechnicianList : public PriQueue<Technician*> {
public:
    bool isHigher(Technician* const& a, Technician* const& b) const override;

    void insert(Technician* technician);
    Technician* remove();
    int getTotalBusyTime() const;
    int getBusyTimeByID(int id) const;
    void print() const;
};

#endif
