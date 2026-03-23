#include "FileRepository.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

FileRepository::FileRepository(const std::string& filenameBilete, const std::string& filenameBancnote) 
    : filenameBilete(filenameBilete), filenameBancnote(filenameBancnote) {
    loadFromFiles();
}

void FileRepository::loadFromFiles() {
    // Load bilete
    std::ifstream fileBilete(filenameBilete);
    if (!fileBilete.is_open()) {
        throw std::runtime_error("Could not open file: " + filenameBilete);
    }
    
    std::string line;
    while (std::getline(fileBilete, line)) {
        std::stringstream ss(line);
        std::string cod, nume;
        float pret;
        bool accesVIP;
        ss >> cod >> nume >> pret >> accesVIP;
        
        Bilet bilet(cod, nume, pret, accesVIP);
        Repository::adaugaBilet(bilet);
    }
    fileBilete.close();
    
    // Load bancnote
    std::ifstream fileBancnote(filenameBancnote);
    if (!fileBancnote.is_open()) {
        throw std::runtime_error("Could not open file: " + filenameBancnote);
    }
    
    while (std::getline(fileBancnote, line)) {
        std::stringstream ss(line);
        float valoare;
        int numar;
        ss >> valoare >> numar;
        Repository::adaugaBancnote(valoare, numar);
    }
    fileBancnote.close();
}

void FileRepository::saveBilete() {
    std::ofstream fileBilete(filenameBilete);
    if (!fileBilete.is_open()) {
        throw std::runtime_error("Could not open file for writing: " + filenameBilete);
    }
    
    for (const auto& bilet : Repository::getAll()) {
        fileBilete << bilet.getCod() << " " 
                  << bilet.getNume() << " " 
                  << bilet.getPret() << " " 
                  << bilet.getAccesVIP() << "\n";
    }
    fileBilete.close();
}

void FileRepository::saveBancnote() {
    std::ofstream fileBancnote(filenameBancnote);
    if (!fileBancnote.is_open()) {
        throw std::runtime_error("Could not open file for writing: " + filenameBancnote);
    }
    
    for (const auto& pair : Repository::getStocBancnote()) {
        fileBancnote << pair.first << " " << pair.second << "\n";
    }
    fileBancnote.close();
}

void FileRepository::adaugaBilet(const Bilet& b) {
    Repository::adaugaBilet(b);
    saveBilete();
}

void FileRepository::adaugaBancnote(float valoare, int numar) {
    Repository::adaugaBancnote(valoare, numar);
    saveBancnote();
}

bool FileRepository::scadeBancnote(const std::map<float, int>& deScazut) {
    bool result = Repository::scadeBancnote(deScazut);
    if (result) {
        saveBancnote();
    }
    return result;
}

void FileRepository::schimbaBilet(const Bilet& b) {
    Repository::schimbaBilet(b);
    saveBilete();
}

void FileRepository::stergeBilet(const std::string cod) {
    Repository::stergeBilet(cod);
    saveBilete();
} 