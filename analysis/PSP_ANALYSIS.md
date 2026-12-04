# Análise do pacote PSP

- Arquivo recebido: `fnaf1psp.zip`
- `EBOOT.PBP`: 1,626,191 bytes
- Entradas PBP: `40, 448, 17412, 17412, 17412, 87633, 87633, 1626191`
- Região `DATA.PSP`: 0 bytes
- `DATA.PSAR`: 1,538,558 bytes
- Assinatura do executável embutido: `7f 45 4c 46` (`ELF`)
- ELF: 32-bit, little-endian, MIPS R3000 / MIPS-II, entrada `0x000000B0`
- Assets extraídos de `romfs/`: 248 arquivos (222 PNG, 25 WAV e 1 TXT), 32,612,958 bytes (ver manifesto).

## Consequência para o port

O executável encontrado é MIPS/PSP, não PowerPC/Xbox 360. Não pode ser usado como `.xex` nem convertido por renomeação. O projeto Xbox precisa ser reimplementado: carregar PNG/WAV, reproduzir áudio, desenhar cenas e reconstruir a lógica/estados do jogo. O ZIP não contém fontes GML/C/C++ nem projeto editável do jogo.

A região `DATA.PSP` está vazia neste PBP; o ELF MIPS aparece no início da região `DATA.PSAR`. O arquivo ELF original não é copiado para o repositório.

## O que esta primeira etapa entrega

- Projeto nativo Xbox 360 baseado no SDK comunitário `xenosworks/xsdk`.
- Pipeline GitHub Actions que compila o SDK e gera um XEX de teste.
- Assets do `romfs` organizados em `assets/romfs`.
- Código atual apenas inicializa vídeo e apresenta uma tela de teste; ainda não é o jogo jogável.
