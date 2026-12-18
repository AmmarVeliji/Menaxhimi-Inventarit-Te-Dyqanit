# Menaxhimi i inventarit të dyqanit

Një projekt ekipor në C++17. Versioni fillestar përmban pjesën 1 të Ammar Velijit. Pjesët 2–4 janë detyra për anëtarët e tjerë dhe duhen integruar në të njëjtin projekt.

## Ndarja e punës

| Anëtari | Detyra | Gjendja |
| --- | --- | --- |
| Ammar Veliji | Katalogu i produkteve dhe ruajtja në skedar | Përfunduar |
| Altin Gashi | Pranimi, largimi dhe kontrolli i stokut | Për t'u zhvilluar |
| Eriana Hereqi | Regjistrimi i shitjeve dhe raporti i të ardhurave | Për t'u zhvilluar |
| Adea Berisha | Integrimi i menusë, testet dhe dokumentimi përfundimtar | Për t'u zhvilluar |

Udhëzimet e hollësishme dhe kriteret e pranimit gjenden te [Detyrat e ekipit](docs/detyrat.md). Shpjegimi i pjesës 1 gjendet te [Ammar Veliji](docs/ammar-veliji.md).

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
g++ -std=c++17 -Iinclude src/produktet.cpp src/main.cpp -o build/dyqani.exe
.\build\dyqani.exe
```

Menuja aktuale shton, liston, kërkon, ndryshon dhe heq produkte. Çmimi jepet në centë, për shembull 120 për 1.20 EUR. Të dhënat ruhen në `inventari.txt` në dosjen nga e cila nis programi.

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
