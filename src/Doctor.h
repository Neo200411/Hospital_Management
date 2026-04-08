#ifndef DOCTOR_H
#define DOCTOR_H

#include <string>
#include <iostream>

class Doctor {
public:
    int id;
    std::string name;
    std::string specialization;
    std::string availability;

    Doctor() : id(0) {}
    Doctor(int id, std::string name, std::string specialization, std::string availability)
        : id(id), name(name), specialization(specialization), availability(availability) {}

    void display() const {
        std::cout << "ID: " << id << " | Name: " << name << " | Specialization: " << specialization
                  << " | Availability: " << availability << std::endl;
    }

    std::string toCSV() const {
        return std::to_string(id) + "," + name + "," + specialization + "," + availability;
    }
};

#endif
