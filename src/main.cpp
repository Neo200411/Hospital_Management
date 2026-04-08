#include <iostream>
#include <limits>
#include <string>
#include "HospitalManager.h"

using namespace std;

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int getValidatedInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            clearInput();
            return value;
        }
        cout << "Invalid input. Please enter a number.\n";
        clearInput();
    }
}

void patientMenu(HospitalManager& manager) {
    int choice;
    do {
        cout << "\n--- Patient Management ---\n";
        cout << "1. Add New Patient\n";
        cout << "2. View All Patients\n";
        cout << "3. Update Patient Info\n";
        cout << "4. Delete Patient Record\n";
        cout << "5. Search Patient (by ID or name)\n";
        cout << "6. Sort Patients (by name or age)\n";
        cout << "0. Back to Main Menu\n";
        choice = getValidatedInt("Enter choice: ");

        if (choice == 1) {
            string name, gender, disease, contact;
            int age;
            cout << "Enter Name: "; getline(cin, name);
            age = getValidatedInt("Enter Age: ");
            cout << "Enter Gender: "; getline(cin, gender);
            cout << "Enter Disease: "; getline(cin, disease);
            cout << "Enter Contact: "; getline(cin, contact);
            manager.addPatient(Patient(manager.getNextPatientId(), name, age, gender, disease, contact));
            cout << "Patient added successfully!\n";
        } else if (choice == 2) {
            manager.viewPatients();
        } else if (choice == 3) {
            int id = getValidatedInt("Enter Patient ID to update: ");
            manager.updatePatient(id);
        } else if (choice == 4) {
            int id = getValidatedInt("Enter Patient ID to delete: ");
            manager.deletePatient(id);
        } else if (choice == 5) {
            cout << "Search by (1: ID, 2: Name): ";
            int subChoice = getValidatedInt("");
            if (subChoice == 1) {
                int id = getValidatedInt("Enter ID: ");
                Patient* p = manager.findPatientById(id);
                if (p) p->display(); else cout << "Not found.\n";
            } else {
                string name;
                cout << "Enter name fragment: "; getline(cin, name);
                manager.searchPatientByName(name);
            }
        } else if (choice == 6) {
            cout << "Sort by (1: Name, 2: Age): ";
            int subChoice = getValidatedInt("");
            if (subChoice == 1) manager.sortPatientsByName();
            else manager.sortPatientsByAge();
        }
    } while (choice != 0);
}

void doctorMenu(HospitalManager& manager) {
    int choice;
    do {
        cout << "\n--- Doctor Management ---\n";
        cout << "1. Add New Doctor\n";
        cout << "2. View All Doctors\n";
        cout << "3. View Appointments for a Doctor\n";
        cout << "0. Back to Main Menu\n";
        choice = getValidatedInt("Enter choice: ");

        if (choice == 1) {
            string name, spec, avail;
            cout << "Enter Name: "; getline(cin, name);
            cout << "Enter Specialization: "; getline(cin, spec);
            cout << "Enter Availability: "; getline(cin, avail);
            manager.addDoctor(Doctor(manager.getNextDoctorId(), name, spec, avail));
            cout << "Doctor added successfully!\n";
        } else if (choice == 2) {
            manager.viewDoctors();
        } else if (choice == 3) {
            int dId = getValidatedInt("Enter Doctor ID: ");
            manager.viewDoctorAppointments(dId);
        }
    } while (choice != 0);
}

void appointmentMenu(HospitalManager& manager) {
    int choice;
    do {
        cout << "\n--- Appointment System ---\n";
        cout << "1. Book Appointment\n";
        cout << "2. View All Appointments\n";
        cout << "3. Cancel Appointment\n";
        cout << "0. Back to Main Menu\n";
        choice = getValidatedInt("Enter choice: ");

        if (choice == 1) {
            int pId = getValidatedInt("Enter Patient ID: ");
            int dId = getValidatedInt("Enter Doctor ID: ");
            string date;
            cout << "Enter Date (YYYY-MM-DD): "; getline(cin, date);
            manager.bookAppointment(pId, dId, date);
        } else if (choice == 2) {
            manager.viewAppointments();
        } else if (choice == 3) {
            int id = getValidatedInt("Enter Appointment ID to cancel: ");
            manager.cancelAppointment(id);
        }
    } while (choice != 0);
}

int main() {
    HospitalManager manager;
    int choice;

    cout << "Welcome to the Hospital Management System\n";

    do {
        cout << "\n--- Main Menu ---\n";
        cout << "1. Patient Management\n";
        cout << "2. Doctor Management\n";
        cout << "3. Appointment System\n";
        cout << "4. Overall Statistics\n";
        cout << "0. Save & Exit\n";
        choice = getValidatedInt("Select Module: ");

        switch (choice) {
            case 1: patientMenu(manager); break;
            case 2: doctorMenu(manager); break;
            case 3: appointmentMenu(manager); break;
            case 4: manager.showStats(); break;
            case 0: cout << "Exiting system. Data saved.\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}
