.section .rodata            # vakiot
msg: .string "%d bottles of beer on the wall, %d bottles of beer, take one down, pass it around, %d bottles of beer on the wall.\n"
.data                       # muuttujat
i: .quad 99                 # mistä aloitetaan
loppu: .quad 94             # tähän lopetetaan, eli 5 säettä
.text
.global main
.type   main, @function

main:
  /* for elf-function call compatibility. Do not touch. */
  pushq %rbp
  movq %rsp ,%rbp
  /* Program code starts here */
  loop:
    leaq  msg(%rip), %rdi   # muotoilujono 1. parametriksi
    movq  i(%rip), %rsi     # i 2. parametriksi
    movq  i(%rip), %rdx     # i 3. parametriksi
    movq  i(%rip), %rcx     # i-1 4. parametriksi
    subq  $1, %rcx
    movq  $0, %rax          # nollataan ennen printf:ää
    call  printf@PLT        # tulostetaan säe
    subq  $1, i(%rip)       # i = i - 1
    movq  i(%rip), %rax     # vertailu rekisterin kautta
    cmpq  loppu(%rip), %rax # ollaanko jo 94:ssä
    jne   loop              # jos ei niin uusiks
    /* Program code ends here */
  movl  $0, %eax
  leave
  ret   $0

.section .note.GNU-stack,"",@progbits  # ilman tätä linkkeri valittaa
