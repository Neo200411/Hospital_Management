# 🏥 Hospital Management System (C++)

![C++](https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white) 
![License](https://img.shields.io/badge/License-MIT-green.svg?style=for-the-badge)

## 📝 Description
The **Hospital Management System** is a robust, menu-driven Command Line Interface (CLI) application designed to streamline hospital operations. Built with Object-Oriented Programming (OOP) principles in C++, it provides a modular and scalable solution for managing patients, doctors, and appointments with persistent data storage. It is ideal for small to medium-sized clinics or as an educational project for learning advanced C++ concepts.

---

## ✨ Features

### 👤 Patient Management
- **Registration**: Add new patients with auto-generated unique IDs.
- **Records**: Store and view detailed profiles (Name, Age, Gender, Disease, Contact).
- **CRUD Operations**: Update existing patient info or delete outdated records.
- **Search & Filter**: Find patients by ID or name; sort the entire list by Name or Age.

### 👨‍⚕️ Doctor Management
- **Specialization**: Track doctors based on their medical expertise and availability.
- **Registry**: Comprehensive list of all active doctors in the facility.
- **Scheduling**: View all appointments assigned to a specific doctor for efficient time management.

### 📅 Appointment System
- **Booking**: Link patients with doctors on specific dates.
- **Tracking**: Real-time view of all scheduled appointments.
- **Cancellations**: Easy removal of canceled or postponed appointments.

### 💾 Data Persistence
- **File Handling**: All data is stored in localized CSV files (`data/`).
- **Auto-Sync**: The system automatically loads data on startup and saves changes on exit, ensuring no progress is lost.

### 📊 Reports & Stats
- **Dashboard**: Quick overview of total patients, doctors, and active appointments.

---

## 🚀 Getting Started

### Prerequisites
- A C++ compiler (G++ 11+ or Clang++).
- Git (optional, for version control).

### Quick Setup & Build
1. **Clone the repository**:
   ```bash
   git clone https://github.com/Neo200411/Hospital_Management.git
   cd Hospital_Management
   ```

2. **Compile the project**:
   ```bash
   g++ src/main.cpp src/HospitalManager.cpp -I src -o hospital_system
   ```

3. **Run the application**:
   ```bash
   ./hospital_system
   ```

---

## 📂 Project Structure
```text
├── src/
│   ├── Patient.h           # Patient entity definition
│   ├── Doctor.h            # Doctor entity definition
│   ├── Appointment.h       # Appointment entity definition
│   ├── HospitalManager.h   # Logic and File I/O handler
│   ├── HospitalManager.cpp # Logic implementation
│   └── main.cpp            # CLI Menu loop
├── data/
│   ├── patients.csv        # Patient data storage
│   ├── doctors.csv         # Doctor data storage
│   └── appointments.csv     # Appointment data storage
└── README.md               # Documentation
```

---

## 🛠️ Built With
- **Language**: C++ (STL)
- **Design Pattern**: Object-Oriented Programming (OOP)
- **Data Format**: CSV (Comma Separated Values)
