#include "defs.h"
#include "memlayout.h"
#include "proc.h"

void trap(uint64 cause, TrapFrame *tf) {
  uint64 *mtime;
  if ((long)cause > 0) {
    switch (cause) {
    case 2:
      printf("<trap.c> [cpu#: %p]  [mepc:%p]- Instrução Ilegal\n", tf->hartid,
             tf->epc);
      tf->epc += 4;
      break;
    case 9:
      printf("<trap.c>  [mepc:%p]- Chamada de sistema\n", tf->epc);
      if (tf->a7 == 1) {
        printf("Olá, disse o kernel!\n");
        tf->epc += 4;
      } else if (tf->a7 == 2) {
        for (int i = 0; i < tf->a1; i++) {
          char *s = (char *)tf->a0;
          uartputc(s[i]);
        }
        uartputc('\n');
        tf->epc += 4;
      } else if (tf->a7 == 3) {
        printf(" -- Dormindo por %d segundos -- \n", tf->a0);
        // Implementacao de um temporizador de n segundos (sleep)
        mtime = (uint64 *)CLINT_MTIME;
        uint64 mtime_start = *(mtime);
        uint64 mtimecmp = *(uint64 *)CLINT_MTIME + tf->a0 * 10000000L;

        while (*mtime < mtimecmp)
          ;
        uint64 sleep_time = mtimecmp / 10000000L - mtime_start / 10000000L;
        tf->a0 = sleep_time;
        tf->epc += 4;
      }
      break;
    default:
      panic("Exceção nao tratada\n");
      break;
    }
  } else {
    uint64 icause = cause & 0x3FF;
    switch (icause) {
    case 7:
      printf("Interrupcao do temporizador \n");
      // Implementacao de um temporizador de 3 segundos
      uint64 mtimecmp = *(uint64 *)CLINT_MTIME + 3 * 10000000;
      *(uint64 *)CLINT_MTIMECMP(0) = mtimecmp;
      break;
    default:
      printf(" -- Ocorreu uma interrupcao qualquer -- \n");
    }
  }
}
