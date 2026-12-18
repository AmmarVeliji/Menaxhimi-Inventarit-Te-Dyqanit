#include "produktet.h"
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <limits>
#include <sstream>

const std::vector<Produkt>& Inventar::lista() const { return produktet; }
const Produkt* Inventar::gjej(int id) const {
    auto it = std::find_if(produktet.begin(), produktet.end(),
                           [id](const Produkt& p) { return p.id == id; });
    return it == produktet.end() ? nullptr : &*it;
}
bool Inventar::shto(const Produkt& p) {
    if (p.id <= 0 || p.emri.empty() || p.kategoria.empty() || p.cmimiQindarka < 0 ||
        p.sasia < 0 || p.minimumi < 0 || gjej(p.id) ||
        p.emri.find_first_of("\r\n") != std::string::npos ||
        p.kategoria.find_first_of("\r\n") != std::string::npos) return false;
    produktet.push_back(p);
    return true;
}
bool Inventar::ndrysho(int id, const std::string& emri, const std::string& kategoria,
                       std::int64_t cmimi, int minimumi) {
    if (emri.empty() || kategoria.empty() || cmimi < 0 || minimumi < 0 ||
        emri.find_first_of("\r\n") != std::string::npos ||
        kategoria.find_first_of("\r\n") != std::string::npos) return false;
    for (auto& p : produktet) if (p.id == id) {
        p.emri = emri; p.kategoria = kategoria; p.cmimiQindarka = cmimi;
        p.minimumi = minimumi; return true;
    }
    return false;
}
bool Inventar::hiq(int id) {
    auto it = std::find_if(produktet.begin(), produktet.end(),
                           [id](const Produkt& p) { return p.id == id; });
    if (it == produktet.end()) return false;
    produktet.erase(it); return true;
}
bool Inventar::ndryshoSasine(int id, int sasia) {
    if (sasia < 0) return false;
    for (auto& p : produktet) if (p.id == id) { p.sasia = sasia; return true; }
    return false;
}
bool Inventar::ruaj(const std::string& rruga) const {
    std::ofstream out(rruga);
    if (!out) return false;
    for (const auto& p : produktet)
        out << p.id << ' ' << std::quoted(p.emri) << ' ' << std::quoted(p.kategoria)
            << ' ' << p.cmimiQindarka << ' ' << p.sasia << ' ' << p.minimumi << '\n';
    out.close();
    return !out.fail();
}
bool Inventar::ngarko(const std::string& rruga) {
    std::ifstream in(rruga);
    if (!in) return false;
    Inventar temp;
    std::string rresht;
    while (std::getline(in, rresht)) {
        if (rresht.empty()) continue;
        std::istringstream row(rresht);
        Produkt p{};
        if (!(row >> p.id >> std::quoted(p.emri) >> std::quoted(p.kategoria)
                  >> p.cmimiQindarka >> p.sasia >> p.minimumi)) return false;
        row >> std::ws;
        if (!row.eof() || !temp.shto(p)) return false;
    }
    if (in.bad()) return false;
    produktet = temp.produktet;
    return true;
}
