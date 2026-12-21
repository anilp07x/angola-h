<div align="center">

# angola.h

**Biblioteca C num único ficheiro para facturas e pagamentos em Angola.**

[![testes](https://github.com/anilp07x/angola-h/actions/workflows/testes.yml/badge.svg)](https://github.com/anilp07x/angola-h/actions/workflows/testes.yml)
![C99](https://img.shields.io/badge/C-99-00599C?logo=c&logoColor=white)
![Header only](https://img.shields.io/badge/header--only-1%20ficheiro-2ea44f)
![Sem dependências](https://img.shields.io/badge/depend%C3%AAncias-0-2ea44f)
![Licença MIT-0](https://img.shields.io/badge/licen%C3%A7a-MIT--0-blue)

</div>

## Índice

- [Funcionalidades](#funcionalidades)
- [Instalação](#instalação)
- [Utilização rápida](#utilização-rápida)
- [Referência da API](#referência-da-api)
- [Estrutura do projecto](#estrutura-do-projecto)
- [Compilar e testar](#compilar-e-testar)
- [Limitações](#limitações)
- [Contribuir](#contribuir)
- [Licença](#licença)

## Funcionalidades

| Módulo | O que faz |
|---|---|
| IBAN | Valida e formata IBAN angolano (AO06) |
| Telefone | Valida, classifica e formata números +244 |
| Kwanzas | Formata e lê valores monetários |
| Extenso | Escreve números e valores por extenso |
| Províncias | Lista e procura as 21 províncias |

**Princípios:**

- Um só ficheiro, sem dependências além da biblioteca padrão do C.
- Sem `malloc` e sem variáveis globais mutáveis.
- Dinheiro em cêntimos inteiros, sem erros de vírgula flutuante.
- Se o texto não couber no buffer, a função devolve `false` e deixa-o vazio.

## Instalação

Copie o `angola.h` para o seu projecto, ou descarregue-o:

```bash
curl -O https://raw.githubusercontent.com/anilp07x/angola-h/main/angola.h
```

Requer um compilador C99; também compila como C++17. A macro `AO_VERSAO` indica a versão, e as versões publicadas estão em [Releases](https://github.com/anilp07x/angola-h/releases).

## Utilização rápida

```c
#include "angola.h"
#include <stdio.h>

int main(void)
{
    char texto[AO_TAM_EXTENSO];

    if (ao_kwanzas_extenso(150050, texto, sizeof texto)) {   /* 1 500,50 Kz */
        printf("%s\n", texto);
    }
    return 0;
}
```

Resultado:

```text
mil e quinhentos kwanzas e cinquenta cêntimos
```

## Referência da API

As funções que escrevem texto recebem o buffer e o seu tamanho, e devolvem `false` se a entrada for inválida ou o buffer for pequeno.

### IBAN

| Função | Descrição |
|---|---|
| `ao_iban_valido(iban)` | Confirma o formato AO06 e o módulo 97. Aceita espaços e minúsculas. |
| `ao_iban_formatar(iban, buf, tam)` | Agrupa o IBAN de 4 em 4. |

```c
char iban[AO_TAM_IBAN];

ao_iban_valido("ao06 0044 0000 6729 5030 1010 2");            /* true */
ao_iban_formatar("AO06004400006729503010102", iban, sizeof iban);
/* "AO06 0044 0000 6729 5030 1010 2" */
```

### Telefone

| Função | Descrição |
|---|---|
| `ao_telefone_valido(numero)` | Indica se o número é angolano e válido. |
| `ao_telefone_tipo(numero)` | Devolve `AO_TELEFONE_MOVEL`, `AO_TELEFONE_FIXO` ou `AO_TELEFONE_INVALIDO`. |
| `ao_telefone_formatar(numero, buf, tam)` | Formata como `+244 XXX XXX XXX`. |

```c
char numero[AO_TAM_TELEFONE];

ao_telefone_tipo("+244 222 123 456");                          /* AO_TELEFONE_FIXO */
ao_telefone_formatar("923456789", numero, sizeof numero);      /* "+244 923 456 789" */
```

### Kwanzas e valores por extenso

| Função | Descrição |
|---|---|
| `ao_kwanzas_formatar(centimos, buf, tam)` | Formata o valor, por exemplo `1.234,56 Kz`. |
| `ao_kwanzas_ler(texto, &centimos)` | Lê `1.500,50 Kz`, `1500,5` ou `1 500,50`. |
| `ao_kwanzas_extenso(centimos, buf, tam)` | Escreve o valor por extenso. |
| `ao_numero_extenso(valor, buf, tam)` | Escreve um inteiro abaixo de 10¹⁸. |

```c
char valor[AO_TAM_KWANZAS];

ao_kwanzas_formatar(123456789, valor, sizeof valor);           /* "1.234.567,89 Kz" */

int64_t centimos;
ao_kwanzas_ler("1.500,50 Kz", &centimos);                         /* 150050 */
```

| Cêntimos | Por extenso |
|---:|---|
| `100` | um kwanza |
| `100100` | mil e um kwanzas |
| `100000000` | um milhão de kwanzas |
| `250000000000` | dois mil e quinhentos milhões de kwanzas |

### Províncias

| Função | Descrição |
|---|---|
| `ao_provincia(indice)` | Nome da província (índice de 0 a 20), ou `NULL`. |
| `ao_provincia_procurar(nome)` | Nome oficial, ignorando maiúsculas e acentos, ou `NULL`. |

```c
for (size_t i = 0; i < AO_TOTAL_PROVINCIAS; i++) {
    puts(ao_provincia(i));
}

ao_provincia_procurar("uige");                                 /* "Uíge" */
```

<details>
<summary>Ver as 21 províncias</summary>

Bengo, Benguela, Bié, Cabinda, Cuando, Cuanza Norte, Cuanza Sul, Cubango, Cunene, Huambo, Huíla, Icolo e Bengo, Luanda, Lunda Norte, Lunda Sul, Malanje, Moxico, Moxico Leste, Namibe, Uíge e Zaire.

</details>

## Estrutura do projecto

```text
angola-h/
├── .github/          testes automáticos no GitHub Actions
├── angola.h          biblioteca (o único ficheiro necessário)
├── exemplos/
│   └── exemplo.c     programa de demonstração
├── testes/
│   └── testes.c      testes automáticos
├── LICENSE
└── README.md
```

## Compilar e testar

A partir da raiz do repositório:

```bash
# exemplo
gcc -std=c99 -I. exemplos/exemplo.c -o exemplo && ./exemplo

# testes
gcc -std=c99 -Wall -Wextra -I. testes/testes.c -o testar && ./testar
```

Os textos estão em UTF-8. No MSVC, compile com `/utf-8`. Na consola do Windows, use `SetConsoleOutputCP(CP_UTF8)`, como em [`exemplos/exemplo.c`](exemplos/exemplo.c).

## Limitações

- A validação do IBAN confirma o formato e o dígito de controlo, não que a conta exista.
- Os prefixos móveis aceites são `91`, `92`, `93`, `94`, `95` e `99`. Confirme-os com o INACOM; a lista está numa única linha do `angola.h`.
- As províncias seguem a divisão em 21 (Lei n.º 14/24), confirmada em fontes secundárias.

## Contribuir

Encontrou um erro ou um prefixo em falta? Abra uma *issue* ou um *pull request*, de preferência com um teste em `testes/testes.c`.

## Licença

[MIT-0](LICENSE): use, copie e modifique livremente, sem obrigação de atribuição.
