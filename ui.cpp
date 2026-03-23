#include "ui.h"
#include "exceptii.h"
#include <iostream>
#include <iomanip>
#include <limits>

UI::UI(Service& service) : service(service) {}

void UI::adaugaBilet() {
    std::string cod, nume;
    float pret;
    int vip;

    std::cout << "Cod: ";
    std::cin >> cod;
    std::cout << "Nume: ";
    std::cin >> nume;
    
    std::cout << "Pret: ";
    while (!(std::cin >> pret)) {
        std::cout << "Pret invalid! Introduceti un numar: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    
    std::cout << "Acces VIP (1 = da, 0 = nu): ";
    while (!(std::cin >> vip) || (vip != 0 && vip != 1)) {
        std::cout << "Optiune invalida! Introduceti 0 sau 1: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    try {
        service.adaugaBilet(Bilet(cod, nume, pret, vip == 1));
        std::cout << "Bilet adaugat cu succes.\n";
    } catch (const ExceptieValidare& ex) {
        std::cout << "Eroare validare: " << ex.what() << "\n";
    } catch (const ExceptieRepository& ex) {
        std::cout << "Eroare repository: " << ex.what() << "\n";
    }
}

void UI::afiseazaBilete() {
    auto bilete = service.getAllBilete();
    std::cout << "Lista de bilete:\n";
    for (const auto& b : bilete) {
        std::cout << "Cod: " << b.getCod()
                  << " | Nume: " << b.getNume()
                  << " | Pret: " << std::fixed << std::setprecision(2) << b.getPret()
                  << " | VIP: " << (b.getAccesVIP() ? "DA" : "NU") << "\n";
    }
}

void UI::adaugaBancnote() {
    float val;
    int cant;
    
    std::cout << "Valoare moneda/bancnota: ";
    while (!(std::cin >> val)) {
        std::cout << "Valoare invalida! Introduceti un numar: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    
    std::cout << "Cantitate: ";
    while (!(std::cin >> cant)) {
        std::cout << "Cantitate invalida! Introduceti un numar intreg: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    
    service.adaugaBancnote(val, cant);
    std::cout << "Bani adaugati.\n";
}

void UI::achizitioneazaBilet() {
    std::string cod;
    float suma;
    
    std::cout << "Cod bilet: ";
    std::cin >> cod;
    
    std::cout << "Suma platita: ";
    while (!(std::cin >> suma)) {
        std::cout << "Suma invalida! Introduceti un numar: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    std::map<float, int> rest;
    try {
        if (service.achizitioneazaBilet(cod, suma, rest)) {
            std::cout << "Achizitie reusita. Restul primit:\n";
            for (auto& p : rest) {
                std::cout << p.first << " lei x " << p.second << "\n";
            }
            if (rest.empty()) {
                std::cout << "Fara rest.\n";
            }
        } else {
            std::cout << "Nu se poate da restul exact.\n";
        }
    } catch (const std::exception& e) {
        std::cout << "Eroare: " << e.what() << "\n";
    }
}

void UI::afiseazaStocBancnote() {
    auto stoc = service.getStocBancnote();
    std::cout << "Stoc bani:\n";
    for (auto& p : stoc) {
        std::cout << p.first << " lei x " << p.second << "\n";
    }
}

void UI::schimbaBilet() {
    std::string cod, nume;
    float pret;
    int vip;

    std::cout << "Codul biletului de modificat: ";
    std::cin >> cod;
    std::cout << "Nume nou: ";
    std::cin >> nume;
    
    std::cout << "Pret nou: ";
    while (!(std::cin >> pret)) {
        std::cout << "Pret invalid! Introduceti un numar: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    
    std::cout << "Acces VIP nou (1 = da, 0 = nu): ";
    while (!(std::cin >> vip) || (vip != 0 && vip != 1)) {
        std::cout << "Optiune invalida! Introduceti 0 sau 1: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    try {
        service.schimbaBilet(Bilet(cod, nume, pret, vip == 1));
        std::cout << "Bilet modificat cu succes.\n";
    } catch (const std::exception& e) {
        std::cout << "Eroare: " << e.what() << "\n";
    }
}

void UI::stergeBilet() {
    std::string cod;
    std::cout << "Codul biletului de sters: ";
    std::cin >> cod;

    try {
        service.stergeBilet(cod);
        std::cout << "Bilet sters cu succes.\n";
    } catch (const std::exception& e) {
        std::cout << "Eroare: " << e.what() << "\n";
    }
}

void UI::filtreazaBileteVIP() {
    int opt;
    
    std::cout << "Filtrare bilete VIP (1 = doar VIP, 0 = fara VIP): ";
    while (!(std::cin >> opt) || (opt != 0 && opt != 1)) {
        std::cout << "Optiune invalida! Introduceti 0 sau 1: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    
    bool vip = (opt == 1);
    auto bilete = service.filtreazaVIP(vip);
    
    std::cout << "Lista de bilete filtrate:\n";
    for (const auto& b : bilete) {
        std::cout << "Cod: " << b.getCod()
                  << " | Nume: " << b.getNume()
                  << " | Pret: " << std::fixed << std::setprecision(2) << b.getPret()
                  << " | VIP: " << (b.getAccesVIP() ? "DA" : "NU") << "\n";
    }
}

void UI::run() {
    while (true) {
        std::cout << "\n==== MENIU ====\n";
        std::cout << "1. Adauga bilet\n";
        std::cout << "2. Modifica bilet\n";
        std::cout << "3. Sterge bilet\n";
        std::cout << "4. Afiseaza toate biletele\n";
        std::cout << "5. Achizitioneaza bilet\n";
        std::cout << "6. Filtrare bilete dupa VIP\n";
        std::cout << "7. Adauga bani in aparat\n";
        std::cout << "8. Afiseaza stoc de bani\n";
        std::cout << "0. Iesire\n";
        std::cout << "Alegeti optiunea: ";

        int opt;
        while (!(std::cin >> opt)) {
            std::cout << "Optiune invalida! Introduceti un numar: ";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        switch (opt) {
            case 1: adaugaBilet(); break;
            case 2: schimbaBilet(); break;
            case 3: stergeBilet(); break;
            case 4: afiseazaBilete(); break;
            case 5: achizitioneazaBilet(); break;
            case 6: filtreazaBileteVIP(); break;
            case 7: adaugaBancnote(); break;
            case 8: afiseazaStocBancnote(); break;
            case 0: std::cout << "La revedere!\n"; return;
            default: std::cout << "Optiune invalida.\n"; break;
        }
    }
}
