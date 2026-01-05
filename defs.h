void uartputc(int c);
int uartgetc();
void uart_init();
int perimetro(int lados, ...);
void printf(char *s, ...);
void memory_init();
void *kalloc(int pages);
void panic(char *s);
void stats();

// chamadas de sistema
void ola();
void write(char *, int);
int sleep(int);
