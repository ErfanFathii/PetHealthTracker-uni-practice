#include "Pet.h"
#include <iostream>
#include <vector>
#include <fstream>

const std::string DATA_FILE = "pets.db";

void loadPets(std::vector<Pet>& pets) {
    std::ifstream file(DATA_FILE);
    if (!file) return;

    size_t count;
    file >> count;
    file.ignore();

    for (size_t i = 0; i < count; ++i) {
        pets.push_back(Pet::deserialize(file));
    }
}

void savePets(const std::vector<Pet>& pets) {
    std::ofstream file(DATA_FILE);
    file << pets.size() << '\n';
    for (const auto& pet : pets) {
        pet.serialize(file);
    }
}

int main() {
    std::vector<Pet> pets;
    loadPets(pets);

    int choice;
    do {
        std::cout << "\n--- Pet Health Tracking System ---\n";
        std::cout << "1. Add Pet\n";
        std::cout << "2. View All Pets\n";
        std::cout << "3. Update Pet\n";
        std::cout << "4. Exit\n";
        std::cout << "Choice: ";
        std::cin >> choice;
        std::cin.ignore();

        if (choice == 1) {
            std::string name;
            double weight;

            std::cout << "Pet name: ";
            std::getline(std::cin, name);
            std::cout << "Weight (kg): ";
            std::cin >> weight;
            std::cin.ignore();

            pets.emplace_back(name, weight);
        }

        else if (choice == 2) {
            if (pets.empty()) {
                std::cout << "No pets available.\n";
            } else {
                for (const auto& pet : pets) {
                    pet.display();
                }
            }
        }

        else if (choice == 3) {
            std::string name;
            std::cout << "Enter pet name: ";
            std::getline(std::cin, name);

            bool found = false;
            for (auto& pet : pets) {
                if (pet.getName() == name) {
                    found = true;
                    int u;
                    std::cout << "1. Update Weight\n";
                    std::cout << "2. Update Disease Status\n";
                    std::cout << "3. Add Vaccine\n";
                    std::cout << "Choice: ";
                    std::cin >> u;
                    std::cin.ignore();

                    if (u == 1) {
                        double w;
                        std::cout << "New weight: ";
                        std::cin >> w;
                        std::cin.ignore();
                        pet.setWeight(w);
                    }
                    else if (u == 2) {
                        std::string s;
                        std::cout << "Disease status: ";
                        std::getline(std::cin, s);
                        pet.setDiseaseStatus(s);
                    }
                    else if (u == 3) {
                        std::string v, d;
                        std::cout << "Vaccine name: ";
                        std::getline(std::cin, v);
                        std::cout << "Date: ";
                        std::getline(std::cin, d);
                        pet.addVaccine(v, d);
                    }
                    break;
                }
            }

            if (!found) {
                std::cout << "Pet not found.\n";
            }
        }

    } while (choice != 4);

    savePets(pets);
    return 0;
}
