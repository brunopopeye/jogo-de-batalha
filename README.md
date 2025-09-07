# Batalha Naval em C (console)

Projeto acadêmico em C, modo texto, sem dependências externas além da libc.  
Funciona em Linux, macOS e Windows (MinGW).

## Como jogar

- Você **vê sua frota** à esquerda e a **visão do inimigo** à direita.
- Digite coordenadas no formato `A5`, `10C`, `b7` etc.  
  - Letras `A..J` e números `1..10`.
- Marcação:
  - Sua frota: letras = navios; `X` = acerto do inimigo; `o` = tiro inimigo na água; `.` = água.
  - Inimigo (visão): `X` = seu acerto; `o` = seu erro; `.` = desconhecido.

## Frota

- `A` Porta-aviões – tamanho 5  
- `B` Encouraçado  – tamanho 4  
- `R` Cruzador     – tamanho 3  
- `S` Submarino    – tamanho 3  
- `D` Destroyer    – tamanho 2

Colocação é **aleatória** para os dois lados.

## Compilação

### Linux/macOS
```bash
make
./bin/batalha_naval
