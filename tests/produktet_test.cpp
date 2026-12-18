#include "produktet.h"
#include <iostream>

int main() {
    Inventar i;
    if (!i.shto({1, "Bukë", "Ushqim", 120, 10, 3}) ||
        i.shto({1, "Qumësht", "Ushqim", 200, 4, 1}) ||
        !i.gjej(1) || i.gjej(1)->sasia != 10 ||
        !i.ndrysho(1, "Bukë e zezë", "Ushqim", 150, 2) ||
        i.gjej(1)->cmimiQindarka != 150 || !i.hiq(1) || i.gjej(1)) {
        std::cerr << "Prova e katalogut dështoi.\n"; return 1;
    }
    std::cout << "Prova e katalogut kaloi.\n";
}
