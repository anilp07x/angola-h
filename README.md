<div align="center">

# 🇦🇴 angola.h

**Facturas e pagamentos em Angola, num único ficheiro C.**

IBAN AO06 · Telefones +244 · Kwanzas · Valores por extenso · 21 províncias

![C99](https://img.shields.io/badge/C-99-00599C?logo=c&logoColor=white)
![Header only](https://img.shields.io/badge/header--only-1%20ficheiro-2ea44f)
![Sem dependências](https://img.shields.io/badge/depend%C3%AAncias-0-2ea44f)
![Licença MIT-0](https://img.shields.io/badge/licen%C3%A7a-MIT--0-blue)

[Começar](#-começar-em-30-segundos) · [Exemplos](#-exemplos) · [API](#-api) · [Testes](#-testes)

</div>

---

## ✨ Porquê usar

| Vantagem | O que significa |
|---|---|
| 📄 **Um só ficheiro** | Copie `angola.h` para o projecto. Não há nada para compilar à parte. |
| 🪶 **Leve** | Só a biblioteca padrão do C. Sem `malloc`, sem variáveis globais mutáveis. |
| 💰 **Seguro com dinheiro** | Valores em cêntimos inteiros, sem erros de `float`. |
| 🛡️ **Seguro com buffers** | Se o texto não couber, a função devolve `false` e não escreve fora do buffer. |

## 🚀 Começar em 30 segundos

Descarregue o ficheiro:

```bash
curl -O https://raw.githubusercontent.com/anilp07x/angola-h/main/angola.h
```

E use:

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

```text
mil e quinhentos kwanzas e cinquenta cêntimos
```

## 🧾 Exemplos

### 🏦 IBAN

```c
char iban[AO_TAM_IBAN];

ao_iban_valido("ao06 0044 0000 6729 5030 1010 2");            /* true */
ao_iban_formatar("AO06004400006729503010102", iban, sizeof iban);
/* "AO06 0044 0000 6729 5030 1010 2" */
```

### 📱 Telefones

```c
char numero[AO_TAM_TELEFONE];

ao_telefone_tipo("+244 222 123 456");                          /* AO_TELEFONE_FIXO */
ao_telefone_formatar("923456789", numero, sizeof numero);      /* "+244 923 456 789" */
```

### 💵 Kwanzas

```c
char valor[AO_TAM_KWANZAS];

ao_kwanzas_formatar(123456789, valor, sizeof valor);           /* "1.234.567,89 Kz" */
```

### ✍️ Por extenso

| Cêntimos | Resultado |
|---:|---|
| `100` | um kwanza |
| `100100` | mil e um kwanzas |
| `100000000` | um milhão de kwanzas |
| `250000000000` | dois mil e quinhentos milhões de kwanzas |

### 🗺️ Províncias

```c
for (size_t i = 0; i < AO_TOTAL_PROVINCIAS; i++) {
    puts(ao_provincia(i));
}
```

<details>
<summary><b>Ver as 21 províncias</b></summary>

Bengo · Benguela · Bié · Cabinda · Cuando · Cuanza Norte · Cuanza Sul · Cubango · Cunene · Huambo · Huíla · Icolo e Bengo · Luanda · Lunda Norte · Lunda Sul · Malanje · Moxico · Moxico Leste · Namibe · Uíge · Zaire

</details>

## 📚 API

| Função | O que faz |
|---|---|
| `ao_iban_valido` | Confirma o formato AO06 e o módulo 97 |
| `ao_iban_formatar` | Agrupa o IBAN de 4 em 4 |
| `ao_telefone_valido` | Valida um número angolano |
| `ao_telefone_tipo` | Indica se é móvel, fixo ou inválido |
| `ao_telefone_formatar` | Devolve `+244 9XX XXX XXX` |
| `ao_kwanzas_formatar` | Cêntimos → `1.234,56 Kz` |
| `ao_kwanzas_extenso` | Cêntimos → texto |
| `ao_numero_extenso` | Número inteiro (abaixo de 10¹⁸) → texto |
| `ao_provincia` | Nome da província pelo índice (0 a 20) |

> [!NOTE]
> Os textos estão em **UTF-8**. No MSVC compile com `/utf-8`; na consola do Windows use `SetConsoleOutputCP(CP_UTF8)`, como em [`exemplo.c`](exemplo.c).

## 🧪 Testes

```bash
gcc -std=c99 -Wall -Wextra testes.c -o testes && ./testes
```

## ⚠️ Antes de usar em produção

- A validação do IBAN confirma o formato e o dígito de controlo, **não que a conta exista**.
- Os prefixos móveis aceites são `91`, `92`, `93`, `94`, `95` e `99`. Confirme com o INACOM; a lista está numa única linha do `angola.h`.
- As províncias seguem a divisão em 21 (Lei n.º 14/24), confirmada em fontes secundárias.

## 🤝 Contribuir

Encontrou um erro ou um prefixo em falta? Abra uma *issue* ou um *pull request*, de preferência com um teste em `testes.c`.

## 📜 Licença

[MIT-0](LICENSE): use, copie e modifique livremente, sem obrigação de atribuição.
