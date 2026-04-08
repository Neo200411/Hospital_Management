#ifndef HOSPITAL_MANAGER_H
#define HOSPITAL_MANAGER_H

#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iomanip>
#include "Patient.h"
#include "Doctor.h"
#include "Appointment.h"

class HospitalManager {
private:
    std::vector<Patient> patients;
    std::vector<Doctor> doctors;
    std::vector<Appointment> appointments;

    const std::string patientFile = "data/patients.csv";
    const std::string doctorFile = "data/doctors.csv";
    const std::string appointmentFile = "data/appointments.csv";

    // Utility to split CSV line
    std::vector<std::string> split(const std::string& line, char delim) {
        std::vector<std::string> tokens;
        std::stringstream ss(line);
        std::string token;
        while (std::getline(ss, token, delim)) {
            tokens.push_back(token);
        }
        return tokens;
    }

public:
    HospitalManager() {
        loadData();
    }
    ~HospitalManager() {
        saveData();
    }

    // Load Data
    void loadData();
    // Save Data
    void saveData();

    // Patient Management
    void addPatient(const Patient& p);
    void viewPatients() const;
    void updatePatient(int id);
    void deletePatient(int id);
    Patient* findPatientById(int id);
    void searchPatientByName(const std::string& name);
    void sortPatientsByName();
    void sortPatientsByAge();

    // Doctor Management
    void addDoctor(const Doctor& d);
    void viewDoctors() const;
    Doctor* findDoctorById(int id);

    // Appointment System
    void bookAppointment(int pId, int dId, const std::string& date);
    void viewAppointments() const;
    void cancelAppointment(int id);
    void viewDoctorAppointments(int dId) const;

    // Reporting
    void showStats() const;

    // ID Generation
    int getNextPatientId();
    int getNextDoctorId();
    int getNextAppointmentId();
};

#endif
