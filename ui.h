#pragma once
#include "service.h"

// Clasa pentru meniu
class UI {
private:
    Service& service;

    // Functii pentru fiecare optiune de meniu
    void adaugaBilet();
    void afiseazaBilete();
    void adaugaBancnote();
    void achizitioneazaBilet();
    void afiseazaStocBancnote();
    void schimbaBilet();
    void stergeBilet();
    void filtreazaBileteVIP();

public:
    // Constructor pentru UI
    UI(Service& service);

    // Ruleaza meniul principal
    void run();
};
