#include "../menu_adea.h"
#include <cassert>
#include <filesystem>
#include <iostream>
#include <string>

int main() {
    const std::string skedarTesti = "test_inventari.txt";
    std::error_code ec;
    std::filesystem::remove(skedarTesti, ec);

    Inventar inv;
    assert(inv.shto({1, "Laps", "Zyrë", 100, 10, 3}));

    // 1. Pranim stoku: 10 + 5 = 15
    AdeaMenu::pranimStoku(inv, 1, 5);
    assert(inv.gjej(1) != nullptr);
    assert(inv.gjej(1)->sasia == 15);

    // 2. Largim stoku: kthejmë te 10, pastaj -3 = 7
    assert(inv.ndryshoSasine(1, -5));
    AdeaMenu::largimStoku(inv, 1, 3);
    assert(inv.gjej(1)->sasia == 7);

    // 3. Shitje: refuzohet nëse stoku nuk mjafton
    AdeaMenu::StatistikaSesioni stat;
    AdeaMenu::shitje(inv, stat, 1, 20);
    assert(inv.gjej(1)->sasia == 7);
    assert(stat.totalShitjeQindarka == 0);

    // 4. Shitje e vlefshme: 7 - 2 = 5, të ardhura = 200 centë
    AdeaMenu::shitje(inv, stat, 1, 2);
    assert(inv.gjej(1)->sasia == 5);
    assert(stat.totalShitjeQindarka == 200);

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
