#pragma once
#include "produktet.h"
#include <cstdint>
#include <iomanip>
#include <iostream>

namespace AdeaMenu {

struct StatistikaSesioni {
    std::uint64_t totalShitjeQindarka = 0;
    std::uint64_t artikujTeShitur = 0;
};

inline void shfaqMenuShtese() {
    std::cout << "6. Pranim stoku (+)\n"
              << "7. Largim stoku (-)\n"
              << "8. Stoku i ulët\n"
              << "9. Shitje\n"
              << "10. Raport\n";
}

inline void pranimStoku(Inventar& inv, int id, int sasia) {
    if (sasia <= 0) {
        std::cout << "Sasia duhet të jetë pozitive.\n";
        return;
    }
    if (!inv.ndryshoSasine(id, sasia)) {
        std::cout << "Produkti nuk u gjet.\n";
        return;
    }
    std::cout << "Stoku u rrit me " << sasia << ".\n";
}

inline void largimStoku(Inventar& inv, int id, int sasia) {
    if (sasia <= 0) {
        std::cout << "Sasia duhet të jetë pozitive.\n";
        return;
    }
    if (!inv.ndryshoSasine(id, -sasia)) {
        std::cout << "Gabim: stok i pamjaftueshëm ose produkt i pavlefshëm.\n";
        return;
    }
    std::cout << "Stoku u zvogëlua me " << sasia << ".\n";
}

inline void stokuIUlet(const Inventar& inv) {
    bool ka = false;
    for (const auto& p : inv.lista()) {
        if (p.sasia <= p.minimumi) {
            std::cout << p.id << " | " << p.emri << " | sasia " << p.sasia
                      << " | minimumi " << p.minimumi << '\n';
            ka = true;
        }
    }
    if (!ka) std::cout << "Nuk ka produkte me stok të ulët.\n";
}

inline void shitje(Inventar& inv, StatistikaSesioni& st, int id, int sasia) {
    if (sasia <= 0) {
        std::cout << "Sasia e shitjes duhet të jetë pozitive.\n";
        return;
    }
    const auto* prod = inv.gjej(id);
    if (!prod) {
        std::cout << "Produkti nuk u gjet.\n";
        return;
    }
    std::uint64_t cmimi = prod->cmimiQindarka;
    if (!inv.ndryshoSasine(id, -sasia)) {
        std::cout << "Nuk ka stok të mjaftueshëm për shitje.\n";
        return;
    }
    st.totalShitjeQindarka += cmimi * static_cast<std::uint64_t>(sasia);
    st.artikujTeShitur += static_cast<std::uint64_t>(sasia);
    std::cout << "Shitja u regjistrua.\n";
}

inline void raporti(const Inventar& inv, const StatistikaSesioni& st) {
    std::uint64_t vlera = 0;
    int teUleta = 0;
    for (const auto& p : inv.lista()) {
        vlera += static_cast<std::uint64_t>(p.cmimiQindarka) * static_cast<std::uint64_t>(p.sasia);
        if (p.sasia <= p.minimumi) ++teUleta;
    }
    std::cout << "Produkte: " << inv.lista().size()
              << " | Stok i ulët: " << teUleta
              << " | Vlera: " << vlera / 100 << '.' << std::setw(2) << std::setfill('0') << vlera % 100 << std::setfill(' ') << " EUR"
              << " | Shitje sesioni: " << st.totalShitjeQindarka / 100 << '.' << std::setw(2) << std::setfill('0') << st.totalShitjeQindarka % 100 << std::setfill(' ') << " EUR\n";
}

} // namespace AdeaMenu
