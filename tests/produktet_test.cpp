#include "produktet.h"
#include <cstdio>
#include <iostream>

int main() {
    Inventar i;
    if (i.shto({0, "Bukë", "Ushqim", 120, 10, 3}) ||
        i.shto({2, "Qumësht", "Ushqim", -1, 4, 1}) ||
        i.shto({3, "Ujë", "Pije", 100, -1, 1}) ||
        i.shto({4, "", "Pije", 100, 1, 1}) || !i.lista().empty()) {
        std::cerr << "Validimi i produkteve dështoi.\n"; return 1;
    }
    if (!i.shto({1, "Bukë", "Ushqim", 120, 10, 3}) ||
        i.shto({1, "Qumësht", "Ushqim", 200, 4, 1}) ||
        !i.gjej(1) || i.gjej(1)->sasia != 10 ||
        i.ndrysho(1, "", "Ushqim", 150, 2) ||
        i.ndrysho(1, "Bukë", "Ushqim", -1, 2) ||
        i.gjej(1)->cmimiQindarka != 120 ||
        !i.ndrysho(1, "Bukë e zezë", "Ushqim", 150, 2) ||
        i.gjej(1)->cmimiQindarka != 150) {
        std::cerr << "Prova e katalogut dështoi.\n"; return 1;
    }
    const std::string file = "provat-inventari.tmp";
    Inventar j;
    bool ruajtur = i.ruaj(file);
    bool ngarkuar = ruajtur && j.ngarko(file);
    std::remove(file.c_str());
    if (!ngarkuar || !j.gjej(1) || j.gjej(1)->cmimiQindarka != 150 ||
        !j.hiq(1) || j.gjej(1)) {
        std::cerr << "Prova e ruajtjes ose heqjes dështoi.\n"; return 1;
    }
    std::cout << "Provat e katalogut dhe ruajtjes kaluan.\n";
}
