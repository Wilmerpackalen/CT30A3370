#include "types.h"
#include "stat.h"
#include "user.h"
#include "fcntl.h"
#include "syscall.h"

// lukee READMEsta n kertaa
void
lue(int n)
{
  char buf[10];
  int fd, i;

  fd = open("README", O_RDONLY);
  for(i = 0; i < n; i++)
    read(fd, buf, 10);
  close(fd);
}

int
main(int argc, char *argv[])
{
  int a, b;

  // testreadcount 100 -> tekee 100 readia
  if(argc == 2){
    a = getreadcount();
    lue(atoi(argv[1]));
    b = getreadcount();
    printf(1, "ennen %d, jalkeen %d, erotus %d\n", a, b, b - a);
    exit();
  }

  // 1. laskeeko readit
  a = getreadcount();
  lue(5);
  b = getreadcount();
  printf(1, "1) 5 readia: %d -> %d, erotus %d\n", a, b, b - a);

  // 2. nollaus
  readcountctl(-1);
  a = getreadcount();
  lue(3);
  b = getreadcount();
  printf(1, "2) nollattu: %d, 3 readin jalkeen %d\n", a, b);

  // 3. vaihetaan seuraamaan writea (16)
  // printf kayttaa myos writea niin luetaan arvot ennen tulostusta
  readcountctl(SYS_write);
  a = getreadcount();
  write(1, "moi\n", 4);
  write(1, "moi taas\n", 9);
  b = getreadcount();
  printf(1, "3) seurataan writea: %d -> %d\n", a, b);

  // vaara numero
  printf(1, "readcountctl(99) = %d\n", readcountctl(99));

  // takas readiin
  readcountctl(SYS_read);
  exit();
}
