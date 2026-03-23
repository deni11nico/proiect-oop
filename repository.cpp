#include "repository.h"
#include <algorithm>

// Adauga un bilet in repository
void Repository::adaugaBilet(const Bilet& b) {
    bilete.push_back(b);
}

// Returneaza toate biletele
std::vector<Bilet> Repository::getAll() const {
    return bilete;
}

// Cauta bilet dupa cod
Bilet* Repository::cautaBilet(const std::string& cod) {
    for (auto& b : bilete) {
        if (b.getCod() == cod)
            return &b;
    }
    return nullptr;
}

// Adauga bancnote/monede in stoc
void Repository::adaugaBancnote(float valoare, int numar) {
    stocBancnote[valoare] += numar;
}

// Returneaza stocul de bancnote/monede
std::map<float, int> Repository::getStocBancnote() const {
    return stocBancnote;
}

// Scade bancnote/monede din stoc (daca exista suficiente)
bool Repository::scadeBancnote(const std::map<float, int>& deScazut) {
    // Verifica daca exista suficiente bancnote/monede
    for (const auto& p : deScazut) {
        if (stocBancnote[p.first] < p.second)
            return false;
    }
    // Scade efectiv
    for (const auto& p : deScazut) {
        stocBancnote[p.first] -= p.second;
    }
    return true;
}

// Modifica un bilet existent
void Repository::schimbaBilet(const Bilet& b) {
    for (auto& bilet : bilete) {
        if (bilet.getCod() == b.getCod()) {
            bilet = b;
            return;
        }
    }
}

// Sterge un bilet dupa cod
void Repository::stergeBilet(const std::string cod) {
    auto it = std::remove_if(bilete.begin(), bilete.end(), 
                            [&cod](const Bilet& b) { return b.getCod() == cod; });
    if (it != bilete.end()) {
        bilete.erase(it, bilete.end());
    }
}
