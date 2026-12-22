#pragma once
#include "produktet.h"
#include <string>
#include <vector>

// Moduli i stokut: pranimi, largimi dhe kontrolli i stokut te ulet.
namespace Stoku {

enum class Rezultati {
    Sukses,
    SasiEPavlefshme,   // sasia eshte zero ose negative
    ProduktiMungon,    // nuk ka produkt me kete ID
    StokIPamjaftueshem,// po largohet me shume se sa ka
    SasiShumeEMadhe,   // shuma nuk hyn ne int
    RuajtjaDeshtoi     // skedari nuk u shkrua; sasia mbetet si me pare
};

// Nese jepet "rruga", inventari ruhet ne ate skedar pas ndryshimit.
Rezultati pranimi(Inventar& inv, int id, int sasia, const std::string& rruga = "");
Rezultati largimi(Inventar& inv, int id, int sasia, const std::string& rruga = "");

// Produktet me sasi ne minimum ose me poshte.
std::vector<Produkt> teUleta(const Inventar& inv);

} // namespace Stoku
