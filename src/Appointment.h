#ifndef APPOINTMENT_H
#define APPOINTMENT_H

#include <string>
#include <iostream>

class Appointment {
public:
    int id;
    int patientId;
    int doctorId;
    std::string date;

    Appointment() : id(0), patientId(0), doctorId(0) {}
    Appointment(int id, int pId, int dId, std::string d)
        : id(id), patientId(pId), doctorId(dId), date(d) {}

    void display(const std::string& pName, const std::string& dName) const {
        std::cout << "ID: " << id << " | Patient: " << pName << " (ID: " << patientId << ")"
                  << " | Doctor: " << dName << " (ID: " << doctorId << ")"
                  << " | Date: " << date << std::endl;
    }

    std::string toCSV() const {
        return std::to_string(id) + "," + std::to_string(patientId) + "," + std::to_string(doctorId) + "," + date;
    }
};

#endif
