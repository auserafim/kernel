#include "console.h"
#include "defs.h"
#include "memlayout.h"
#include "riscv.h"
#include "types.h"

extern void mvector();

void puts(char *s) {
  while (*s) {
    uartputc(*s++);
  }
}

int main() {
  int c;
  uart_init();
  puts(CLS TOP_LEFT CRIMSON BACKGROUND_COLOR BOLD
       "HBO: hilariously bad operating system\n");
  puts(DEFAULT_COLOR);

  puts("\n");
  printf("O tempo do sistema (MTIME): %d\n", *(uint64 *)CLINT_MTIME);

  stats();
  puts("\n");
  for (;;) {
    c = uartgetc();
    if (c == -1) {
      continue;
    }
    switch (c) {
    // case 'i':
    //   r_mstatus(); // gerar uma excecao
    //   printf("Conseguiu voltar ao programa\n");
    //   break;
    case 'S':
      ola();
      break;
    case 'D':
      printf(" -- Acordou apos %d segundos --\n", sleep(4));
      break;
    case 'W':
      write("UFMT", 2);
      break;
    case '\r':        // Enter
      uartputc('\r'); // retorno de carro
      uartputc('\n'); // nova linha
      break;
    case 0x7f:        // DEL
      uartputc('\b'); // backspace
      uartputc(' ');
      uartputc('\b');
      break;
    // case 'a':
    //   puts("\x1B[2B"); // Esc
    //   break;
    default:
      uartputc(c);
    }
  }
  return 0;
}

void entry() {
  memory_init();
  w_mtvec((uint64)mvector);

  w_mepc((uint64)main);
  uint64 x = r_mstatus();
  x = x & ~MSTATUS_MPP_MASK;
  x = x | MSTATUS_MPP_S;
  w_mstatus(x);
  // Habilita interrupcoes
  x = r_mstatus();
  x = x | MSTATUS_MPIE;
  w_mstatus(x);
  // Habilita interrupcoes do temporizador
  x = r_mie();
  x = x | (1L << 7);
  w_mie(x);

  // uint64 mtimecmp = *(uint64 *)CLINT_MTIME + 3 * 10000000;
  // *(uint64 *)CLINT_MTIMECMP(0) = mtimecmp;
  asm volatile("mret");
}
