# GBA Chick Boot ROM

Boot ROM/demo independente para GBA. Mostra uma animação simples em Mode 3:
o pintinho aparece, puxa a minhoca e cai sentado.

## Ferramentas

Recomendado: devkitARM/devkitPro com `arm-none-eabi-gcc`, `arm-none-eabi-objcopy`
e `make`.

## Compilar

    make

O resultado será `build/chick_boot.bin`.

## Testar

Abra `build/chick_boot.bin` em um emulador GBA que aceite ROMs binárias.
O projeto não contém nem depende de uma cópia da BIOS oficial.

## Observação

Este é um boot/demo ROM independente, não uma implementação completa das
rotinas proprietárias da BIOS oficial. Ele é um ponto de partida para uma
ROM de inicialização personalizada.
