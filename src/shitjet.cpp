#include "shitjet.h"
#include "produktet.h"
#include "stoku.h"
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

bool RegjistriShitjeve::regjistroShitje(int produktId,
                                        const std::string& emriProduktit,
                                        int sasia,
                                        long long cmimiNjesiCente,
                                        const std::string& data) {
    if (produktId <= 0 || emriProduktit.empty() || sasia <= 0 || cmimiNjesiCente <= 0 || data.empty()) {
        return false;
    }

    Shitje s;
    s.id = idRadhes_++;
    s.produktId = produktId;
    s.emriProduktit = emriProduktit;
    s.sasia = sasia;
    s.cmimiNjesiCente = cmimiNjesiCente;
    s.totaliCente = cmimiNjesiCente * sasia;
    s.data = data;

    shitjet_.push_back(s);
    return true;
}

bool RegjistriShitjeve::regjistroShitjeMeStok(Inventar& inv,
                                              int produktId,
                                              int sasia,
                                              const std::string& data) {
    if (produktId <= 0 || sasia <= 0 || data.empty()) {
        return false;
    }

    const auto* prod = inv.gjej(produktId);
    if (!prod) {
        return false;
    }

    std::string emri = prod->emri;
  long long cmimi = prod->cmimiQindarka;

// Kontrollo emrin dhe çmimin PARA se të zvogëlohet stoku
if (emri.empty() || cmimi <= 0) {
    return false;
}

if (Stoku::largimi(inv, produktId, sasia) != Stoku::Rezultati::Sukses) {
    return false;
}

    return regjistroShitje(produktId, emri, sasia, cmimi, data);
}

const std::vector<Shitje>& RegjistriShitjeve::merrShitjet() const {
    return shitjet_;
}

long long RegjistriShitjeve::llogaritTeArdhuratTotaleCente() const {
    long long total = 0;
    for (const auto& s : shitjet_) {
        total += s.totaliCente;
    }
    return total;
}

int RegjistriShitjeve::llogaritSasinTotaleTeShitur() const {
    int total = 0;
    for (const auto& s : shitjet_) {
        total += s.sasia;
    }
    return total;
}

std::string RegjistriShitjeve::formatoEur(long long cente) {
    std::ostringstream oss;
    oss << (cente / 100) << "." << std::setw(2) << std::setfill('0') << std::abs(cente % 100) << " EUR";
    return oss.str();
}

void RegjistriShitjeve::shfaqRaportin() const {
    std::cout << "\n=== RAPORTI I SHITJEVE DHE TE ARDHURAVE ===\n";
    if (shitjet_.empty()) {
        std::cout << "Nuk ka ende shitje te regjistruara.\n";
        return;
    }

    for (const auto& s : shitjet_) {
        std::cout << "#" << s.id
                  << " | Data: " << s.data
                  << " | Produkti: " << s.emriProduktit << " (ID: " << s.produktId << ")"
                  << " | Sasia: " << s.sasia
                  << " | Cmimi: " << formatoEur(s.cmimiNjesiCente)
                  << " | Totali: " << formatoEur(s.totaliCente) << "\n";
    }

    std::cout << "-------------------------------------------\n";
    std::cout << "Numri i shitjeve: " << shitjet_.size() << "\n";
    std::cout << "Sasia totale e shitur: " << llogaritSasinTotaleTeShitur() << "\n";
    std::cout << "Te ardhurat totale: " << formatoEur(llogaritTeArdhuratTotaleCente()) << "\n";
}

bool RegjistriShitjeve::ruajNeSkedar(const std::string& emriSkedarit) const {
    std::ofstream out(emriSkedarit);
    if (!out.is_open()) {
        return false;
    }

    for (const auto& s : shitjet_) {
        out << s.id << ';'
            << s.produktId << ';'
            << s.emriProduktit << ';'
            << s.sasia << ';'
            << s.cmimiNjesiCente << ';'
            << s.totaliCente << ';'
            << s.data << '\n';
        if (!out) {
            return false;
        }
    }

    out.flush();
    return out.good();
}


bool RegjistriShitjeve::ngarkoNgaSkedari(const std::string& emriSkedarit) {
    std::ifstream in(emriSkedarit);
    if (!in.is_open()) {
        return false;
    }

    shitjet_.clear();
    idRadhes_ = 1;
    std::string rreshti;

    while (std::getline(in, rreshti)) {
        if (rreshti.empty()) continue;
        std::stringstream ss(rreshti);
        std::string pjese;
        Shitje s;

        try {
            if (!std::getline(ss, pjese, ';')) continue;
            s.id = std::stoi(pjese);
            if (!std::getline(ss, pjese, ';')) continue;
            s.produktId = std::stoi(pjese);
            if (!std::getline(ss, s.emriProduktit, ';')) continue;
            if (!std::getline(ss, pjese, ';')) continue;
            s.sasia = std::stoi(pjese);
            if (!std::getline(ss, pjese, ';')) continue;
            s.cmimiNjesiCente = std::stoll(pjese);
            if (!std::getline(ss, pjese, ';')) continue;
            s.totaliCente = std::stoll(pjese);
            if (!std::getline(ss, s.data, ';')) continue;

            shitjet_.push_back(s);
            if (s.id >= idRadhes_) {
                idRadhes_ = s.id + 1;
            }
        } catch (...) {
            continue;
        }
    }
    return true;
}
