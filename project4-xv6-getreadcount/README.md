# Project 4: getreadcount (xv6)

Pohjana on [mit-pdos/xv6-public](https://github.com/mit-pdos/xv6-public). Ytimeen on lisätty kaksi järjestelmäkutsua:

| Kutsu | Toiminta |
|---|---|
| `int getreadcount(void)` | Palauttaa, montako kertaa seurattavaa kutsua (oletuksena `read`) on kutsuttu käynnistyksen tai viimeisimmän nollauksen jälkeen. |
| `int readcountctl(int cmd)` | `cmd < 0` nollaa laskurin, ja `cmd > 0` vaihtaa seurattavaksi kutsun numero `cmd` (esim. 5 = read, 16 = write). Palauttaa laskurin vanhan arvon, tai -1 jos numero on virheellinen. |

Muutetut tiedostot:
- `syscall.h`, `syscall.c`
- `sysproc.c`
- `defs.h`, `main.c`
- `user.h`, `usys.S`
- `testreadcount.c`
- `Makefile`: siihen lisättiin `-Wno-array-bounds -Wno-infinite-recursion`, jotta xv6 kääntyy gcc 13:lla.

```
make qemu-nox
```

xv6:n shellissä ajetaan `testreadcount` tai `testreadcount 100`. QEMU suljetaan painamalla Ctrl-A ja sitten x.
