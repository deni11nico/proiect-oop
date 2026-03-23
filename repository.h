#pragma once
#include "bilet.h"
#include <vector>
#include <map>

// Clasa pentru gestiunea biletelor si a stocului de bancnote/monede
class Repository {
private:
    std::vector<Bilet> bilete;
    std::map<float, int> stocBancnote; // cheia: valoare bancnota/moneda, valoare: numar
public:
    // Adauga un bilet in repository
    virtual void adaugaBilet(const Bilet& b);

    // Returneaza toate biletele
    std::vector<Bilet> getAll() const;

    // Cauta bilet dupa cod
    Bilet* cautaBilet(const std::string& cod);

    // Modifica un bilet existent
    virtual void schimbaBilet(const Bilet& b);

    // Sterge un bilet dupa cod
    virtual void stergeBilet(const std::string cod);

    // Adauga bancnote/monede in stoc
    virtual void adaugaBancnote(float valoare, int numar);

    // Returneaza stocul de bancnote/monede
    std::map<float, int> getStocBancnote() const;

    // Scade bancnote/monede din stoc (daca exista suficiente)
    virtual bool scadeBancnote(const std::map<float, int>& deScazut);
};
