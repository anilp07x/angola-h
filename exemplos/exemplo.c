/* gcc -std=c99 -I. exemplos/exemplo.c -o exemplo && ./exemplo */
#include "angola.h"

#include <stdio.h>
#ifdef _WIN32
#include <windows.h>
#endif

int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8); /* para os acentos aparecerem no Windows */
#endif
    const int64_t total_centimos = 123456750;
    char iban[AO_TAM_IBAN];
    char telefone[AO_TAM_TELEFONE];
    char valor[AO_TAM_KWANZAS];
    char extenso[AO_TAM_EXTENSO];

    if (ao_iban_formatar("AO06004400006729503010102", iban, sizeof iban)) {
        printf("IBAN:     %s\n", iban);
    }
    if (ao_telefone_formatar("923456789", telefone, sizeof telefone)) {
        printf("Telefone: %s\n", telefone);
    }
    if (ao_kwanzas_formatar(total_centimos, valor, sizeof valor)
        && ao_kwanzas_extenso(total_centimos, extenso, sizeof extenso)) {
        printf("Total:    %s (%s)\n", valor, extenso);
    }

    printf("\nProvíncias:\n");
    for (size_t i = 0; i < AO_TOTAL_PROVINCIAS; i++) {
        printf("  %2zu. %s\n", i + 1, ao_provincia(i));
    }
    return 0;
}
