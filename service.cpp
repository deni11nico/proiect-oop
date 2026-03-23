#include "service.h"
#include <algorithm>
#include <stdexcept>

void Service::adaugaBilet(const Bilet& bilet) {
    validator.valideaza(bilet);
    if (repo.cautaBilet(bilet.getCod()) != nullptr) {
        throw ExceptieRepository("Bilet cu codul '" + bilet.getCod() + "' deja exista!");
    }
    repo.adaugaBilet(bilet);
}

std::vector<Bilet> Service::getAllBilete() const {
    return repo.getAll();
}

void Service::adaugaBancnote(float valoare, int cantitate) {
    repo.adaugaBancnote(valoare, cantitate);
}

std::map<float, int> Service::getStocBancnote() const {
    return repo.getStocBancnote();
}

bool Service::achizitioneazaBilet(const std::string& cod, float sumaPlatita, std::map<float, int>& rest) {
    Bilet* bilet = repo.cautaBilet(cod);
    if (bilet == nullptr) {
        throw ExceptieRepository("Biletul cu codul '" + cod + "' nu exista!");
    }
    float pret = bilet->getPret();
    if (sumaPlatita < pret) {
        throw ExceptieRepository("Suma platita este mai mica decat pretul biletului!");
    }

    float sumaRest = sumaPlatita - pret;
    rest.clear();

    // Calculeaza restul, incearca sa scada bancnotele din stoc pentru rest
    if (sumaRest > 0.001f) {
        // Stocul curent
        auto stoc = repo.getStocBancnote();

        // Vector de bancnote sortat descrescator (pentru rest)
        std::vector<float> bancnote;
        for (auto& p : stoc)
            bancnote.push_back(p.first);
        std::sort(bancnote.begin(), bancnote.end(), std::greater<float>());

        std::map<float, int> restPropus;

        float restRam = sumaRest;

        for (float val : bancnote) {
            int maxBancnote = static_cast<int>(restRam / val);
            int cantDisponibila = stoc[val];
            int cantDeDat = std::min(maxBancnote, cantDisponibila);
            if (cantDeDat > 0) {
                restPropus[val] = cantDeDat;
                restRam -= val * cantDeDat;
                // Rotunjire pentru probleme floating
                if (restRam < 0.001f)
                    restRam = 0;
            }
        }

        if (restRam > 0) {
            // Nu se poate da restul exact
            return false;
        }

        // Scade bancnotele folosite pentru rest
        if (!repo.scadeBancnote(restPropus)) {
            return false; // daca nu se poate scade, return false
        }

        rest = restPropus;
    }

    return true;
}

void Service::schimbaBilet(const Bilet& bilet) {
    validator.valideaza(bilet);
    if (repo.cautaBilet(bilet.getCod()) == nullptr) {
        throw ExceptieRepository("Biletul cu codul '" + bilet.getCod() + "' nu exista!");
    }
    repo.schimbaBilet(bilet);
}

void Service::stergeBilet(const std::string& cod) {
    if (repo.cautaBilet(cod) == nullptr) {
        throw ExceptieRepository("Biletul cu codul '" + cod + "' nu exista!");
    }
    repo.stergeBilet(cod);
}

std::vector<Bilet> Service::filtreazaVIP(bool accesVIP) const {
    std::vector<Bilet> filtrate;
    for (const auto& bilet : repo.getAll()) {
        if (bilet.getAccesVIP() == accesVIP) {
            filtrate.push_back(bilet);
        }
    }
    return filtrate;
}
