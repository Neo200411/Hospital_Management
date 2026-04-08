# Hospital Management System (C++)

A robust, menu-driven Command Line Interface (CLI) application for managing hospital operations, built using Object-Oriented Programming (OOP) in C++.

## Features

### 1. Patient Management
- **Add Patients**: Register new patients with ID (auto-generated), Name, Age, Gender, Disease, and Contact.
- **View Patients**: List all registered patients.
- **Update Records**: Modify disease and contact information for an existing patient.
- **Delete Records**: Remove patient data from the system.
- **Search**: Find patients by ID or by a name fragment.
- **Sort**: Organize the patient list by Name or Age.

### 2. Doctor Management
- **Add Doctors**: Register doctors with Specialization and Availability.
- **View Doctors**: List all active doctors.
- **Doctor Schedule**: View all appointments booked for a specific doctor.

### 3. Appointment System
- **Book Appointments**: Connect patients and doctors for a specific date (YYYY-MM-DD).
- **View Appointments**: List all scheduled appointments with patient and doctor names.
- **Cancel**: Remove an appointment from the schedule.

### 4. Data Persistence
- All data is stored in `data/patients.csv`, `data/doctors.csv`, and `data/appointments.csv`.
- Data is automatically loaded on startup and saved upon selecting the "Save & Exit" option.

### 5. Statistics
- Quick overview of total patients, doctors, and appointments in the system.

## How to Run

### Prerequisites
- A C++ compiler (e.g., `g++` or `clang++`).

### Compilation
From the project root directory, run:
```bash
g++ src/main.cpp src/HospitalManager.cpp -I src -o hospital_system
```

### Execution
Run the compiled binary:
```bash
./hospital_system
```

## Modular Structure
- `src/Patient.h`: Patient entity definition.
- `src/Doctor.h`: Doctor entity definition.
- `src/Appointment.h`: Appointment entity definition.
- `src/HospitalManager.h/cpp`: Logic for data handling, searching, sorting, and reporting.
- `src/main.cpp`: CLI menu and user interaction logic.
- `data/`: Directory for CSV storage files.
