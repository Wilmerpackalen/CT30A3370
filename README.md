# CT30A3370 Käyttöjärjestelmät ja systeemiohjelmointi

Wilmer Packalen (001850275). Harjoitustyöt 1 ja 4 on tehty parina Elias Nuutisen (002622635) kanssa.

Kaikki kurssin koodit ovat tässä yhdessä repossa. Jokainen työ on omassa kansiossaan, ja jokaisessa kansiossa on oma README, jossa kerrotaan kääntäminen ja ajaminen.

| Kansio | Työ | Kääntäminen |
|---|---|---|
| [project1-reverse](project1-reverse/) | Project 1: reverse, eli rivit käänteisessä järjestyksessä | `make` |
| [project2-unix-utilities](project2-unix-utilities/) | Project 2: my-cat, my-grep, my-zip ja my-unzip | `make` |
| [project3-shell](project3-shell/) | Project 3: wish-shell | `make` |
| [project4-xv6-getreadcount](project4-xv6-getreadcount/) | Project 4: getreadcount-järjestelmäkutsu xv6:een | `make qemu-nox` |
| [project5-pzip](project5-pzip/) | Project 5: rinnakkainen zip säikeillä | `make` |
| [viikkotehtavat/viikko3](viikkotehtavat/viikko3/) | Viikon 3 tehtävät: Hello world ja 99 bottles assemblyllä | `gcc` |

Kaikki on tehty ja testattu Ubuntussa (WSL, gcc 13). Project 4 tarvitsee lisäksi QEMU:n:

```
sudo apt install build-essential qemu-system-x86
```
