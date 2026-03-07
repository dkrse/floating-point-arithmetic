# Chyby aritmetiky s pohyblivou desatinnou čiarkou

*Autor: krse*

Jednoduché príklady v C, Haskelli a Pythone, ktoré ukazujú, že aj základná
aritmetika s malými desatinnými číslami produkuje na počítačoch nesprávne
výsledky.

## Prečo 0,1 + 0,2 nie je 0,3?

Odpoveď spočíva v tom, ako počítače interne ukladajú desatinné čísla — pomocou
štandardu **IEEE 754**.

## Štandard IEEE 754

IEEE 754 (Institute of Electrical and Electronics Engineers, 1985) je
univerzálny štandard na reprezentáciu čísel s pohyblivou desatinnou čiarkou
v binárnej sústave. Implementuje ho takmer každý moderný procesor.

Číslo s pohyblivou desatinnou čiarkou sa ukladá ako tri zložky:

```
(-1)^znamienko × mantisa × 2^exponent
```

Pre 32-bitový `float` (jednoduchá presnosť):

```
┌──────────┬──────────┬───────────────────────┐
│ znamienko│ exponent │       mantisa         │
│   1 bit  │  8 bitov │       23 bitov        │
└──────────┴──────────┴───────────────────────┘
```

Pre 64-bitový `double` (dvojitá presnosť):

```
┌──────────┬──────────┬──────────────────────────────────────────────────┐
│ znamienko│ exponent │                   mantisa                        │
│   1 bit  │ 11 bitov │                   52 bitov                       │
└──────────┴──────────┴──────────────────────────────────────────────────┘
```

### Mantisa (Significand)

Mantisa uchováva platné číslice čísla. Je vždy normalizovaná tak, že
úvodný bit je 1 (a preto sa neukladá — nazýva sa „implicitný bit"),
čo dáva efektívne 24 bitov presnosti pre `float` a 53 bitov pre `double`.

To znamená, že `float` dokáže reprezentovať približne 7 desatinných číslic
presnosti a `double` približne 15–16 číslic.

## Krok za krokom: Ako sa desatinné číslo stane binárnym (a kde sa objaví chyba)

Sledujme podrobne, ako počítač prevádza nevinne vyzerajúce číslo **0,1**
do binárnej podoby IEEE 754. Tu sa chyba rodí.

### Krok 1 — Prevod 0,1 do binárnej sústavy (ručne)

Na prevod desatinného zlomku do binárnej sústavy opakovane **násobíme číslom 2**
a berieme celú časť:

```
0,1 × 2 = 0,2  → celá časť: 0
0,2 × 2 = 0,4  → celá časť: 0
0,4 × 2 = 0,8  → celá časť: 0
0,8 × 2 = 1,6  → celá časť: 1
0,6 × 2 = 1,2  → celá časť: 1
0,2 × 2 = 0,4  → celá časť: 0  ← sme späť na 0,2 — cyklus sa opakuje!
0,4 × 2 = 0,8  → celá časť: 0
0,8 × 2 = 1,6  → celá časť: 1
0,6 × 2 = 1,2  → celá časť: 1
0,2 × 2 = 0,4  → celá časť: 0  ← cyklus znova...
...
```

Keď prečítame celé časti zhora nadol:

```
0,1 (desiatkovo) = 0,0001100110011001100110011... (binárne)
                         ╰──────╯╰──────╯
                          „0011"   „0011"  ← opakujúca sa skupina, donekonečna
```

**Toto je základný problém.** Číslo 0,1 v binárnej sústave je ako 1/3
v desiatkovej (0,333...): nikdy nekončí. Ale počítač má na jeho uloženie
**konečný** počet bitov.

### Krok 2 — Normalizácia do vedeckého zápisu (binárneho)

Rovnako ako v desiatkovej sústave zapíšeme 0,001 ako 1,0 × 10⁻³, binárna
hodnota sa normalizuje:

```
0,00011001100110011... = 1,1001100110011... × 2⁻⁴
                         ▲
                         táto úvodná 1 je tu vždy (implicitný bit)
```

Teraz môžeme identifikovať tri zložky IEEE 754:

| Zložka | Hodnota |
|--------|---------|
| **Znamienko** | 0 (kladné) |
| **Exponent** | -4 (uložený s posunom: -4 + 127 = 123 pre float, -4 + 1023 = 1019 pre double) |
| **Mantisa** | 1001100110011001100110011... (časť za úvodnou „1,") |

### Krok 3 — Orezanie: Kde sa chyba rodí

Mantisa má k dispozícii len **konečný** počet bitov:

- **float (32-bit):** 23 bitov pre mantisu
- **double (64-bit):** 52 bitov pre mantisu

Pozrime sa, čo sa stane s 32-bitovým floatom. Potrebujeme vtesnať nekonečne
sa opakujúci vzor `10011001100110011...` presne do 23 bitov:

```
Plná:     1,10011001100110011001100|11001100110011... (nekonečná)
                                   ▲
                                   tu odrežeme — zmestí sa len 23 bitov

Orezaná (surová):  1,10011001100110011001100
                                            ▲
                                            23. bit je 0

Uložená (zaokrúhlená): 1,10011001100110011001101
                                               ▲
                                               zmenený na 1 — zaokrúhlený NAHOR
```

**Prečo bol posledný bit zaokrúhlený nahor?** Štandard IEEE 754 štandardne
používa zaokrúhľovanie „na najbližšiu hodnotu, pri zhode na párnu"
(round to nearest, ties to even). Po orezaní na 23 bitov sa počítač pozrie
na zahodené bity — tie, ktoré sa nezmestili:

```
Ponechané:  ...001100
Zahodené:   11001100110011... (nekonečné)
            ▲
            Toto je „guard" bit — je to 1.
```

Zahodená časť začína jednotkou (`1`), čo znamená, že orezaná hodnota je
**viac ako v polovici** cesty k ďalšiemu reprezentovateľnému číslu.
Predstav si to ako desatinné zaokrúhľovanie: ak orezáš 2,7 na celé číslo,
dostaneš 2, ale zahodená časť (0,7) je viac ako polovica, takže zaokrúhliš
**nahor** na 3.

Rovnaká logika platí aj tu. Zahodené bity (`11001100...`) predstavujú
hodnotu väčšiu ako polovica váhy posledného ponechaného bitu, takže
posledný bit sa posunie z 0 na 1. Tým dostaneme najbližšiu možnú
23-bitovú aproximáciu skutočnej nekonečnej hodnoty.

Uložená mantisa je `10011001100110011001101` — všimni si koncové `01` namiesto
skutočného `00`. Toto malé zaokrúhlenie mení hodnotu.

Ale **ako presne** sa z tejto binárnej hodnoty dostaneme späť k desatinnému
číslu a kde sa objaví chyba? Preveďme to bit po bite.

### Krok 3b — Prevod uloženej binárnej hodnoty späť na desatinné číslo (kde chybu VIDÍŠ)

Uložená hodnota pre 0,1 (float) je:

```
1,10011001100110011001101 × 2⁻⁴ = 0,000110011001100110011001101 (binárne)
```

Každá binárna číslica za desatinnou čiarkou predstavuje zápornú mocninu
dvojky. Sčítavame len pozície, kde je bit **1** — každý prispieva
hodnotou 2⁻ⁿ, kde *n* je jeho pozícia za desatinnou čiarkou:

| Pozícia (*n*) | Binárna váha | Dekadická hodnota | Priebežný súčet |
|---|---|---|---|
| 4 | 2⁻⁴ | 0,0625 | 0,0625 |
| 5 | 2⁻⁵ | 0,03125 | 0,09375 |
| 8 | 2⁻⁸ | 0,00390625 | 0,09765625 |
| 9 | 2⁻⁹ | 0,001953125 | 0,099609375 |
| 12 | 2⁻¹² | 0,000244140625 | 0,099853515625 |
| 13 | 2⁻¹³ | 0,0001220703125 | 0,0999755859375 |
| 16 | 2⁻¹⁶ | 0,0000152587890625 | 0,0999908447265625 |
| 17 | 2⁻¹⁷ | 0,00000762939453125 | 0,09999847412109375 |
| 20 | 2⁻²⁰ | 0,00000095367431640625 | 0,09999942779541015625 |
| 21 | 2⁻²¹ | 0,000000476837158203125 | 0,09999990463256835937 |
| 24 | 2⁻²⁴ | 0,000000059604644775390625 | 0,09999996423721313476 |
| 25 | 2⁻²⁵ | 0,0000000298023223876953125 | 0,09999999403953552246 |
| 27 | 2⁻²⁷ | 0,000000007450580596923828125 | **0,10000000149011611938** |

Všimni si, ako sa priebežný súčet s každým ďalším bitom čoraz viac
približuje k 0,1. Po pozícii 25 je súčet 0,09999999403... — tesne
**pod** 0,1. Posledný bit na pozícii 27 je tam preto, lebo zaokrúhľovací
krok (Krok 3) zaokrúhlil posledný bit mantisy **nahor** — posúva celkový
súčet cez 0,1 na 0,10000000149..., čím mierne presiahne skutočnú hodnotu.

```
CELKOVO (uložené):  0,100000001490116119384765625
SKUTOČNÁ HODNOTA:   0,100000000000000000000000000
                             ▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲
                             ROZDIEL = +0,000000001490116...
```

**Tu je chyba ako na dlani.** Súčet konečného počtu binárnych bitov dáva
`0,10000000149...` namiesto `0,1`. Rozdiel (`+0,0000000015...`) je
nepatrný, ale **nie je nulový**.

Rovnaký prevod pre 64-bitový double (52-bitová mantisa):

```
CELKOVO (uložené):  0,1000000000000000055511151231257827021181583404541015625
SKUTOČNÁ HODNOTA:   0,1000000000000000000000000000000000000000000000000000000
                                       ▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲▲
                                       ROZDIEL = +0,00000000000000000555...
```

Chyba je menšia (k dispozícii je viac bitov), ale stále tam je.

### Chyba na jednom obrázku

```
ČO CHCEME:          0,1

ČO JE ULOŽENÉ:      súčet: 1/16 + 1/32 + 1/256 + 1/512 + 1/4096 + ...
                     (konečný počet zlomkov mocnín dvojky)

                     ┌─────────────────────────────────────────────────┐
                     │ 0,1000000000000000000000000000  ← skutočná 0,1  │
                     │ 0,1000000014901161193847656250  ← uložený float │
                     │         ▲                                       │
                     │         │                                       │
                     │    Tieto číslice BY MALI byť samé nuly,         │
                     │    ale binárny súčet nepristane presne          │
                     │    na 0,1 — PRESIAHNE o 0,0000000015...         │
                     │                                                 │
                     │    PREČO? Pretože 1/10 sa nedá poskladať        │
                     │    z konečného súčtu 1/2 + 1/4 + 1/8 + ...      │
                     │    Vyžaduje NEKONEČNE veľa členov.              │
                     │    Počítač má len 23 bitov (float)              │
                     │    alebo 52 bitov (double), takže súčet         │
                     │    je vždy mierne nepresný.                     │
                     └─────────────────────────────────────────────────┘
```

### Krok 4 — To isté sa deje s 0,2

```
0,2 × 2 = 0,4  → 0
0,4 × 2 = 0,8  → 0
0,8 × 2 = 1,6  → 1
0,6 × 2 = 1,2  → 1
0,2 × 2 = 0,4  → 0  ← cyklus!
...

0,2 (desiatkovo) = 0,001100110011001100110011... (binárne)
                        ╰──────╯╰──────╯
                         „0011"   „0011"  ← rovnaká opakujúca sa skupina
```

Normalizované: `1,1001100110011... × 2⁻³`

Opäť orezané na 23 (alebo 52) bitov, opäť zaokrúhlené, opäť **nie presné**.

### Krok 5 — Sčítanie dvoch nepresných čísel

Teraz procesor sčíta dve nepresné uložené hodnoty:

```
  Uložená 0,1 = 0,100000001490116119384765625      (float)
+ Uložená 0,2 = 0,200000002980232238769531250      (float)
─────────────────────────────────────────────
  Výsledok    = 0,300000011920928955078125000      (float)
  Skutočná 0,3 = 0,300000000000000000000000000
                       ▲▲▲▲▲▲▲▲▲
                       chyba z oboch operandov sa sčítala
```

Pre 64-bitový double (Python):

```
  Uložená 0,1 = 0,10000000000000000555...
+ Uložená 0,2 = 0,20000000000000001110...
────────────────────────────────────────
  Výsledok    = 0,30000000000000004441...
  Skutočná 0,3 = 0,30000000000000000000...
                                 ▲▲▲▲
                                 kombinovaná chyba
```

**Preto `0,1 + 0,2 != 0,3`.** Oba operandy nesú malú chybu a ich súčet
nesie kombinovanú chybu. Výsledok je najbližšie reprezentovateľné číslo
s pohyblivou desatinnou čiarkou k skutočnej odpovedi — ale nie je to
skutočná odpoveď.

### Krok 6 — Kompletné bitové rozloženie 0,1 (float, 32-bit)

```
0 01111011 10011001100110011001101
│ ╰──┬───╯ ╰──────────┬──────────╯
│    │                 │
│    │                 └─ mantisa: 10011001100110011001101
│    │                             (opakujúci sa vzor 0011, orezaný + zaokrúhlený)
│    │
│    └─ exponent: 01111011 = 123 desiatkovo, mínus posun 127 = -4
│
└─ znamienko: 0 (kladné)

Hodnota = (-1)^0 × 1,10011001100110011001101 × 2^(-4)
        = 0,000110011001100110011001101 (binárne)
        = 0,100000001490116119384765625 (desiatkovo)
        ≠ 0,1
```

### Vizuálne zhrnutie

```
       DESIATKOVO                      BINÁRNE (IEEE 754)
    ┌──────────┐      násobenie       ┌──────────────────────────────────┐
    │   0,1    │  ──── dvojkou ───►   │ 0,00011001100110011001100110...  │
    └──────────┘      opakovane       │         (nekonečné, opakujúce)   │
                                      └────────────────┬─────────────────┘
                                                       │
                                                orezanie na 23/52 bitov
                                                + zaokrúhlenie posledného bitu
                                                       │
                                                       ▼
                                      ┌──────────────────────────────────┐
                                      │ 0,00011001100110011001101        │
                                      │  = 0,10000000149... (NIE 0,1)    │
                                      └──────────────────────────────────┘
                                                       │
                                                 CHYBA JE TU
                                      Nekonečný vzor bol orezaný.
                                      Uložené číslo je aproximácia.
```

### Prečo práve tieto čísla?

Nie všetky desatinné čísla majú tento problém. Pravidlo je jednoduché:

- Desatinný zlomok sa dá uložiť **presne** v binárnej sústave len vtedy,
  ak je jeho menovateľ **mocninou 2**.
- 0,5 = 1/2 → presné (menovateľ je 2¹)
- 0,25 = 1/4 → presné (menovateľ je 2²)
- 0,75 = 3/4 → presné (menovateľ je 2²)
- 0,1 = 1/10 → **nie je presné** (10 = 2 × 5, faktor 5 spôsobuje nekonečné opakovanie)
- 0,2 = 1/5 → **nie je presné** (5 nie je mocnina 2)
- 0,3 = 3/10 → **nie je presné**

Každý zlomok s faktorom 5 (alebo akýmkoľvek nepárnym prvočíslom) v menovateli
vytvorí nekonečne sa opakujúci binárny rozvoj, ktorý sa musí orezať,
čo spôsobí chybu.

## Výsledky

### C (32-bitový float)

```
1) 0,1 + 0,2 = 0,30000001192092895508
   Očakávané:   0,30000000000000000000
   Rovná sa 0,3? áno  (obe strany zaokrúhlené na rovnakú nepresnú hodnotu)

2) 0,1 sčítaná 10-krát = 1,00000011920928955078
   Očakávané:              1,00000000000000000000
   Rovná sa 1,0? nie

3) (1/3) * 3 = 1,00000000000000000000
   Rovná sa 1,0? áno  (šťastné zaokrúhlenie)

4) Asociatívnosť: (a + b) + c  vs  a + (b + c)
   a=1e-7, b=1,0, c=-1,0
   (a + b) + c = 0,00000011920928955078
   a + (b + c) = 0,00000010000000116861
```

### Haskell (32-bitový Float)

```
1) 0,1 + 0,2 = 0,30000000000000000000
   Rovná sa 0,3? áno

2) 0,1 sčítaná 10-krát = 1,00000010000000000000
   Rovná sa 1,0? nie

3) (1/3) * 3 = 1,00000000000000000000
   Rovná sa 1,0? áno

4) Asociatívnosť: (a + b) + c  vs  a + (b + c)
   (a + b) + c = 0,00000011920929000000
   a + (b + c) = 0,00000010000000000000
```

### Python (64-bitový float)

```
1) 0,1 + 0,2 = 0,30000000000000004441
   Očakávané:   0,30000000000000000000
   Rovná sa 0,3? nie

2) 0,1 sčítaná 10-krát = 0,99999999999999988898
   Očakávané:              1,00000000000000000000
   Rovná sa 1,0? nie

3) (1/3) * 3 = 1,00000000000000000000
   Rovná sa 1,0? áno

4) Asociatívnosť: (a + b) + c  vs  a + (b + c)
   a=1e-16, b=1,0, c=-1,0
   (a + b) + c = 0,00000000000000000000
   a + (b + c) = 0,00000000000000010000
```

## Čo tieto chyby demonštrujú

| Chyba | Príčina |
|---|---|
| 0,1 + 0,2 != 0,3 | 0,1 a 0,2 sa nedajú presne reprezentovať v binárnej sústave |
| 0,1 × 10 != 1,0 | Zaokrúhľovacie chyby sa akumulujú pri opakovaných operáciách |
| (1/3) × 3 = 1,0 | Niekedy sa chyby navzájom vyrušia — ale nedá sa na to spoliehať |
| (a+b)+c != a+(b+c) | Sčítanie s pohyblivou desatinnou čiarkou **nie je asociatívne** |

## Prečo jednoduchá aritmetika nestačí

Pre akýkoľvek výpočet, kde záleží na **presných** výsledkoch — finančné
výpočty, vedecké simulácie, porovnávanie rovnosti — je štandardná aritmetika
s pohyblivou desatinnou čiarkou nespoľahlivá. Alternatívy sú:

- **Knižnice s ľubovoľnou presnosťou** — napr. GMP (C), `Decimal` (Python),
  `Data.Scientific` (Haskell) — ukladajú čísla s toľkými číslicami,
  koľko treba.
- **Aritmetika s pevnou desatinnou čiarkou** — hodnoty sa reprezentujú ako
  celé čísla škálované známym faktorom (napr. ukladáme centy namiesto eur).
- **Racionálna aritmetika** — čísla sa ukladajú ako presné zlomky (čitateľ
  a menovateľ), čím sa úplne vyhneme prevodu na desatinné čísla. Dostupná
  v Haskelli (`Data.Ratio`) a Pythone (`fractions.Fraction`).
- **Porovnanie s epsilonom** — namiesto `a == b` sa použije `|a - b| < epsilon`
  na porovnanie čísel s pohyblivou desatinnou čiarkou v rámci tolerancie.

Štandard IEEE 754 je vynikajúci inžiniersky kompromis — je rýchly, úsporný
a postačujúci pre väčšinu účelov. Ale je to **konečná aproximácia** nekonečnej
matematiky a pochopenie jeho limitov je nevyhnutné na písanie správneho softvéru.

## Ako opravné knižnice fungujú

Opravné programy v tomto projekte ukazujú, ako získať **presné** výsledky
pomocou knižníc, ktoré sa úplne vyhnú binárnej reprezentácii IEEE 754.

### Jadro myšlienky

Základný problém je, že IEEE 754 ukladá čísla ako súčty mocnín dvojky.
Keďže 1/10 sa nedá vyjadriť ako konečný súčet mocnín dvojky, ukladá sa
približne. Opravné knižnice sa tomu vyhnú tak, že **nikdy neprevádzajú na
binárne desatinné čísla**:

| Prístup | Ako ukladá 0,1 | Presné? |
|---|---|---|
| IEEE 754 `float`/`double` | `1,10011001100...` × 2⁻⁴ (orezané binárne) | Nie |
| **Decimal** (Python) | Číslice `1`, exponent `-1` (základ 10) | Áno |
| **Rational / Fraction** | Čitateľ `1`, menovateľ `10` | Áno |
| **GMP rational** (C) | `mpq_t` ukladá `1/10` ako dva celé čísla | Áno |

### Python: `decimal.Decimal`

Ukladá čísla v **desiatkovej sústave** s ľubovoľnou presnosťou. Keďže 0,1 je
v desiatkovej sústave presné, nevzniká žiadna zaokrúhľovacia chyba. Čísla ako
1/3 však stále nie je možné reprezentovať presne (rovnako ako pri ručnom
počítaní na papieri).

```python
from decimal import Decimal
Decimal("0.1") + Decimal("0.2") == Decimal("0.3")  # True
```

### Python: `fractions.Fraction`

Ukladá čísla ako presné **pomery celých čísel** (čitateľ/menovateľ). Každé
racionálne číslo je reprezentované presne — vrátane 1/3. K žiadnemu
zaokrúhľovaniu nikdy nedochádza.

```python
from fractions import Fraction
Fraction(1, 10) + Fraction(2, 10) == Fraction(3, 10)  # True
Fraction(1, 3) * 3 == 1                                # True
```

### Haskell: `Data.Ratio` (Rational)

Rovnaká myšlienka ako Python `Fraction` — presná racionálna aritmetika
zabudovaná v štandardnej knižnici.

```haskell
import Data.Ratio ((%))
(1 % 10) + (2 % 10) == (3 % 10)  -- True
(1 % 3) * 3 == 1                   -- True
```

### C: GMP (`libgmp`) — typ `mpq_t`

Knižnica GNU Multiple Precision poskytuje `mpq_t` — racionálne čísla uložené
ako dvojice celých čísel s ľubovoľnou presnosťou. Všetka aritmetika je presná.

```c
#include <gmp.h>
mpq_t a, b, sum;
mpq_set_ui(a, 1, 10);   /* a = 1/10 */
mpq_set_ui(b, 2, 10);   /* b = 2/10 */
mpq_add(sum, a, b);      /* sum = 3/10 (presné) */
```

**Poznámka:** GMP vyžaduje linkerový prepínač `-lgmp` a balík `libgmp-dev`.

### Výsledky opráv

Všetky štyri pôvodné chyby sú opravené:

| Test | Výsledok IEEE 754 | Výsledok opravnej knižnice |
|---|---|---|
| 0,1 + 0,2 = 0,3? | Nie (Python), Áno* (C/Haskell) | **Áno** (všetky) |
| 0,1 × 10 = 1,0? | Nie | **Áno** |
| (1/3) × 3 = 1,0? | Áno (šťastné zaokrúhlenie) | **Áno** (Fraction/Rational), Nie (Decimal†) |
| (a+b)+c = a+(b+c)? | Nie | **Áno** (všetky) |

\* C a Haskell `float` porovnanie hovorí „áno", pretože obe strany sa zaokrúhlia
na rovnakú nepresnú hodnotu — výsledok je stále nesprávny, len rovnako nesprávny.

† `Decimal` používa konečnú presnosť v desiatkovej sústave, takže 1/3 je stále
orezané (0,333...), rovnako ako pri ručnom zápise. Iba skutočná racionálna
aritmetika (Fraction, Data.Ratio, GMP `mpq_t`) dokáže reprezentovať 1/3 presne.

### Poznámka k zobrazovaniu vs. výpočtu

Aj pri použití presných aritmetických knižníc sa môžu pri **zobrazení**
výsledkov znovu objaviť artefakty pohyblivej desatinnej čiarky. Napríklad,
ak program prevedie presnú racionálnu hodnotu (ako `3/10`) na hardvérový
`double` pre výpis (napr. cez `printf("%.20f", mpq_get_d(x))`), zobrazené
číslo môže vyzerať ako `0.29999999999999998890` — aj keď interná hodnota
je presne `3/10`.

Toto je čisto **zobrazovací problém**, nie výpočtový. Racionálne knižnice
ukladajú a porovnávajú hodnoty presne. Chyba sa objaví len vtedy, keď sa
presná hodnota prevedie späť na IEEE 754 `double` pre formátovanie. Opravné
programy v tomto projekte sa tomu vyhýbajú použitím vlastných výpisových
funkcií knižníc (GMP `mpf_set_q` + `gmp_printf`, Python natívny
`Decimal`/`Fraction` `__str__`, Haskell `show` pre `Rational`).

Ak v výstupe opravného programu uvidíte neočakávané číslice, skontrolujte,
či sa hodnota nevypisuje cez konverziu na `float`/`double` — samotný výpočet
je takmer určite presný.

### Výsledky opráv — úplný výstup

#### C (GMP racionálna aritmetika)

```
1) 1/10 + 2/10 = 3/10 = 0.30000000000000000000
   Equal to 3/10? yes

2) 1/10 added 10 times = 1 = 1.00000000000000000000
   Equal to 1? yes

3) (1/3) * 3 = 1 = 1.00000000000000000000
   Equal to 1? yes

4) Associativity: (a + b) + c  vs  a + (b + c)
   (a + b) + c = 1/10000000
   a + (b + c) = 1/10000000
   Equal? yes
```

#### Haskell (Data.Ratio)

```
1) 1/10 + 2/10 = 3 % 10 = 0.30000000000000000000
   Equal to 3/10? yes

2) 1/10 added 10 times = 1 % 1 = 1.00000000000000000000
   Equal to 1? yes

3) (1/3) * 3 = 1 % 1 = 1.00000000000000000000
   Equal to 1? yes

4) Associativity: (a + b) + c  vs  a + (b + c)
   (a + b) + c = 1 % 10000000
   a + (b + c) = 1 % 10000000
```

#### Python (Decimal)

```
1) 0.1 + 0.2 = 0.3
   Equal to 0.3? yes

2) 0.1 added 10 times = 1.0
   Equal to 1.0? yes

3) (1/3) * 3 = 0.99999999999999999999999999999999999999999999999999
   Equal to 1.0? no
   (Decimal still truncates 1/3 — it has finite precision too)

4) Associativity: (a + b) + c  vs  a + (b + c)
   (a + b) + c = 1E-16
   a + (b + c) = 1E-16
```

#### Python (Fraction)

```
1) 1/10 + 2/10 = 3/10 = 0.3
   Equal to 3/10? yes

2) 1/10 added 10 times = 1 = 1.0
   Equal to 1? yes

3) (1/3) * 3 = 1 = 1.0
   Equal to 1? yes

4) Associativity: (a + b) + c  vs  a + (b + c)
   (a + b) + c = 1/10000000000000000 = 1e-16
   a + (b + c) = 1/10000000000000000 = 1e-16
```

### Kompromis

| | IEEE 754 | Decimal | Racionálna |
|---|---|---|---|
| **Rýchlosť** | Hardvérová akcelerácia | ~10-100× pomalšie | ~10-100× pomalšie |
| **Pamäť** | 4 alebo 8 bajtov | Premenlivá | Premenlivá (rastie s komplexnosťou) |
| **Presné pre 0,1?** | Nie | Áno | Áno |
| **Presné pre 1/3?** | Nie | Nie | Áno |
| **Použitie** | Všeobecné výpočty, grafika, ML | Financie, meny | Symbolická matematika, presné dôkazy |

## Štruktúra projektu

```
aritmetika/
├── README.md
├── c/
│   ├── Makefile
│   └── src/
│       ├── main.c          ← demonštruje chyby floatov
│       └── fix.c           ← opravuje chyby pomocou GMP racionálnej aritmetiky
├── haskell/
│   ├── Makefile
│   └── src/
│       ├── Main.hs         ← demonštruje chyby floatov
│       └── Fix.hs          ← opravuje chyby pomocou Data.Ratio
└── python/
    └── src/
        ├── float_errors.py ← demonštruje chyby floatov
        └── float_fix.py    ← opravuje chyby pomocou Decimal a Fraction
```

## Ako spustiť

```bash
# C — demonštrácia chýb
cd c && make run

# C — oprava pomocou GMP (vyžaduje libgmp-dev)
cd c && make run-fix

# Haskell — demonštrácia chýb
cd haskell && make run

# Haskell — oprava pomocou Data.Ratio
cd haskell && make run-fix

# Python — demonštrácia chýb
python3 python/src/float_errors.py

# Python — oprava pomocou Decimal a Fraction
python3 python/src/float_fix.py
```
