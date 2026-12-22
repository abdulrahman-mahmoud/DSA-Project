#include "lists/FreeTechnicianList.hpp"

// this code for freeST/freeGT

bool FreeTechnicianList::isHigher(Technician* const& a, Technician* const& b) const {
    if (a == nullptr) {
        return false;
    }

    if (b == nullptr) {
        return true;
    }

    return a->getID() < b->getID();
}

void FreeTechnicianList::insert(Technician* technician) {
    if (technician != nullptr) {
        enqueue(technician);
    }
}

Technician* FreeTechnicianList::remove() {
    Technician* technician = nullptr;

    if (dequeue(technician)) {
        return technician;
    }

    return nullptr;
}

int FreeTechnicianList::getTotalBusyTime() const {
    int total = 0;
    Node<Technician*>* current = front;
    while (current != nullptr) {
        if (current->data != nullptr) {
            total += current->data->getBusyTime();
        }
        current = current->next;
    }
    return total;
}

int FreeTechnicianList::getBusyTimeByID(int id) const {
    Node<Technician*>* current = front;
    while (current != nullptr) {
        if (current->data != nullptr && current->data->getID() == id) {
            return current->data->getBusyTime();
        }
        current = current->next;
    }
    return 0;
}

void FreeTechnicianList::print() const {
    if (isEmpty()) {
        cout << "empty" << endl;
        return;
    }

    Node<Technician*>* current = front;
    while (current != nullptr) {
        if (current->data != nullptr) {
            cout << current->data->getID() << " ";
        } else {
            cout << "null ";
        }
        current = current->next;
    }
    cout << endl;
}