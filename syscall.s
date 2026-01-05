.global ola
.global write
.global sleep

ola:
  li a7, 1
  ecall
  ret
write:
  li a7, 2
  ecall
  ret
sleep:
  li a7, 3
  ecall
  ret
