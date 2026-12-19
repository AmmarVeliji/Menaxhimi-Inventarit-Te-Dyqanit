#include "shitjet.h"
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

    std::cout << "Te gjitha provat e shitjeve kaluan me sukses!\n";
    return 0;
}
