#pragma once
#include <exception>
#include <string>

class ExceptieValidare : public std::exception {
private:
    std::string mesaj;
public:
    explicit ExceptieValidare(const std::string& msg) : mesaj(msg) {}
    const char* what() const noexcept override {
        return mesaj.c_str();
    }
};

class ExceptieRepository : public std::exception {
private:
    std::string mesaj;
public:
    explicit ExceptieRepository(const std::string& msg) : mesaj(msg) {}
    const char* what() const noexcept override {
        return mesaj.c_str();
    }
};
