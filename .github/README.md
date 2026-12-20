# FiNo · First in Never out

> -Jeszcze nikt nie dotarl do 3'go levelu

Tak kończyły się zasady w [oryginalnym README](../README). Do przejścia są cztery plansze i piąta, bonusowa. Wersja na Linuksa zachowuje mapy i teksty gry z 2004 roku.

![Pierwsza plansza FiNo. HERO zaczyna w lewym dolnym rogu, pod niebieską rzeką widać bank, a po mapie chodzi pięć gnomów.](FiNo.png)

## Pierwsze kroki

Znajdź podświetlone `H` w lewym dolnym rogu. Rusz w górę, a na wysokości przerwy w pionowej ścianie skręć w prawo. Omijaj wodę `~` i czerwone `G`. Gnomy zjadają drzewa `*` i czasem odsłaniają nowe przejścia.

Zbierz połowę bonusów z planszy. Na pierwszej wystarczy **15 z 30**. Każdy `$` daje 25 dolarów, a każdy `#` jeden diament. Oba zmniejszają licznik `POZOSTALO` o jeden. Zakup ścianki zachowuje ten postęp.

## Uruchomienie

Potrzebujesz kompilatora C99, programu Make, nagłówków ncurses i terminala o wymiarach co najmniej **80 × 25**. Na Debianie i Ubuntu zależności zainstalujesz poleceniem `sudo apt install build-essential libncurses-dev`.

Kompilację i grę uruchom w katalogu z plikami FiNo.

```sh
make
./FiNo
```

## Sterowanie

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
