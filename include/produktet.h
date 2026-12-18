#pragma once
#include <cstdint>
#include <string>
#include <vector>

struct Produkt {
    int id;
    std::string emri;
    std::string kategoria;
    std::int64_t cmimiQindarka;
    int sasia;
    int minimumi;
};

class Inventar {
    std::vector<Produkt> produktet;
public:
    const std::vector<Produkt>& lista() const;
    const Produkt* gjej(int id) const;
    bool shto(const Produkt& produkt);
    bool ndrysho(int id, const std::string& emri, const std::string& kategoria,
                 std::int64_t cmimiQindarka, int minimumi);
    bool hiq(int id);
    bool ndryshoSasine(int id, int sasia);
    bool ruaj(const std::string& rruga) const;
    bool ngarko(const std::string& rruga);
};
