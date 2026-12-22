/* gcc -std=c99 -Wall -Wextra -I. testes/testes.c -o testar && ./testar */
#include "angola.h"

#include <stdio.h>
#include <string.h>

static int falhas = 0;
static int verificacoes = 0;

#define VERIFICAR(condicao) verificar((condicao), #condicao, __LINE__)

static void verificar(bool passou, const char *condicao, int linha)
{
    verificacoes++;
    if (!passou) {
        falhas++;
        printf("FALHOU (linha %d): %s\n", linha, condicao);
    }
}

static void verificar_texto(const char *obtido, const char *esperado, int linha)
{
    verificacoes++;
    if (strcmp(obtido, esperado) != 0) {
        falhas++;
        printf("FALHOU (linha %d): esperado \"%s\", obtido \"%s\"\n", linha, esperado, obtido);
    }
}

static void testar_iban(void)
{
    char texto[AO_TAM_IBAN];

    VERIFICAR(ao_iban_valido("AO06004400006729503010102"));
    VERIFICAR(ao_iban_valido("ao06 0044 0000 6729 5030 1010 2"));
    VERIFICAR(!ao_iban_valido("AO06004400006729503010103"));  /* dígito errado */
    VERIFICAR(!ao_iban_valido("AO07004400006729503010102"));
    VERIFICAR(!ao_iban_valido("PT50004400006729503010102"));
    VERIFICAR(!ao_iban_valido("AO0600440000672950301010"));   /* curto */
    VERIFICAR(!ao_iban_valido("AO060044000067295030101020")); /* longo */
    VERIFICAR(!ao_iban_valido("AO0600440000672950301010X"));
    VERIFICAR(!ao_iban_valido(""));
    VERIFICAR(!ao_iban_valido(NULL));

    VERIFICAR(ao_iban_formatar("AO06004400006729503010102", texto, sizeof texto));
    verificar_texto(texto, "AO06 0044 0000 6729 5030 1010 2", __LINE__);
    VERIFICAR(!ao_iban_formatar("AO06004400006729503010102", texto, 10));
    verificar_texto(texto, "", __LINE__);
}

static void testar_telefone(void)
{
    char texto[AO_TAM_TELEFONE];

    VERIFICAR(ao_telefone_tipo("+244 923 456 789") == AO_TELEFONE_MOVEL);
    VERIFICAR(ao_telefone_tipo("00244923456789") == AO_TELEFONE_MOVEL);
    VERIFICAR(ao_telefone_tipo("244-951-234-567") == AO_TELEFONE_MOVEL);
    VERIFICAR(ao_telefone_tipo("912345678") == AO_TELEFONE_MOVEL);
    VERIFICAR(ao_telefone_tipo("+244 222 123 456") == AO_TELEFONE_FIXO);
    VERIFICAR(!ao_telefone_valido("+351 923 456 789"));
    VERIFICAR(!ao_telefone_valido("+923456789"));
    VERIFICAR(!ao_telefone_valido("96 345 6789"));
    VERIFICAR(!ao_telefone_valido("92345678"));
    VERIFICAR(!ao_telefone_valido("9234567890"));
    VERIFICAR(!ao_telefone_valido("923 456 78a"));
    VERIFICAR(!ao_telefone_valido("923+456789"));
    VERIFICAR(!ao_telefone_valido(""));
    VERIFICAR(!ao_telefone_valido(NULL));

    VERIFICAR(ao_telefone_formatar("923456789", texto, sizeof texto));
    verificar_texto(texto, "+244 923 456 789", __LINE__);
    VERIFICAR(!ao_telefone_formatar("923456789", texto, sizeof texto - 1));
}

static void testar_formato(int64_t centimos, const char *esperado, int linha)
{
    char texto[AO_TAM_KWANZAS];
    verificar(ao_kwanzas_formatar(centimos, texto, sizeof texto), "formatar", linha);
    verificar_texto(texto, esperado, linha);
}

static void testar_extenso(int64_t centimos, const char *esperado, int linha)
{
    char texto[AO_TAM_EXTENSO];
    verificar(ao_kwanzas_extenso(centimos, texto, sizeof texto), "extenso", linha);
    verificar_texto(texto, esperado, linha);
}

static void testar_kwanzas(void)
{
    testar_formato(0, "0,00 Kz", __LINE__);
    testar_formato(5, "0,05 Kz", __LINE__);
    testar_formato(100000, "1.000,00 Kz", __LINE__);
    testar_formato(123456789, "1.234.567,89 Kz", __LINE__);
    testar_formato(-150050, "-1.500,50 Kz", __LINE__);
    testar_formato(INT64_MIN, "-92.233.720.368.547.758,08 Kz", __LINE__);

    testar_extenso(0, "zero kwanzas", __LINE__);
    testar_extenso(1, "um cêntimo", __LINE__);
    testar_extenso(100, "um kwanza", __LINE__);
    testar_extenso(101, "um kwanza e um cêntimo", __LINE__);
    testar_extenso(1600, "dezasseis kwanzas", __LINE__);
    testar_extenso(10000, "cem kwanzas", __LINE__);
    testar_extenso(10100, "cento e um kwanzas", __LINE__);
    testar_extenso(100000, "mil kwanzas", __LINE__);
    testar_extenso(100100, "mil e um kwanzas", __LINE__);
    testar_extenso(150050, "mil e quinhentos kwanzas e cinquenta cêntimos", __LINE__);
    testar_extenso(123400, "mil duzentos e trinta e quatro kwanzas", __LINE__);
    testar_extenso(100000000, "um milhão de kwanzas", __LINE__);
    testar_extenso(100000100, "um milhão e um kwanzas", __LINE__);
    testar_extenso(120000000, "um milhão e duzentos mil kwanzas", __LINE__);
    testar_extenso(250000000000, "dois mil e quinhentos milhões de kwanzas", __LINE__);
    testar_extenso(100000000000, "mil milhões de kwanzas", __LINE__);
    testar_extenso(100000000000000, "um bilião de kwanzas", __LINE__);
    testar_extenso(-200, "menos dois kwanzas", __LINE__);
}

static void testar_limites_extenso(void)
{
    char texto[AO_TAM_EXTENSO];

    /* Os piores casos têm de caber em AO_TAM_EXTENSO. */
    VERIFICAR(ao_kwanzas_extenso(INT64_MIN, texto, sizeof texto));
    VERIFICAR(ao_kwanzas_extenso(-44444444444444444, texto, sizeof texto));
    VERIFICAR(ao_numero_extenso(444444444444444444u, texto, sizeof texto));
    VERIFICAR(ao_numero_extenso(999999999999999999u, texto, sizeof texto));
    VERIFICAR(!ao_numero_extenso(1000000000000000000u, texto, sizeof texto));
    VERIFICAR(!ao_numero_extenso(21, texto, 5));
    verificar_texto(texto, "", __LINE__);
    VERIFICAR(!ao_numero_extenso(21, NULL, 0));
}

static void testar_provincias(void)
{
    for (size_t i = 0; i < AO_TOTAL_PROVINCIAS; i++) {
        VERIFICAR(ao_provincia(i) != NULL);
    }
    VERIFICAR(ao_provincia(AO_TOTAL_PROVINCIAS) == NULL);
    verificar_texto(ao_provincia(0), "Bengo", __LINE__);
    verificar_texto(ao_provincia(20), "Zaire", __LINE__);
}

static void testar_leitura(const char *entrada, int64_t esperado, int linha)
{
    int64_t centimos = 0;
    verificar(ao_kwanzas_ler(entrada, &centimos) && centimos == esperado, entrada, linha);
}

static void testar_leitura_kwanzas(void)
{
    static const char *const invalidos[] = {
        "", " ", "Kz", "-", "abc", "1.5", "1,", ",50", "1,234", "1.00",
        "1234.567", "1.234 567", "1..000", "12 34", "1,00 USD", "1 Kz 2",
        "92.233.720.368.547.758,08", "99999999999999999999",
        "0.500", "00.500", "0 500", "01.000,00", "-0.500"
    };
    int64_t centimos = 7;

    testar_leitura("1.500,50 Kz", 150050, __LINE__);
    testar_leitura("1500,5", 150050, __LINE__);
    testar_leitura("  1 500,50 kz ", 150050, __LINE__);
    testar_leitura("0", 0, __LINE__);
    testar_leitura("0,05", 5, __LINE__);
    testar_leitura("-1.234.567,89 Kz", -123456789, __LINE__);
    testar_leitura("92.233.720.368.547.758,07", INT64_MAX, __LINE__);
    testar_leitura("-92.233.720.368.547.758,08 Kz", INT64_MIN, __LINE__);

    for (size_t i = 0; i < sizeof invalidos / sizeof invalidos[0]; i++) {
        verificar(!ao_kwanzas_ler(invalidos[i], &centimos), invalidos[i], __LINE__);
    }
    VERIFICAR(centimos == 7);
    VERIFICAR(!ao_kwanzas_ler(NULL, &centimos));
    VERIFICAR(!ao_kwanzas_ler("1", NULL));
}

static void testar_procura(const char *entrada, const char *esperado, int linha)
{
    const char *nome = ao_provincia_procurar(entrada);
    verificar(nome != NULL, entrada, linha);
    if (nome != NULL) {
        verificar_texto(nome, esperado, linha);
    }
}

static void testar_procura_provincias(void)
{
    for (size_t i = 0; i < AO_TOTAL_PROVINCIAS; i++) {
        testar_procura(ao_provincia(i), ao_provincia(i), __LINE__);
    }
    testar_procura("uige", "Uíge", __LINE__);
    testar_procura("  HUÍLA ", "Huíla", __LINE__);
    testar_procura("bie", "Bié", __LINE__);
    testar_procura("Ícolo e Bengo", "Icolo e Bengo", __LINE__);
    testar_procura("moxico leste", "Moxico Leste", __LINE__);

    VERIFICAR(ao_provincia_procurar("Cuando Cubango") == NULL);
    VERIFICAR(ao_provincia_procurar("Luand") == NULL);
    VERIFICAR(ao_provincia_procurar("Luandaa") == NULL);
    VERIFICAR(ao_provincia_procurar("\xC3") == NULL);
    VERIFICAR(ao_provincia_procurar("") == NULL);
    VERIFICAR(ao_provincia_procurar(NULL) == NULL);
}

int main(void)
{
    testar_leitura_kwanzas();
    testar_procura_provincias();
    testar_iban();
    testar_telefone();
    testar_kwanzas();
    testar_limites_extenso();
    testar_provincias();

    printf("%d verificações, %d falhas\n", verificacoes, falhas);
    return falhas == 0 ? 0 : 1;
}
