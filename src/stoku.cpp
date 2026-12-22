#include "stoku.h"
#include <limits>

namespace Stoku {
namespace {

Rezultati vendos(Inventar& inv, int id, int eVjetra, int eReja, const std::string& rruga) {
    if (!inv.ndryshoSasine(id, eReja)) return Rezultati::ProduktiMungon;
    if (!rruga.empty() && !inv.ruaj(rruga)) {
        inv.ndryshoSasine(id, eVjetra); // kthe sasine e meparshme
        return Rezultati::RuajtjaDeshtoi;
    }
    return Rezultati::Sukses;
}

} // namespace

Rezultati pranimi(Inventar& inv, int id, int sasia, const std::string& rruga) {
    if (sasia <= 0) return Rezultati::SasiEPavlefshme;
    const Produkt* p = inv.gjej(id);
    if (!p) return Rezultati::ProduktiMungon;
    if (p->sasia > std::numeric_limits<int>::max() - sasia) return Rezultati::SasiShumeEMadhe;
    return vendos(inv, id, p->sasia, p->sasia + sasia, rruga);
}

Rezultati largimi(Inventar& inv, int id, int sasia, const std::string& rruga) {
    if (sasia <= 0) return Rezultati::SasiEPavlefshme;
    const Produkt* p = inv.gjej(id);
    if (!p) return Rezultati::ProduktiMungon;
    if (sasia > p->sasia) return Rezultati::StokIPamjaftueshem;
    return vendos(inv, id, p->sasia, p->sasia - sasia, rruga);
}

std::vector<Produkt> teUleta(const Inventar& inv) {
    std::vector<Produkt> lista;
    for (const Produkt& p : inv.lista())
        if (p.sasia <= p.minimumi) lista.push_back(p);
    return lista;
}

} // namespace Stoku
