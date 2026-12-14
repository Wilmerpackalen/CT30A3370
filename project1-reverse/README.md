# Project 1: reverse

Tulostaa syötteen rivit käänteisessä järjestyksessä. Rivit luetaan getlinellä linkitettyyn listaan, ja jokainen uusi rivi lisätään listan alkuun.

```
make
./reverse                     # lukee stdinistä, tulostaa ruudulle
./reverse input.txt           # lukee tiedostosta, tulostaa ruudulle
./reverse input.txt out.txt   # lukee tiedostosta, kirjoittaa toiseen tiedostoon
```

Virheet:
- Jos syöte ja tuloste ovat sama tiedosto: `Input and output file must differ`.
- Jos tiedostoa ei saa auki: `error: cannot open file '...'`.
- Jos argumentteja on liikaa: `usage: reverse <input> <output>`.

Kaikissa virhetilanteissa paluuarvo on 1.
