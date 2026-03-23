#include "bilet.h"
#include "repository.h"
#include "service.h"
#include "FileRepository.h"
#include "validator.h"
#include "exceptii.h"

#include <cassert>
#include <cmath>
#include <fstream>
#include <iostream>
#include <filesystem>

void testEntitate() {
    Bilet b("A1", "Standard", 100.50f, false);
    assert(b.getCod() == "A1");
    assert(b.getNume() == "Standard");
    assert(std::abs(b.getPret() - 100.50f) < 0.001f);
    assert(!b.getAccesVIP());

    b.setPret(150.75f);
    assert(std::abs(b.getPret() - 150.75f) < 0.001f);

    std::cout << "testEntitate: PASS\n";
}

void testRepo() {
    Repository repo;
    Bilet b1("A1", "Standard", 100.00f, false);
    Bilet b2("B2", "VIP", 300.00f, true);
    repo.adaugaBilet(b1);
    repo.adaugaBilet(b2);
    assert(repo.getAll().size() == 2);
    assert(repo.cautaBilet("A1")->getNume() == "Standard");

    repo.adaugaBancnote(10.0f, 2);
    repo.adaugaBancnote(0.50f, 5);

    auto stoc = repo.getStocBancnote();
    assert(stoc[10.0f] == 2);
    assert(stoc[0.50f] == 5);

    std::map<float, int> deScazut = {{10.0f, 1}, {0.50f, 2}};
    assert(repo.scadeBancnote(deScazut));
    stoc = repo.getStocBancnote();
    assert(stoc[10.0f] == 1);
    assert(stoc[0.50f] == 3);

    assert(!repo.scadeBancnote({{10.0f, 5}}));

    repo.schimbaBilet(Bilet("A1", "Standard", 102.50f, true));
    assert(repo.cautaBilet("A1")->getAccesVIP());

    repo.stergeBilet("A1");
    assert(repo.cautaBilet("A1") == nullptr);

    std::cout << "testRepo: PASS\n";
}

void testService() {
    Repository repo;
    ValidatorBilet validator;
    Service service(repo, validator);

    service.adaugaBilet(Bilet("A1", "Standard", 102.50f, false));
    service.adaugaBilet(Bilet("B2", "VIP", 300.00f, true));

    service.adaugaBancnote(5.0f, 1);
    service.adaugaBancnote(1.0f, 2);
    service.adaugaBancnote(0.50f, 1);

    std::map<float, int> rest;
    assert(service.achizitioneazaBilet("A1", 110.00f, rest));
    float sumaRest = 0.0f;
    for (auto& p : rest) sumaRest += p.first * p.second;
    assert(std::abs(sumaRest - 7.50f) < 0.01f);

    assert(!service.achizitioneazaBilet("A1", 112.50f, rest));

    service.adaugaBancnote(0.50f, 1);
    assert(service.achizitioneazaBilet("A1", 102.50f, rest));
    assert(rest.empty());

    service.schimbaBilet(Bilet("A1", "Standard Plus", 102.50f, false));
    assert(service.getAllBilete()[0].getNume() == "Standard Plus");

    service.stergeBilet("A1");
    assert(service.getAllBilete().size() == 1);
    assert(service.getAllBilete()[0].getNume() == "VIP");

    std::cout << "testService: PASS\n";
}

void testFileRepo() {
    std::string testBileteFile = "test_bilete.txt";
    std::string testMoneyFile = "test_money.txt";

    {
        std::ofstream bileteFile(testBileteFile);
        bileteFile << "A1 Standard 100.50 0\n";
        bileteFile << "B2 VIP 200.00 1\n";
        bileteFile.close();

        std::ofstream moneyFile(testMoneyFile);
        moneyFile << "5.00 3\n";
        moneyFile << "10.00 2\n";
        moneyFile.close();
    }

    FileRepository fileRepo(testBileteFile, testMoneyFile);
    auto bilete = fileRepo.getAll();
    assert(bilete.size() == 2);

    auto stocBancnote = fileRepo.getStocBancnote();
    assert(stocBancnote[5.00f] == 3);
    assert(stocBancnote[10.00f] == 2);

    fileRepo.adaugaBilet(Bilet("C3", "Special", 150.75f, true));
    FileRepository newFileRepo(testBileteFile, testMoneyFile);
    assert(newFileRepo.getAll().size() == 3);

    fileRepo.adaugaBancnote(20.00f, 5);
    FileRepository anotherRepo(testBileteFile, testMoneyFile);
    assert(anotherRepo.getStocBancnote()[20.00f] == 5);

    assert(fileRepo.scadeBancnote({{5.00f, 1}, {10.00f, 1}}));

    FileRepository finalRepo(testBileteFile, testMoneyFile);
    assert(finalRepo.getStocBancnote()[5.00f] == 2);
    assert(finalRepo.getStocBancnote()[10.00f] == 1);

    finalRepo.schimbaBilet(Bilet("B2", "VIP", 300.00f, true));
    assert(finalRepo.cautaBilet("B2")->getPret() == 300.00f);

    finalRepo.stergeBilet("B2");
    assert(finalRepo.cautaBilet("B2") == nullptr);

    std::remove(testBileteFile.c_str());
    std::remove(testMoneyFile.c_str());

    std::cout << "testFileRepo: PASS\n";
}

void testFiltrareVIP() {
    Repository repo;
    ValidatorBilet validator;
    Service service(repo, validator);

    service.adaugaBilet(Bilet("A1", "Standard", 100.0f, false));
    service.adaugaBilet(Bilet("B2", "VIP", 300.0f, true));
    service.adaugaBilet(Bilet("C3", "Special", 150.0f, true));
    service.adaugaBilet(Bilet("D4", "Economy", 50.0f, false));

    auto vipBilete = service.filtreazaVIP(true);
    assert(vipBilete.size() == 2);
    for (auto& b : vipBilete) {
        assert(b.getAccesVIP());
    }

    auto nonVipBilete = service.filtreazaVIP(false);
    assert(nonVipBilete.size() == 2);
    for (auto& b : nonVipBilete) {
        assert(!b.getAccesVIP());
    }

    std::cout << "testFiltrareVIP: PASS\n";
}

void testValidator() {
    ValidatorBilet validator;
    try {
        Bilet invalid("", "", -1, false);
        validator.valideaza(invalid);
        assert(false); // ar trebui să arunce
    } catch (const ExceptieValidare& e) {
        std::cout << "testValidator: PASS -> " << e.what() << '\n';
    }
}

void testAll() {
    testEntitate();
    testRepo();
    testService();
    testFileRepo();
    testFiltrareVIP();
    testValidator();
    std::cout << "Toate testele au trecut!\n";
}
