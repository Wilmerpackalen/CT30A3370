# Project 5: pzip

Rinnakkainen versio my-zipistä. Tiedostot luetaan mmapilla ja jaetaan säikeille (pthreads) paloiksi. Lopuksi palojen tulokset yhdistetään oikeassa järjestyksessä.

```
make
./pzip tiedosto > out.z
./punzip out.z
```

Tuloste on samaa muotoa kuin my-zipissä (4 tavun määrä ja merkki), joten my-unzip purkaa myös sen.
