# Papildoma užduotis

C++ programa, skirta teksto failo (`file1.txt`) analizei naudojant asociatyvius konteinerius (`std::map`, `std::set`) ir reguliariąsias išraiškas (`std::regex`).

## Funkcionalumas

1. **Žodžių dažnio skaičiavimas** – suskaičiuoja, kiek kartų kiekvienas unikalus žodis (be skyrybos ženklų, suvienodinus registrą) pasikartoja tekste.
2. **Kryžminių nuorodų (cross-reference) lentelė** – į išorinį failą `task.txt` išveda žodžius, pasikartojusius dažniau nei 1 kartą, jų kiekį ir eilučių numerius, kuriose jie rasti.
3. **URL adresų paieška** – naudojant `std::regex` suranda pilnus (`http://...`, `https://...`) ir sutrumpintus (`www.vu.lt`, `vu.lt`, `saitas.xyz`) URL adresus ir atspausdina juos konsolėje.

## Naudoti konteineriai ir technologijos

- `std::map<std::string, int>` – žodžių pasikartojimų skaičiavimui.
- `std::map<std::string, std::set<int>>` – kryžminei lentelei (unikalūs eilučių numeriai, surūšiuoti didėjimo tvarka).
- `std::set<std::string>` – unikalių URL adresų saugojimui.
- `std::regex` – URL šablonų atpažinimui.

## Repozitorijos struktūra

```text
.
├── main.cpp        # Pagrindinis C++ išeities kodas
├── file1.txt       # Įvesties tekstinis failas (rekomenduojama >= 1000 žodžių su URL)
└── README.md       # Projekto aprašymas
