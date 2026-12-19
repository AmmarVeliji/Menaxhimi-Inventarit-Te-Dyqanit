#ifndef SHITJET_H
#define SHITJET_H

#include <string>
#include <vector>

struct Shitje {
    int id;
    int produktId;
    std::string emriProduktit;
    int sasia;
    long long cmimiNjesiCente;
    long long totaliCente;
    std::string data; // p.sh. "2026-12-19"
};

class RegjistriShitjeve {
public:
    bool regjistroShitje(int produktId,
                         const std::string& emriProduktit,
                         int sasia,
                         long long cmimiNjesiCente,
                         const std::string& data);

    const std::vector<Shitje>& merrShitjet() const;
    long long llogaritTeArdhuratTotaleCente() const;
    int llogaritSasinTotaleTeShitur() const;
    void shfaqRaportin() const;

    bool ruajNeSkedar(const std::string& emriSkedarit = "shitjet.txt") const;
    bool ngarkoNgaSkedari(const std::string& emriSkedarit = "shitjet.txt");

    static std::string formatoEur(long long cente);

private:
    std::vector<Shitje> shitjet_;
    int idRadhes_ = 1;
};

#endif
