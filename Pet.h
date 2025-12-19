#ifndef PET_H
#define PET_H

#include <string>
#include <vector>

struct VaccineRecord {
    std::string name;
    std::string date;
};

class Pet { 
private:
    std::string name;
    double weight;
    std::string diseaseStatus;
    std::vector<VaccineRecord> vaccines;

public:
    Pet(const std::string& name, double weight);

    std::string getName() const;

    void setWeight(double weight);
    double getWeight() const;

    void setDiseaseStatus(const std::string& status);
    std::string getDiseaseStatus() const;

    void addVaccine(const std::string& vaccineName, const std::string& date);
    const std::vector<VaccineRecord>& getVaccines() const;

    void display() const;

    /* Persistence helpers */
    void serialize(std::ostream& out) const;
    static Pet deserialize(std::istream& in);
};

#endif
