#include "FileRepository.h"
#include "service.h"
#include "UI.h"
#include "test.h"
#include "validator.h"

int main() {
    testAll();
    FileRepository repo("..//data//untold.txt", "..//data//money.txt");
    ValidatorBilet validator;
    Service service(repo, validator);
    UI ui(service);
    ui.run();
    return 0;
}
