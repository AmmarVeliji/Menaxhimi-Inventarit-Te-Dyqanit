#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>

#include "stoku.h"
#include <cstdio>
#include <limits>

int main() {
    using Stoku::Rezultati;
    const char* skedari = "test_stoku_inventari.txt";
    Inventar inv;
    assert(inv.shto({1, "Laps", "Zyre", 100, 10, 3}));

    // Pranimi
    assert(Stoku::pranimi(inv, 1, 5) == Rezultati::Sukses);
    assert(inv.gjej(1)->sasia == 15);

    // Largimi dhe ruajtja
    assert(Stoku::largimi(inv, 1, 12, skedari) == Rezultati::Sukses);
    Inventar rilexuar;
    assert(rilexuar.ngarko(skedari));
    assert(rilexuar.gjej(1)->sasia == 3);

    // Rastet e refuzuara nuk e ndryshojne stokun
    assert(Stoku::largimi(inv, 1, 4) == Rezultati::StokIPamjaftueshem);
    assert(Stoku::pranimi(inv, 1, 0) == Rezultati::SasiEPavlefshme);
    assert(Stoku::largimi(inv, 1, -2) == Rezultati::SasiEPavlefshme);
    assert(Stoku::pranimi(inv, 99, 1) == Rezultati::ProduktiMungon);
    assert(Stoku::largimi(inv, 99, 1) == Rezultati::ProduktiMungon);
    assert(Stoku::pranimi(inv, 1, std::numeric_limits<int>::max()) == Rezultati::SasiShumeEMadhe);
    assert(Stoku::pranimi(inv, 1, 1, "dosje_qe_nuk_ekziston/x.txt") == Rezultati::RuajtjaDeshtoi);
    assert(inv.gjej(1)->sasia == 3);

    // Stoku i ulet: sasia 3, minimumi 3
    assert(Stoku::teUleta(inv).size() == 1);
    assert(Stoku::pranimi(inv, 1, 1) == Rezultati::Sukses);
    assert(Stoku::teUleta(inv).empty());

    std::remove(skedari);
    return 0;
}
