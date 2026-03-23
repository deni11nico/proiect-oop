#pragma once
#include "repository.h"
#include "bilet.h"
#include "validator.h"
#include "exceptii.h"
#include <vector>
#include <map>

class Service {
private:
    Repository& repo;
    ValidatorBilet& validator;

public:
    // Constructor
    Service(Repository& repo, ValidatorBilet& validator) : repo(repo), validator(validator){}

    // Adauga un bilet, cu validare si exceptii
    void adaugaBilet(const Bilet& bilet);

    // Returneaza toate biletele
    std::vector<Bilet> getAllBilete() const;

    // Adauga bancnote/monede in stoc
    void adaugaBancnote(float valoare, int cantitate);

    // Afiseaza stocul de bancnote/monede
    std::map<float, int> getStocBancnote() const;

    // Achizitioneaza un bilet, calculeaza rest si scade bancnotele
    bool achizitioneazaBilet(const std::string& cod, float sumaPlatita, std::map<float, int>& rest);

    // Schimba un bilet existent
    void schimbaBilet(const Bilet& bilet);

    // Sterge un bilet dupa cod
    void stergeBilet(const std::string& cod);

    // Filtreaza bilete dupa acces VIP
    std::vector<Bilet> filtreazaVIP(bool accesVIP) const;
};
