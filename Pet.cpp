#include "Pet.h"
#include <iostream>

Pet::Pet(const std::string& name, double weight)
    : name(name), weight(weight), diseaseStatus("Healthy") {}

std::string Pet::getName() const {
    return name;
}

void Pet::setWeight(double weight) {
    this->weight = weight;
}

double Pet::getWeight() const {
    return weight;
}

void Pet::setDiseaseStatus(const std::string& status) {
    diseaseStatus = status;
}

std::string Pet::getDiseaseStatus() const {
    return diseaseStatus;
}

void Pet::addVaccine(const std::string& vaccineName, const std::string& date) {
    vaccines.push_back({vaccineName, date});
}

const std::vector<VaccineRecord>& Pet::getVaccines() const {
    return vaccines;
}

void Pet::display() const {
    std::cout << "\nPet Name: " << name << "\n";
    std::cout << "Weight: " << weight << " kg\n";
    std::cout << "Disease Status: " << diseaseStatus << "\n";
    std::cout << "Vaccines:\n";

    if (vaccines.empty()) {
        std::cout << "  None\n";
    } else {
        for (const auto& v : vaccines) {
            std::cout << "  - " << v.name << " (" << v.date << ")\n";
        }
    }
}

/* -------- Persistence -------- */

void Pet::serialize(std::ostream& out) const {
    out << name << '\n';
    out << weight << '\n';
    out << diseaseStatus << '\n';
    out << vaccines.size() << '\n';
    for (const auto& v : vaccines) {
        out << v.name << '\n';
        out << v.date << '\n';
    }
}

Pet Pet::deserialize(std::istream& in) {
    std::string name, disease;
    double weight;
    size_t vaccineCount;

    std::getline(in, name);
    in >> weight;
    in.ignore();
    std::getline(in, disease);
    in >> vaccineCount;
    in.ignore();

    Pet pet(name, weight);
    pet.setDiseaseStatus(disease);

    for (size_t i = 0; i < vaccineCount; ++i) {
        std::string vName, vDate;
        std::getline(in, vName);
        std::getline(in, vDate);
        pet.addVaccine(vName, vDate);
    }

    return pet;
}
