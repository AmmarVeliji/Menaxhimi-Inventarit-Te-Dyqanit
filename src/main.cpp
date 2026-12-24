#include "produktet.h"
#include "shitjet.h"
#include "../menu_adea.h"
#include <charconv>
#include <filesystem>
#include <iomanip>
#include <iostream>

namespace {
const std::string skedari = "inventari.txt";
const std::string skedariShitjeve = "shitjet.txt";

template<class T>
bool numer(const std::string& pyetje, T& vlera) {
    std::string tekst;
    while (std::cout << pyetje, std::getline(std::cin, tekst)) {
        T n{};
        auto r = std::from_chars(tekst.data(), tekst.data() + tekst.size(), n);
        if (r.ec == std::errc{} && r.ptr == tekst.data() + tekst.size() && n >= 0) {
            vlera = n;
            return true;
        }
        std::cout << "Shkruani një numër të plotë jo negativ.\n";
    }
    return false;
}

void shfaq(const Produkt& p) {
    std::cout << p.id << " | " << p.emri << " | " << p.kategoria << " | "
              << p.cmimiQindarka / 100 << '.' << std::setw(2) << std::setfill('0')
              << p.cmimiQindarka % 100 << std::setfill(' ') << " EUR | sasia "
              << p.sasia << " | minimumi " << p.minimumi << '\n';
}
} // namespace

int main() {
    Inventar i;
    AdeaMenu::StatistikaSesioni statistika;
    RegjistriShitjeve regjistri;

    std::error_code ec;
    bool ekziston = std::filesystem::exists(skedari, ec);
    if (ec || (ekziston && !i.ngarko(skedari))) {
        std::cerr << "Skedari i inventarit nuk mund të lexohet.\n";
        return 1;
    }

    // Ngarko historikun e shitjeve nëse ekziston skedari
    regjistri.ngarkoNgaSkedari(skedariShitjeve);

    std::string zgjedhja;
    while (true) {
        std::cout << "\n1. Shto produkt\n2. Lista\n3. Kërko sipas ID-së"
                     "\n4. Ndrysho produkt\n5. Hiq produkt\n";
        AdeaMenu::shfaqMenuShtese();
        std::cout << "0. Dil\nZgjedhja: ";

        if (!std::getline(std::cin, zgjedhja) || zgjedhja == "0") break;

        // Opsionet 6, 7 dhe 9 (ndryshojnë stokun dhe ruajnë në inventari.txt VETËM nëse ka sukses)
        if (zgjedhja == "6" || zgjedhja == "7" || zgjedhja == "9") {
            int id = 0, sasia = 0;
            if (!numer("ID: ", id)) break;
            if (!numer("Sasia: ", sasia)) break;

            bool sukses = false;
            if (zgjedhja == "6") {
                sukses = AdeaMenu::pranimStoku(i, id, sasia);
            } else if (zgjedhja == "7") {
                sukses = AdeaMenu::largimStoku(i, id, sasia);
            } else {
                std::string data;
                std::cout << "Data (p.sh. 2026-12-22): ";
                if (!std::getline(std::cin, data)) break;
                sukses = AdeaMenu::shitjeMeHistorik(i, statistika, regjistri, id, sasia, data, skedariShitjeve);
            }

            if (sukses) {
                if (!i.ruaj(skedari)) std::cerr << "Ruajtja dështoi.\n";
                else std::cout << "Ndryshimi u ruajt.\n";
            }
            continue;
        }

        // Opsioni 8: Stoku i ulët
        if (zgjedhja == "8") {
            AdeaMenu::stokuIUlet(i);
            continue;
        }

        // Opsioni 10: Raport
        if (zgjedhja == "10") {
            AdeaMenu::raporti(i, statistika);
            regjistri.shfaqRaportin();
            continue;
        }

        // Opsionet 1–5 (pjesa jote ekzistuese)
        int id = 0, sasia = 0, minimumi = 0;
        std::int64_t cmimi = 0;
        std::string emri, kategoria;
        bool ndryshim = false;

        if (zgjedhja == "2") {
            if (i.lista().empty()) std::cout << "Inventari është bosh.\n";
            for (const auto& p : i.lista()) shfaq(p);
            continue;
        }

        if (zgjedhja == "1") {
            if (!numer("ID: ", id)) break;
        } else if (zgjedhja == "3" || zgjedhja == "4" || zgjedhja == "5") {
            if (!numer("ID: ", id)) break;
            if (!i.gjej(id)) {
                std::cout << "Produkti nuk u gjet.\n";
                continue;
            }
            if (zgjedhja == "3") {
                shfaq(*i.gjej(id));
                continue;
            }
        } else {
            std::cout << "Zgjedhje e panjohur.\n";
            continue;
        }

        if (zgjedhja == "1" || zgjedhja == "4") {
            std::cout << "Emri: ";
            if (!std::getline(std::cin, emri)) break;
            std::cout << "Kategoria: ";
            if (!std::getline(std::cin, kategoria) || !numer("Çmimi në centë: ", cmimi)) break;
            if (zgjedhja == "1") {
                if (!numer("Sasia: ", sasia) || !numer("Minimumi: ", minimumi)) break;
                ndryshim = i.shto({id, emri, kategoria, cmimi, sasia, minimumi});
            } else {
                if (!numer("Minimumi: ", minimumi)) break;
                ndryshim = i.ndrysho(id, emri, kategoria, cmimi, minimumi);
            }
        } else {
            std::cout << "Shkruaj PO për ta hequr: ";
            std::string konfirmim;
            if (!std::getline(std::cin, konfirmim)) break;
            if (konfirmim != "PO") continue;
            ndryshim = i.hiq(id);
        }

        if (!ndryshim) std::cout << "Të dhëna të pavlefshme ose ID e përsëritur.\n";
        else if (!i.ruaj(skedari)) std::cerr << "Ruajtja dështoi.\n";
        else std::cout << "Ndryshimi u ruajt.\n";
    }
}
