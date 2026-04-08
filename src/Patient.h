#ifndef PATIENT_H
#define PATIENT_H

#include <string>
#include <iostream>

class Patient {
public:
    int id;
    std::string name;
    int age;
    std::string gender;
    std::string disease;
    std::string contact;

    Patient() : id(0), age(0) {}
    Patient(int id, std::string name, int age, std::string gender, std::string disease, std::string contact)
        : id(id), name(name), age(age), gender(gender), disease(disease), contact(contact) {}

    void display() const {
        std::cout << "ID: " << id << " | Name: " << name << " | Age: " << age
                  << " | Gender: " << gender << " | Disease: " << disease
                  << " | Contact: " << contact << std::endl;
    }

    std::string toCSV() const {
        return std::to_string(id) + "," + name + "," + std::to_string(age) + "," + gender + "," + disease + "," + contact;
    }
};

#endif
