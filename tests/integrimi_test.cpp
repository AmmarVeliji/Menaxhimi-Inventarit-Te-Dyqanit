#include "produktet.h"
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

namespace {
struct Shitje {
    int id;
    int sasia;
    std::int64_t cmimiQindarka;
};
} // namespace

int main() {
    const std::string skedarTest = "test_integrimi_inventari.txt";
    std::remove(skedarTest.c_str());

    Inventar inv;
    assert(inv.shto({1, "Uje", "Pije", 50, 10, 3}));

    const Produkt* p = inv.gjej(1);
    assert(p != nullptr);
    assert(p->sasia == 10);

    std::vector<Shitje> shitje;
    const int sasiaShitur = 4;
    assert(sasiaShitur <= p->sasia);
    assert(inv.ndryshoSasine(1, p->sasia - sasiaShitur));
    shitje.push_back({1, sasiaShitur, p->cmimiQindarka});

    assert(inv.ruaj(skedarTest));

    Inventar ngarkuar;
    assert(ngarkuar.ngarko(skedarTest));
    const Produkt* p2 = ngarkuar.gjej(1);
    assert(p2 != nullptr);
    assert(p2->sasia == 6);

    std::int64_t totaliQindarka = 0;
    for (const auto& s : shitje) totaliQindarka += s.cmimiQindarka * s.sasia;
    assert(totaliQindarka == 200);

    std::remove(skedarTest.c_str());
    return 0;
}
