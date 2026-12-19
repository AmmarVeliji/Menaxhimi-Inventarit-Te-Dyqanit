#pragma once
#include "produktet.h"
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <limits>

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

inline bool pranimStoku(Inventar& inv, int id, int sasia) {
    if (sasia <= 0) {
        std::cout << "Sasia duhet të jetë pozitive.\n";
        return false;
    }
    const auto* prod = inv.gjej(id);
    if (!prod) {
        std::cout << "Produkti nuk u gjet.\n";
        return false;
    }
    if (prod->sasia > std::numeric_limits<int>::max() - sasia) {
        std::cout << "Gabim: sasia është shumë e madhe.\n";
        return false;
    }
    if (!inv.ndryshoSasine(id, prod->sasia + sasia)) {
        std::cout << "Produkti nuk u gjet.\n";
        return false;
    }
    std::cout << "Stoku u rrit me " << sasia << ".\n";
    return true;
}

inline bool largimStoku(Inventar& inv, int id, int sasia) {
    if (sasia <= 0) {
        std::cout << "Sasia duhet të jetë pozitive.\n";
        return false;
    }
    const auto* prod = inv.gjej(id);
    if (!prod) {
        std::cout << "Produkti nuk u gjet.\n";
        return false;
    }
    if (sasia > prod->sasia || !inv.ndryshoSasine(id, prod->sasia - sasia)) {
        std::cout << "Gabim: stok i pamjaftueshëm ose produkt i pavlefshëm.\n";
        return false;
    }
    std::cout << "Stoku u zvogëlua me " << sasia << ".\n";
    return true;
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

inline bool shitje(Inventar& inv, StatistikaSesioni& st, int id, int sasia) {
    if (sasia <= 0) {
        std::cout << "Sasia e shitjes duhet të jetë pozitive.\n";
        return false;
    }
    const auto* prod = inv.gjej(id);
    if (!prod) {
        std::cout << "Produkti nuk u gjet.\n";
        return false;
    }
    if (sasia > prod->sasia) {
        std::cout << "Nuk ka stok të mjaftueshëm për shitje.\n";
        return false;
    }

    const std::uint64_t cmimi = static_cast<std::uint64_t>(prod->cmimiQindarka);
    const std::uint64_t sasiaU64 = static_cast<std::uint64_t>(sasia);

    if (cmimi != 0 && sasiaU64 > std::numeric_limits<std::uint64_t>::max() / cmimi) {
        std::cout << "Gabim: vlera e shitjes është shumë e madhe.\n";
        return false;
    }
    const std::uint64_t shuma = cmimi * sasiaU64;

    // Kontrollo kufirin e të ardhurave / statistikave PARA se të zbresësh stokun
    if (st.totalShitjeQindarka > std::numeric_limits<std::uint64_t>::max() - shuma ||
        st.artikujTeShitur > std::numeric_limits<std::uint64_t>::max() - sasiaU64) {
        std::cout << "Gabim: u arrit kufiri i statistikave të sesionit.\n";
        return false;
    }

    if (!inv.ndryshoSasine(id, prod->sasia - sasia)) {
        std::cout << "Nuk ka stok të mjaftueshëm për shitje.\n";
        return false;
    }

    st.totalShitjeQindarka += shuma;
    st.artikujTeShitur += sasiaU64;
    std::cout << "Shitja u regjistrua.\n";
    return true;
}

inline void raporti(const Inventar& inv, const StatistikaSesioni& st) {
    std::uint64_t vlera = 0;
    int teUleta = 0;
    for (const auto& p : inv.lista()) {
        if (p.sasia > 0) {
            const std::uint64_t sasiaP = static_cast<std::uint64_t>(p.sasia);
            if (p.cmimiQindarka == 0 || sasiaP <= std::numeric_limits<std::uint64_t>::max() / static_cast<std::uint64_t>(p.cmimiQindarka)) {
                const std::uint64_t shumaP = static_cast<std::uint64_t>(p.cmimiQindarka) * sasiaP;
                if (vlera <= std::numeric_limits<std::uint64_t>::max() - shumaP) {
                    vlera += shumaP;
                }
            }
        }
        if (p.sasia <= p.minimumi) ++teUleta;
    }
    std::cout << "Produkte: " << inv.lista().size()
              << " | Stok i ulët: " << teUleta
              << " | Vlera: " << vlera / 100 << '.' << std::setw(2) << std::setfill('0') << vlera % 100 << std::setfill(' ') << " EUR"
              << " | Shitje sesioni: " << st.totalShitjeQindarka / 100 << '.' << std::setw(2) << std::setfill('0') << st.totalShitjeQindarka % 100 << std::setfill(' ') << " EUR\n";
}

} // namespace AdeaMenu
