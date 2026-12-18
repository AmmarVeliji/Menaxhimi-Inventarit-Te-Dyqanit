# Detyrat e ekipit

## 1. Ammar Veliji – Katalogu

Përfunduar në versionin fillestar. Kodi është në `include/produktet.h`, `src/produktet.cpp` dhe menuja fillestare në `src/main.cpp`. Prova e katalogut është në `tests/produktet_test.cpp`. Ammari demonstron shtimin, kërkimin, ndryshimin dhe ruajtjen e një produkti.

## 2. Altin Gashi – Stoku

- Krijo degën `feature/altin-stoku` nga `main`.
- Krijo `include/stoku.h` dhe `src/stoku.cpp`.
- Implemento pranimin dhe largimin e mallrave përmes klasës `Inventar`. Refuzo sasitë zero ose negative, ID-të që mungojnë dhe largimin mbi stokun e disponueshëm.
- Shto listën e produkteve me sasi në minimum ose më poshtë. Ruaj inventarin pas ndryshimit.
- Provo pranimin, largimin dhe rastet kur stoku nuk mjafton. Shto skedarin e ri në CMake.
- Bëj commit-e, push dhe hap PR drejt `main`. Eriana mund ta rishikojë PR-në.

## 3. Eriana Hereqi – Shitjet

- Krijo degën `feature/eriana-shitjet` nga `main`.
- Krijo `include/shitjet.h` dhe `src/shitjet.cpp`.
- Përcakto një strukturë shitjeje me ID, sasi dhe çmim në centë. Regjistro shitjen vetëm kur produkti ekziston dhe ka stok të mjaftueshëm.
- Zbrit sasinë nga inventari duke përdorur modulin e stokut. Koordino ndërfaqen me Altinin.
- Llogarit të ardhurat dhe shfaq raportin e shitjeve të sesionit. Shto provat për shitje të vlefshme dhe të refuzuara. Përditëso CMake.
- Bëj commit-e, push dhe hap PR drejt `main`. Altini mund ta rishikojë PR-në.

## 4. Adea Berisha – Integrimi dhe dokumentimi

- Krijo degën `feature/adea-integrimi` nga `main`. Merr ndryshimet e moduleve të tjera pasi të bashkohen.
- Përditëso `src/main.cpp` me opsionet për pranimin, largimin, stokun e ulët, shitjen dhe raportin.
- Lidh modulet me menunë dhe përditëso `CMakeLists.txt` sipas nevojës.
- Shto prova integrimi. Kontrollo që shitja ul stokun, të ardhurat llogariten saktë dhe të dhënat ruhen.
- Përditëso README me udhëzimet për nisjen dhe përdorimin. Kontrollo që projekti kompilohet dhe provat kalojnë.
- Bëj commit-e, push dhe hap PR drejt `main`. Ammari mund ta rishikojë PR-në.

## Marrëveshja për integrimin

Para se të shkruani ndërfaqet, dakordohuni për emrat e funksioneve. Klasa `Inventar` ofron `gjej`, `lista`, `ndryshoSasine` dhe `ruaj`. Pointer-i nga `gjej` mund të bëhet i pavlefshëm pas ndryshimit të katalogut. Përditësoni degët me `git pull` sipas degës ku punoni dhe merrni ndryshimet e `main` para integrimit. Bashkoni PR-në e stokut para asaj të shitjeve dhe pastaj integrimin e menusë.

Çdo anëtar duhet të bëjë punën dhe commit-et e veta reale. Rishikoni PR-të dhe shënoni rezultatet e provave. Për dorëzim përdorni linkun e repository-t në GitHub.
