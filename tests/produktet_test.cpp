#include "shitjet.h"
#include "produktet.h"
#include <cassert>
#include <iostream>

int main() {
    RegjistriShitjeve reg;

    // Testo refuzimin e te dhenave te pavlefshme
    assert(!reg.regjistroShitje(0, "Qumesht", 2, 120, "2026-12-19"));
    assert(!reg.regjistroShitje(1, "", 2, 120, "2026-12-19"));
    assert(!reg.regjistroShitje(1, "Qumesht", 0, 120, "2026-12-19"));
    assert(!reg.regjistroShitje(1, "Qumesht", 2, -50, "2026-12-19"));

    // Testo regjistrimin e shitjeve valide
    assert(reg.regjistroShitje(1, "Qumesht", 2, 120, "2026-12-19")); // 240 cente
    assert(reg.regjistroShitje(2, "Buke", 3, 50, "2026-12-19"));     // 150 cente

    assert(reg.llogaritSasinTotaleTeShitur() == 5);
    assert(reg.llogaritTeArdhuratTotaleCente() == 390);
    assert(RegjistriShitjeve::formatoEur(390) == "3.90 EUR");

    // Testo ruajtjen dhe ngarkimin
    assert(reg.ruajNeSkedar("test_shitjet_tmp.txt"));
    RegjistriShitjeve reg2;
    assert(reg2.ngarkoNgaSkedari("test_shitjet_tmp.txt"));
    assert(reg2.llogaritTeArdhuratTotaleCente() == 390);

    // Testo shitjen e lidhur me stokun
    Inventar inv;
    Produkt p;
    p.id = 10;
    p.emri = "Kafe";
    p.kategoria = "Pije";
    p.cmimiQindarka = 250;
    p.sasia = 5;
    p.minimumi = 1;
    assert(inv.shto(p));

    RegjistriShitjeve regStok;
    // Shitje valide: duhet te zvogeloje stokun nga 5 ne 3
    assert(regStok.regjistroShitjeMeStok(inv, 10, 2, "2026-12-19"));
    const auto* prodPas = inv.gjej(10);
    assert(prodPas != nullptr && prodPas->sasia == 3);
    assert(regStok.llogaritSasinTotaleTeShitur() == 2);
    assert(regStok.llogaritTeArdhuratTotaleCente() == 500);

    // Shitje me sasi me te madhe se stoku: duhet te refuzohet dhe stoku te mbetet 3
    assert(!regStok.regjistroShitjeMeStok(inv, 10, 10, "2026-12-19"));
    assert(inv.gjej(10)->sasia == 3);

    // Shitje per produkt qe nuk ekziston: duhet te refuzohet
    assert(!regStok.regjistroShitjeMeStok(inv, 999, 1, "2026-12-19"));

    std::cout << "Te gjitha provat e shitjeve kaluan me sukses!\n";
    return 0;
}
