#include "validator.h"
#include <string>

void ValidatorBilet::valideaza(const Bilet& bilet) {
    std::string erori;

    if (bilet.getCod().empty()) {
        erori += "Codul nu poate fi vid!\n";
    }
    if (bilet.getNume().empty()) {
        erori += "Numele nu poate fi vid!\n";
    }
    if (bilet.getPret() < 0) {
        erori += "Pretul nu poate fi negativ!\n";
    }
    if (!erori.empty()) {
        throw ExceptieValidare(erori);
    }
}
