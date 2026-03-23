#include "bilet.h"

Bilet::Bilet(const std::string& cod, const std::string& nume, float pret, bool accesVIP) {
    this->cod = cod;
    this->nume = nume;
    this->pret = pret;
    this->accesVIP = accesVIP;
}

std::string Bilet::getCod() const {
    return cod;
}

std::string Bilet::getNume() const {
    return nume;
}

float Bilet::getPret() const { return pret; }

bool Bilet::getAccesVIP() const { return accesVIP; }

void Bilet::setCod(const std::string& cod) { 
    this->cod = cod; 
}

void Bilet::setNume(const std::string& nume) {
    this->nume = nume;
}

void Bilet::setPret(float pret) {
    this->pret = pret;
}

void Bilet::setAccesVIP(bool accesVIP) {
    this->accesVIP = accesVIP;
}
