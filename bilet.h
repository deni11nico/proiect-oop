#pragma once
#include <string>

// Clasa pentru entitatea Bilet
class Bilet {
private:
    std::string cod;
    std::string nume;
    float pret;
    bool accesVIP;
public:
    // Constructor pentru bilet
    Bilet(const std::string& cod, const std::string& nume, float pret, bool accesVIP);

    // Returneaza codul biletului
    std::string getCod() const;

    // Returneaza numele tipului de bilet
    std::string getNume() const;

    // Returneaza pretul biletului
    float getPret() const;

    // Returneaza daca biletul are acces VIP
    bool getAccesVIP() const;

    // Seteaza codul biletului
    void setCod(const std::string& cod);

    // Seteaza numele tipului de bilet
    void setNume(const std::string& nume);

    // Seteaza pretul biletului
    void setPret(float pret);

    // Seteaza daca biletul are acces VIP
    void setAccesVIP(bool accesVIP);
};
