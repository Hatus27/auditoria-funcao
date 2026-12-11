# Auditoria da função `randn` em C

Projeto de análise da saída de uma função geradora de números pseudoaleatórios com distribuição pretendida aproximadamente normal.

## Arquivos

- `histograma.c` e `histograma.h`: implementação da função que conta os valores por classe e imprime barras proporcionais, limitadas a 60 asteriscos.
- `testes.c`: testa `rand()` (distribuição uniforme) e `soma12()` (aproximação de uma distribuição normal).
- `auditoria.c`: reproduz o preenchimento original `inicio + gerador() % quantidade` e compara com a versão corrigida, que armazena diretamente o retorno do gerador.

## Compilação

Com GCC, compile os testes:

```bash
gcc -std=c11 -O2 -Wall -Wextra testes.c histograma.c -lm -o testes
```

Compile a auditoria:

```bash
gcc -std=c11 -O2 -Wall -Wextra auditoria.c histograma.c -lm -o auditoria
```

## Execução

Linux/macOS:

```bash
./testes
./auditoria
```

Windows com MinGW:

```powershell
.\testes.exe
.\auditoria.exe
```

## Diagnóstico

No código original da aula, `preencherVetor` grava `inicio + gerador() % quantidade`. Na chamada usada em aula, `inicio = 0` e `quantidade = 10`. Portanto, o resultado de `randn()` é reduzido aos restos de 0 a 9, e o histograma deixa de preservar a forma normal do gerador.

A correção demonstrada em `preencherCorrigido` grava diretamente `gerador()`, sem aplicar o operador módulo. Assim, o histograma pode representar a concentração dos valores em torno da média.

## Observação estatística

`randn()` utiliza Box-Muller e limita os resultados ao intervalo `[0, RAND_MAX]`. Esse truncamento pode produzir pequena acumulação nas extremidades. `soma12()` é uma aproximação de distribuição normal pela soma de 12 variáveis uniformes, não uma distribuição normal exata. Como a semente usa `time(NULL)`, as frequências exatas variam a cada execução.
