#include "produktet.h"

#include <cstdio>
#include <fstream>
#include <iostream>

int main() {
    Inventar inv;

    if (inv.shto({0, "Bukë", "Ushqim", 120, 10, 3}) ||
        inv.shto({2, "Qumësht", "Ushqim", -1, 4, 1}) ||
        inv.shto({3, "Ujë", "Pije", 100, -1, 1}) ||
        inv.shto({4, "", "Pije", 100, 1, 1}) ||
        inv.shto({5, "Ujë", "", 100, 1, 1}) || !inv.lista().empty()) {
        std::cerr << "Validimi i produkteve dështoi.\n";
        return 1;
    }

    if (!inv.shto({1, "Bukë e zezë", "Ushqim", 120, 10, 3}) ||
        inv.shto({1, "Qumësht", "Ushqim", 200, 4, 1}) ||
        !inv.gjej(1) || inv.gjej(1)->sasia != 10) {
        std::cerr << "Shtimi ose ID-ja unike e produktit dështoi.\n";
        return 1;
    }

    if (inv.ndrysho(1, "", "Ushqim", 150, 2) ||
        inv.ndrysho(1, "Bukë", "Ushqim", -1, 2) ||
        inv.gjej(1)->cmimiQindarka != 120 ||
        !inv.ndrysho(1, "Bukë e bardhë", "Ushqim", 150, 2) ||
        inv.gjej(1)->cmimiQindarka != 150 ||
        inv.ndryshoSasine(1, -1) || !inv.ndryshoSasine(1, 0) ||
        inv.gjej(1)->sasia != 0) {
        std::cerr << "Ndryshimi ose kontrolli i të dhënave dështoi.\n";
        return 1;
    }

    const std::string skedari = "provat-produktet.txt";
    Inventar iNgarkuar;
    if (!inv.ruaj(skedari) || !iNgarkuar.ngarko(skedari) ||
        !iNgarkuar.gjej(1) || iNgarkuar.gjej(1)->emri != "Bukë e bardhë" ||
        iNgarkuar.gjej(1)->cmimiQindarka != 150 || iNgarkuar.gjej(1)->sasia != 0) {
        std::remove(skedari.c_str());
        std::cerr << "Ruajtja ose ngarkimi i katalogut dështoi.\n";
        return 1;
    }

    {
        std::ofstream iGabuar(skedari);
        iGabuar << "rresht i pavlefshëm\n";
    }
    if (iNgarkuar.ngarko(skedari) || !iNgarkuar.gjej(1) ||
        iNgarkuar.gjej(1)->emri != "Bukë e bardhë") {
        std::remove(skedari.c_str());
        std::cerr << "Ngarkimi i pavlefshëm ndryshoi inventarin.\n";
        return 1;
    }

    std::remove(skedari.c_str());
    if (!iNgarkuar.hiq(1) || iNgarkuar.gjej(1) || iNgarkuar.hiq(1)) {
        std::cerr << "Heqja e produktit dështoi.\n";
        return 1;
    }

    std::cout << "Provat e katalogut kaluan.\n";
    return 0;
}
