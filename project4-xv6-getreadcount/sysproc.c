#include "types.h"
#include "x86.h"
#include "defs.h"
#include "date.h"
#include "param.h"
#include "memlayout.h"
#include "mmu.h"
#include "proc.h"
#include "spinlock.h"
#include "syscall.h"

int
sys_fork(void)
{
  return fork();
}

int
sys_exit(void)
{
  exit();
  return 0;  // not reached
}

int
sys_wait(void)
{
  return wait();
}

int
sys_kill(void)
{
  int pid;

  if(argint(0, &pid) < 0)
    return -1;
  return kill(pid);
}

int
sys_getpid(void)
{
  return myproc()->pid;
}

int
sys_sbrk(void)
{
  int addr;
  int n;

  if(argint(0, &n) < 0)
    return -1;
  addr = myproc()->sz;
  if(growproc(n) < 0)
    return -1;
  return addr;
}

int
sys_sleep(void)
{
  int n;
  uint ticks0;

  if(argint(0, &n) < 0)
    return -1;
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < n){
    if(myproc()->killed){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}

// return how many clock tick interrupts have occurred
// since start.
int
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}

// --- getreadcount juttuja ---

// laskuri on yhteinen kaikille prosesseille, siks lukko
// (muuten kaks prosessia vois kasvattaa yhtä aikaa ja osa menis hukkaan)
struct spinlock countlock;
int scount;     // montako kertaa seurattavaa kutsua on kutsuttu
int seuranta;   // minkä syscallin numeroa seurataan

// main() kutsuu tätä bootissa
void
countinit(void)
{
  initlock(&countlock, "scount");
  scount = 0;
  seuranta = SYS_read; // oletuksena readit
}

// syscall() kutsuu tätä joka kutsulla
void
count_syscall(int num)
{
  acquire(&countlock);
  if(num == seuranta)
    scount++;
  release(&countlock);
}

// palauttaa vaan laskurin
int
sys_getreadcount(void)
{
  int n;

  acquire(&countlock);
  n = scount;
  release(&countlock);
  return n;
}

// readcountctl(cmd):
// -1 (tai mikä vaan neg.) = nollaa
// >0 = vaihda seurattava syscall (5=read, 16=write jne), nollaa samalla
// 0 = ei tee mitään
// palauttaa vanhan arvon
int
sys_readcountctl(void)
{
  int cmd;
  int vanha;

  if(argint(0, &cmd) < 0)
    return -1;
  if(cmd > SYS_readcountctl) // ei oo noin isoa syscallia
    return -1;

  acquire(&countlock);
  vanha = scount;
  if(cmd < 0){
    scount = 0;
  } else if(cmd > 0){
    seuranta = cmd;
    scount = 0;
  }
  release(&countlock);
  return vanha;
}
