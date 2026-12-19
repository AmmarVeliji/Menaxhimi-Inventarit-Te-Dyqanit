#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>

#include "../menu_adea.h"
#include <cstdint>
#include <filesystem>
#include <iostream>
#include <limits>
#include <string>

int main() {
    const std::string skedarTesti = "test_inventari.txt";
    std::error_code ec;
    std::filesystem::remove(skedarTesti, ec);

    Inventar inv;
    assert(inv.shto({1, "Laps", "Zyrë", 100, 10, 3}));

    // 1. Pranim stoku: 10 + 5 = 15
    assert(AdeaMenu::pranimStoku(inv, 1, 5));
    assert(inv.gjej(1) != nullptr);
    assert(inv.gjej(1)->sasia == 15);

    // 2. Largim stoku: kthejmë te 10, pastaj -3 = 7
    assert(inv.ndryshoSasine(1, 10));
    assert(AdeaMenu::largimStoku(inv, 1, 3));
    assert(inv.gjej(1)->sasia == 7);

    // 3. Shitje: refuzohet nëse stoku nuk mjafton (20 > 7)
    AdeaMenu::StatistikaSesioni stat;
    assert(!AdeaMenu::shitje(inv, stat, 1, 20));
    assert(inv.gjej(1)->sasia == 7);
    assert(stat.totalShitjeQindarka == 0);

    // 4. Shitje e vlefshme: 7 - 2 = 5, të ardhura = 200 centë
    assert(AdeaMenu::shitje(inv, stat, 1, 2));
    assert(inv.gjej(1)->sasia == 5);
    assert(stat.totalShitjeQindarka == 200);

    // Refuzim kur tejkalohet kufiri i të ardhurave -> stoku nuk zbritet
    stat.totalShitjeQindarka = std::numeric_limits<std::uint64_t>::max() - 50;
    assert(!AdeaMenu::shitje(inv, stat, 1, 1));
    assert(inv.gjej(1)->sasia == 5);
    stat.totalShitjeQindarka = 200;

    // 5. Ruajtja dhe rileximi nga skedari
    assert(inv.ruaj(skedarTesti));
    Inventar invRilexuar;
    assert(invRilexuar.ngarko(skedarTesti));
    assert(invRilexuar.gjej(1) != nullptr);
    assert(invRilexuar.gjej(1)->sasia == 5);

    std::filesystem::remove(skedarTesti, ec);
    std::cout << "Te gjitha testet kaluan me sukses!\n";
    return 0;
}
