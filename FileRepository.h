#pragma once
#include "repository.h"
#include <string>

// Repository that loads and saves data from/to files
class FileRepository : public Repository {
private:
    std::string filenameBilete;
    std::string filenameBancnote;
    
    // Load data from files
    void loadFromFiles();
    
    // Save data to files
    void saveBilete();
    void saveBancnote();
    
public:
    // Constructor
    FileRepository(const std::string& filenameBilete, const std::string& filenameBancnote);
    
    // Override methods to save after modification
    void adaugaBilet(const Bilet& b) override;
    void adaugaBancnote(float valoare, int numar) override;
    void schimbaBilet(const Bilet& b) override;
    void stergeBilet(const std::string cod) override;
    bool scadeBancnote(const std::map<float, int>& deScazut) override;
}; 