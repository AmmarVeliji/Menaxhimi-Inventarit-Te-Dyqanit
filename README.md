# Menaxhimi i inventarit të dyqanit

Projekt ekipor në C++17 për katalogun, stokun dhe shitjet e dyqanit. Të katër pjesët janë integruar në `main`.

## Ndarja e punës

| Anëtari | Detyra | Gjendja |
| --- | --- | --- |
| Ammar Veliji | Katalogu i produkteve, ruajtja dhe validimi | Përfunduar |
| Altin Gashi | Pranimi, largimi dhe kontrolli i stokut | Përfunduar |
| Eriana Hereqi | Regjistrimi i shitjeve dhe raporti i të ardhurave | Përfunduar |
| Adea Berisha | Integrimi i menusë, testet dhe dokumentimi | Përfunduar |

Udhëzimet e hollësishme dhe kriteret e pranimit gjenden te [Detyrat e ekipit](docs/detyrat.md). Shpjegimi i pjesës 1 gjendet te [Ammar Veliji](docs/ammar-veliji.md).

## Pjesët e anëtarëve

### Altin Gashi — menaxhimi i stokut

Moduli në `include/stoku.h` dhe `src/stoku.cpp` ofron pranimin dhe largimin e sasive, si dhe listën e produkteve me stok në minimum ose më poshtë. Veprimet kthejnë rezultat të dallueshëm për sasi të pavlefshme, produkt që mungon, stok të pamjaftueshëm, sasi tepër të madhe ose dështim gjatë ruajtjes. Menuja e përdor këtë modul për opsionet 6, 7 dhe 8. Provat janë te `tests/test_stoku.cpp`.

### Eriana Hereqi — shitjet dhe të ardhurat

Moduli në `include/shitjet.h` dhe `src/shitjet.cpp` regjistron shitjet me ID produkti, sasi, çmim, datë dhe total. Shitja e lidhur me stokun e zvogëlon sasinë në inventar, ndërsa regjistri ruhet dhe ngarkohet nga `shitjet.txt`. Raporti paraqet shitjet dhe të ardhurat. Menuja e përdor për opsionet 9 dhe 10. Provat janë te `tests/test_shitjet.cpp`.

## Nisja e versionit aktual

Nevojiten C++17 dhe CMake 3.16 ose më i ri. Nga dosja e projektit ekzekutoni

```sh
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Në Windows me Visual Studio programi zakonisht gjendet te `build/Debug/dyqani.exe`. Me gjenerator njëkonfigurimësh gjendet te `build/dyqani.exe`. Në Linux ose macOS përdorni `./build/dyqani`.

Në Windows me g++ mund të përdorni edhe

```powershell
New-Item -ItemType Directory -Force build | Out-Null
g++ -std=c++17 -Iinclude src/produktet.cpp src/stoku.cpp src/shitjet.cpp src/main.cpp -o build/dyqani.exe
.\build\dyqani.exe
```

Menuja shton, liston, kërkon, ndryshon dhe heq produkte. Ajo pranon dhe largon stokun, sinjalizon stokun e ulët, regjistron shitjet dhe shfaq raportin e të ardhurave. Çmimi jepet në centë, për shembull 120 për 1.20 EUR. Inventari ruhet në `inventari.txt`, ndërsa historiku i shitjeve në `shitjet.txt`, në dosjen nga e cila nis programi.

## Bashkëpunimi në GitHub

1. Ammari krijon repository-n e përbashkët në GitHub, ngarkon versionin fillestar dhe shton tre anëtarët si bashkëpunëtorë.
2. Secili klonon repository-n dhe krijon degën e vet nga `main`.
3. Secili bën commit-e të qarta gjatë zhvillimit, përdor push dhe pull rregullisht dhe hap një pull request drejt `main`.
4. Një anëtar tjetër rishikon dhe diskuton ndryshimet. Pas miratimit bashkohet PR-ja dhe ekipi përditëson `main`.
5. Dorëzoni linkun e repository-t në GitHub pasi të jenë integruar dhe testuar të katër pjesët.

Shembull për një anëtar pasi të zëvendësojë adresën me linkun real

```sh
git clone <URL-e-repository>
cd <dosja-e-repository>
git switch main
git pull origin main
git switch -c feature/altin-stoku
```

Pas ndryshimeve dhe provave

```sh
git add include/stoku.h src/stoku.cpp
git commit -m "Shto menaxhimin e stokut"
git push -u origin feature/altin-stoku
```

Përdorni degën `feature/eriana-shitjet` për Erianën dhe `feature/adea-integrimi` për Adean. Përditësoni listën e skedarëve sipas ndryshimeve reale. Secili përdor identitetin e vet Git.
