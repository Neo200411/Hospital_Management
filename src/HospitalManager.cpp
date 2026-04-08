#include "HospitalManager.h"
#include <iostream>

void HospitalManager::loadData() {
    std::ifstream pFile(patientFile);
    std::string line;
    while (std::getline(pFile, line)) {
        std::vector<std::string> parts = split(line, ',');
        if (parts.size() >= 6) {
            patients.push_back(Patient(std::stoi(parts[0]), parts[1], std::stoi(parts[2]), parts[3], parts[4], parts[5]));
        }
    }
    pFile.close();

    std::ifstream dFile(doctorFile);
    while (std::getline(dFile, line)) {
        std::vector<std::string> parts = split(line, ',');
        if (parts.size() >= 4) {
            doctors.push_back(Doctor(std::stoi(parts[0]), parts[1], parts[2], parts[3]));
        }
    }
    dFile.close();

    std::ifstream aFile(appointmentFile);
    while (std::getline(aFile, line)) {
        std::vector<std::string> parts = split(line, ',');
        if (parts.size() >= 4) {
            appointments.push_back(Appointment(std::stoi(parts[0]), std::stoi(parts[1]), std::stoi(parts[2]), parts[3]));
        }
    }
    aFile.close();
}

void HospitalManager::saveData() {
    std::ofstream pFile(patientFile);
    for (const auto& p : patients) pFile << p.toCSV() << "\n";
    pFile.close();

    std::ofstream dFile(doctorFile);
    for (const auto& d : doctors) dFile << d.toCSV() << "\n";
    dFile.close();

    std::ofstream aFile(appointmentFile);
    for (const auto& a : appointments) aFile << a.toCSV() << "\n";
    aFile.close();
}

void HospitalManager::addPatient(const Patient& p) {
    patients.push_back(p);
}

void HospitalManager::viewPatients() const {
    if (patients.empty()) {
        std::cout << "No patients found.\n";
        return;
    }
    for (const auto& p : patients) p.display();
}

void HospitalManager::updatePatient(int id) {
    for (auto& p : patients) {
        if (p.id == id) {
            std::cout << "Updating Patient: " << p.name << "\n";
            std::cout << "New Disease: "; std::cin.ignore(); std::getline(std::cin, p.disease);
            std::cout << "New Contact: "; std::getline(std::cin, p.contact);
            std::cout << "Patient updated successfully!\n";
            return;
        }
    }
    std::cout << "Patient ID not found.\n";
}

void HospitalManager::deletePatient(int id) {
    auto it = std::remove_if(patients.begin(), patients.end(), [&](Patient& p) { return p.id == id; });
    if (it != patients.end()) {
        patients.erase(it, patients.end());
        std::cout << "Patient deleted.\n";
    } else {
        std::cout << "Patient ID not found.\n";
    }
}

Patient* HospitalManager::findPatientById(int id) {
    for (auto& p : patients) {
        if (p.id == id) return &p;
    }
    return nullptr;
}

void HospitalManager::searchPatientByName(const std::string& name) {
    bool found = false;
    for (const auto& p : patients) {
        if (p.name.find(name) != std::string::npos) {
            p.display();
            found = true;
        }
    }
    if (!found) std::cout << "No patient named " << name << " found.\n";
}

void HospitalManager::sortPatientsByName() {
    std::sort(patients.begin(), patients.end(), [](const Patient& a, const Patient& b) {
        return a.name < b.name;
    });
    std::cout << "Patients sorted by name.\n";
}

void HospitalManager::sortPatientsByAge() {
    std::sort(patients.begin(), patients.end(), [](const Patient& a, const Patient& b) {
        return a.age < b.age;
    });
    std::cout << "Patients sorted by age.\n";
}

void HospitalManager::addDoctor(const Doctor& d) {
    doctors.push_back(d);
}

void HospitalManager::viewDoctors() const {
    if (doctors.empty()) {
        std::cout << "No doctors found.\n";
        return;
    }
    for (const auto& d : doctors) d.display();
}

Doctor* HospitalManager::findDoctorById(int id) {
    for (auto& d : doctors) {
        if (d.id == id) return &d;
    }
    return nullptr;
}

void HospitalManager::bookAppointment(int pId, int dId, const std::string& date) {
    if (!findPatientById(pId)) {
        std::cout << "Error: Patient ID " << pId << " does not exist.\n";
        return;
    }
    if (!findDoctorById(dId)) {
        std::cout << "Error: Doctor ID " << dId << " does not exist.\n";
        return;
    }
    int id = getNextAppointmentId();
    appointments.push_back(Appointment(id, pId, dId, date));
    std::cout << "Appointment booked successfully! (ID: " << id << ")\n";
}

void HospitalManager::viewAppointments() const {
    if (appointments.empty()) {
        std::cout << "No appointments found.\n";
        return;
    }
    for (const auto& a : appointments) {
        Patient* p = const_cast<HospitalManager*>(this)->findPatientById(a.patientId);
        Doctor* d = const_cast<HospitalManager*>(this)->findDoctorById(a.doctorId);
        a.display(p ? p->name : "Unknown", d ? d->name : "Unknown");
    }
}

void HospitalManager::cancelAppointment(int id) {
    auto it = std::remove_if(appointments.begin(), appointments.end(), [&](Appointment& a) { return a.id == id; });
    if (it != appointments.end()) {
        appointments.erase(it, appointments.end());
        std::cout << "Appointment cancelled.\n";
    } else {
        std::cout << "Appointment ID not found.\n";
    }
}

void HospitalManager::viewDoctorAppointments(int dId) const {
    bool found = false;
    for (const auto& a : appointments) {
        if (a.doctorId == dId) {
            Patient* p = const_cast<HospitalManager*>(this)->findPatientById(a.patientId);
            Doctor* d = const_cast<HospitalManager*>(this)->findDoctorById(a.doctorId);
            a.display(p ? p->name : "Unknown", d ? d->name : "Unknown");
            found = true;
        }
    }
    if (!found) std::cout << "No appointments found for Doctor ID " << dId << ".\n";
}

void HospitalManager::showStats() const {
    std::cout << "--- Hospital Statistics ---\n";
    std::cout << "Total Patients: " << patients.size() << "\n";
    std::cout << "Total Doctors: " << doctors.size() << "\n";
    std::cout << "Total Appointments: " << appointments.size() << "\n";
}

int HospitalManager::getNextPatientId() {
    int maxId = 0;
    for (const auto& p : patients) if (p.id > maxId) maxId = p.id;
    return maxId + 1;
}

int HospitalManager::getNextDoctorId() {
    int maxId = 0;
    for (const auto& d : doctors) if (d.id > maxId) maxId = d.id;
    return maxId + 1;
}

int HospitalManager::getNextAppointmentId() {
    int maxId = 0;
    for (const auto& a : appointments) if (a.id > maxId) maxId = a.id;
    return maxId + 1;
}
