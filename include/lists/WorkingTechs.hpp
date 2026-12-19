#ifndef WORKINGTECHS_H
#define WORKINGTECHS_H

#include "ds/PriQueue.hpp"
#include "model/Technician.hpp"

class WorkingTechs : public PriQueue<Technician*> {
public:

    bool isHigher(Technician* const& a, Technician* const& b) const override {
        // Phase 1 technicians may have no assigned ticket (nullptr).
        Request* reqA = (a != nullptr) ? a->getCurrentRequest() : nullptr;
        Request* reqB = (b != nullptr) ? b->getCurrentRequest() : nullptr;

        if (reqA == nullptr && reqB == nullptr) {
            if (a != nullptr && b != nullptr) return a->getID() < b->getID();
            return false;
        }
        if (reqA == nullptr) return false;
        if (reqB == nullptr) return true;

        if (reqA->getFT() != reqB->getFT())
            return reqA->getFT() < reqB->getFT();

        return reqA->getRID() < reqB->getRID();
    }

    // Unlinks the technician whose current ticket has this RID (O(n)).
    // Returns true and sets 'out' if found. It does not check the ticket type:
    // the caller (ITUnit) decides NR-only eligibility and frees the technician.
    bool cancelWorkingNR(int rid, Technician*& out) {
        out = nullptr;
        Node<Technician*>* prev = nullptr;
        Node<Technician*>* curr = front;

        while (curr != nullptr) {
            Technician* tech = curr->data;
            Request* req = (tech != nullptr) ? tech->getCurrentRequest() : nullptr;

            if (req != nullptr && req->getRID() == rid) {
                if (prev == nullptr) front = curr->next;
                else prev->next = curr->next;

                out = tech;
                delete curr;
                count--;
                return true;
            }

            prev = curr;
            curr = curr->next;
        }
        return false;
    }

    // prints each working technician with its ticket, e.g. "3(R1) 2(R3)"
    void print() const {
        if (isEmpty()) {
            cout << "empty" << endl;
            return;
        }

        Node<Technician*>* current = front;
        while (current != nullptr) {
            if (current->data != nullptr) {
                cout << current->data->getID();
                Request* req = current->data->getCurrentRequest();
                if (req != nullptr) {
                    cout << "(R" << req->getRID() << ")";
                }
                cout << " ";
            } else {
                cout << "null ";
            }
            current = current->next;
        }
        cout << endl;
    }
};

#endif
