# FiNo · First in Never out

> -Jeszcze nikt nie dotarl do 3'go levelu

Tak kończyły się zasady w [oryginalnym README](../README). Do przejścia są cztery plansze i piąta, bonusowa. Wersja **0.2.0** na Linuksa zachowuje mapy i teksty gry z 2004 roku.

![Pierwsza plansza FiNo. HERO zaczyna w lewym dolnym rogu, pod niebieską rzeką widać bank, a po mapie chodzi pięć gnomów.](FiNo.png)

## Pierwsze kroki

Znajdź podświetlone `H` w lewym dolnym rogu. Rusz w górę, a na wysokości przerwy w pionowej ścianie skręć w prawo. Omijaj wodę `~` i czerwone `G`. Gnomy zjadają drzewa `*` i czasem odsłaniają nowe przejścia.

Zbierz połowę bonusów z planszy. Na pierwszej wystarczy **15 z 30**. Każdy `$` daje 25 dolarów, a każdy `#` jeden diament. Oba zmniejszają licznik `POZOSTALO` o jeden. Zakup ścianki zachowuje ten postęp.

## Uruchomienie

Wybierz wydanie i uruchom jego polecenia w terminalu o wymiarach co najmniej **80 × 25**. Możesz przetestować obie wersje obok siebie. Każdy zestaw poleceń uruchom z tego samego katalogu nadrzędnego.

Na Debianie i Ubuntu zainstaluj Git, kompilatory C i C++, Make oraz nagłówki ncurses.

```sh
sudo apt install git build-essential libncurses-dev
```

### FiNo 0.2.0 — wersja poprawiona

[Wydanie v0.2.0](https://github.com/PiotrSam/FiNo/releases/tag/v0.2.0) zaczyna się na pierwszej planszy. Gra jest napisana w C99. Gnomy próbują wykonać krok co 600 ms, a czas gry zatrzymuje się podczas pauzy i czytania komunikatów.

```sh
git clone --depth 1 --branch v0.2.0 https://github.com/PiotrSam/FiNo.git FiNo-0.2.0 &&
(cd FiNo-0.2.0 && make && ./FiNo)
```

### FiNo 0.1.1 — oryginał z 2004 roku

[Wydanie v0.1.1](https://github.com/PiotrSam/FiNo/releases/tag/v0.1.1) startuje na piątej, bonusowej planszy. Gnomy poruszają się bardzo szybko. Pliki z rozszerzeniem `.c` zawierają C++. Poniższe polecenie kompiluje je bez zmian w źródłach, z pominięciem historycznego Makefile.

```sh
git clone --depth 1 --branch v0.1.1 https://github.com/PiotrSam/FiNo.git FiNo-0.1.1 &&
(cd FiNo-0.1.1 &&
 g++ -std=gnu++98 -Wno-write-strings -include stdio.h -x c++ \
     main.c file.c cursy.c petle.c story.c -o FiNo -lncurses &&
 ./FiNo)
```

Opcja `--branch` wybiera tag wydania. Komunikat Git o `detached HEAD` jest w tym przypadku normalny. Dopóki repozytorium jest prywatne, do pobrania gry potrzebujesz konta z dostępem do niego.

## Sterowanie

Poniższe skróty dotyczą wersji **0.2.0**.

| Klawisz | Działanie |
| --- | --- |
| Strzałki | Ruch o jedno pole |
| S | Przygotowanie ścianki za bohaterem. Ponowne S anuluje wybór |
| P | Pauza |
| H | Pomoc i legenda |
| Enter | Następna strona wstępu, zamknięcie komunikatu lub powrót do gry |
| Spacja | Pominięcie reszty wstępu, zamknięcie komunikatu lub powrót do gry |
| Q | Pytanie o wyjście |
| T lub N | Odpowiedź na pytanie o wyjście albo kolejną grę |

Ścianka powstaje po udanym kroku. Kosztuje 50 dolarów. Jeśli masz mniej, gra pobiera jeden diament. Po utracie życia wracasz na start tej samej planszy z zebranymi skarbami.

Gnomy próbują wykonać krok co 600 ms. Aby zmienić tempo, ustaw `GNOM_MS` w [def.h](../def.h) i ponownie uruchom `make`. Większa liczba spowalnia gnomy.
