/*
 * angola.h - utilitários para facturas e pagamentos em Angola.
 *
 *   - validar e formatar IBAN angolano (AO06)
 *   - validar e formatar números de telefone (+244)
 *   - formatar e ler valores em kwanzas
 *   - escrever valores por extenso
 *   - listar e procurar as 21 províncias (Lei n.º 14/24)
 *
 * Como usar: copie este ficheiro para o projecto e faça #include "angola.h".
 * Requer C99. O ficheiro e os textos devolvidos estão em UTF-8
 * (no MSVC compile com /utf-8).
 *
 * Os valores monetários são sempre inteiros em cêntimos: 1 500,50 Kz = 150050.
 * Nunca use float ou double para dinheiro.
 *
 * As funções que escrevem texto devolvem false se a entrada for inválida ou se
 * o buffer for pequeno; nesse caso o buffer fica com a cadeia vazia.
 *
 * Os nomes começados por ao_int_ são internos.
 *
 * Licença MIT-0: use, copie e modifique livremente, sem obrigação de atribuição
 * e sem qualquer garantia.
 */
#ifndef ANGOLA_H
#define ANGOLA_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define AO_VERSAO "1.0.1"

/* Tamanhos de buffer suficientes, incluindo o terminador. */
#define AO_TAM_IBAN     32
#define AO_TAM_TELEFONE 17
#define AO_TAM_KWANZAS  32
#define AO_TAM_EXTENSO  512

/* ---------------------------------------------------------------- texto --- */

typedef struct {
    char  *dados;
    size_t capacidade;
    size_t usado;
    bool   transbordou;
} ao_int_texto;

static inline ao_int_texto ao_int_texto_novo(char *buffer, size_t capacidade)
{
    ao_int_texto texto = { buffer, capacidade, 0, buffer == NULL || capacidade == 0 };
    if (!texto.transbordou) {
        buffer[0] = '\0';
    }
    return texto;
}

static inline void ao_int_juntar_char(ao_int_texto *texto, char c)
{
    if (texto->transbordou || texto->usado + 1 >= texto->capacidade) {
        texto->transbordou = true;
        return;
    }
    texto->dados[texto->usado++] = c;
    texto->dados[texto->usado] = '\0';
}

static inline void ao_int_juntar(ao_int_texto *texto, const char *parte)
{
    while (*parte != '\0') {
        ao_int_juntar_char(texto, *parte++);
    }
}

static inline bool ao_int_concluir(ao_int_texto *texto)
{
    if (texto->transbordou && texto->dados != NULL && texto->capacidade > 0) {
        texto->dados[0] = '\0';
    }
    return !texto->transbordou;
}

static inline bool ao_int_falhar(char *buffer, size_t capacidade)
{
    (void)ao_int_texto_novo(buffer, capacidade);
    return false;
}

static inline bool ao_int_e_digito(char c)
{
    return c >= '0' && c <= '9';
}

/* ----------------------------------------------------------------- IBAN --- */

#define AO_INT_IBAN_COMPRIMENTO 25
#define AO_INT_IBAN_PREFIXO     "AO06"

static inline char ao_int_maiuscula(char c)
{
    return (c >= 'a' && c <= 'z') ? (char)(c - 'a' + 'A') : c;
}

/* Copia o IBAN sem espaços e em maiúsculas. */
static inline bool ao_int_iban_normalizar(const char *entrada,
                                          char saida[AO_INT_IBAN_COMPRIMENTO + 1])
{
    size_t n = 0;
    if (entrada == NULL) {
        return false;
    }
    for (; *entrada != '\0'; entrada++) {
        if (*entrada == ' ') {
            continue;
        }
        if (n == AO_INT_IBAN_COMPRIMENTO) {
            return false;
        }
        saida[n++] = ao_int_maiuscula(*entrada);
    }
    saida[n] = '\0';
    return n == AO_INT_IBAN_COMPRIMENTO;
}

static inline bool ao_int_iban_tem_formato(const char *iban)
{
    const char *prefixo = AO_INT_IBAN_PREFIXO;
    size_t i = 0;
    for (; prefixo[i] != '\0'; i++) {
        if (iban[i] != prefixo[i]) {
            return false;
        }
    }
    for (; i < AO_INT_IBAN_COMPRIMENTO; i++) {
        if (!ao_int_e_digito(iban[i])) {
            return false;
        }
    }
    return true;
}

/* Resto ISO 7064 (MOD 97-10): os 4 primeiros caracteres passam para o fim. */
static inline unsigned ao_int_iban_mod97(const char *iban)
{
    unsigned resto = 0;
    for (size_t i = 0; i < AO_INT_IBAN_COMPRIMENTO; i++) {
        char c = iban[(i + 4) % AO_INT_IBAN_COMPRIMENTO];
        if (ao_int_e_digito(c)) {
            resto = (resto * 10 + (unsigned)(c - '0')) % 97;
        } else {
            resto = (resto * 100 + (unsigned)(c - 'A') + 10) % 97;
        }
    }
    return resto;
}

static inline bool ao_int_iban_ler(const char *entrada,
                                   char iban[AO_INT_IBAN_COMPRIMENTO + 1])
{
    return ao_int_iban_normalizar(entrada, iban)
        && ao_int_iban_tem_formato(iban)
        && ao_int_iban_mod97(iban) == 1;
}

/* Aceita espaços e minúsculas. Não confirma que a conta existe. */
static inline bool ao_iban_valido(const char *entrada)
{
    char iban[AO_INT_IBAN_COMPRIMENTO + 1];
    return ao_int_iban_ler(entrada, iban);
}

/* "AO06 0044 0000 6729 5030 1010 2" */
static inline bool ao_iban_formatar(const char *entrada, char *buffer, size_t capacidade)
{
    char iban[AO_INT_IBAN_COMPRIMENTO + 1];
    if (!ao_int_iban_ler(entrada, iban)) {
        return ao_int_falhar(buffer, capacidade);
    }
    ao_int_texto texto = ao_int_texto_novo(buffer, capacidade);
    for (size_t i = 0; i < AO_INT_IBAN_COMPRIMENTO; i++) {
        if (i > 0 && i % 4 == 0) {
            ao_int_juntar_char(&texto, ' ');
        }
        ao_int_juntar_char(&texto, iban[i]);
    }
    return ao_int_concluir(&texto);
}

/* ------------------------------------------------------------- telefone --- */

#define AO_INT_TELEFONE_DIGITOS 9
#define AO_INT_TELEFONE_MAXIMO  14 /* 00244 + 9 dígitos */

typedef enum {
    AO_TELEFONE_INVALIDO = 0,
    AO_TELEFONE_MOVEL,
    AO_TELEFONE_FIXO
} ao_tipo_telefone;

static inline bool ao_int_e_separador(char c)
{
    return c == ' ' || c == '-' || c == '.' || c == '(' || c == ')';
}

/* Recolhe os dígitos; o '+' só é aceite antes do primeiro dígito. */
static inline bool ao_int_telefone_digitos(const char *entrada,
                                           char digitos[AO_INT_TELEFONE_MAXIMO + 1],
                                           size_t *quantos,
                                           bool *tem_mais)
{
    size_t n = 0;
    *tem_mais = false;
    if (entrada == NULL) {
        return false;
    }
    for (; *entrada != '\0'; entrada++) {
        char c = *entrada;
        if (ao_int_e_separador(c)) {
            continue;
        }
        if (c == '+' && n == 0 && !*tem_mais) {
            *tem_mais = true;
        } else if (ao_int_e_digito(c) && n < AO_INT_TELEFONE_MAXIMO) {
            digitos[n++] = c;
        } else {
            return false;
        }
    }
    digitos[n] = '\0';
    *quantos = n;
    return true;
}

static inline bool ao_int_comeca_por(const char *texto, const char *prefixo)
{
    while (*prefixo != '\0') {
        if (*texto++ != *prefixo++) {
            return false;
        }
    }
    return true;
}

/* Devolve quantos dígitos pertencem ao indicativo, ou -1 se não for Angola. */
static inline int ao_int_telefone_indicativo(const char *digitos, size_t quantos,
                                             bool tem_mais)
{
    if (tem_mais) {
        return (quantos == 12 && ao_int_comeca_por(digitos, "244")) ? 3 : -1;
    }
    if (quantos == 14 && ao_int_comeca_por(digitos, "00244")) {
        return 5;
    }
    if (quantos == 12 && ao_int_comeca_por(digitos, "244")) {
        return 3;
    }
    return quantos == AO_INT_TELEFONE_DIGITOS ? 0 : -1;
}

static inline ao_tipo_telefone ao_int_telefone_classificar(const char *nacional)
{
    /* Prefixos móveis: actualize aqui se o INACOM atribuir novos. */
    static const char *const moveis[] = { "91", "92", "93", "94", "95", "99" };

    if (nacional[0] == '2') {
        return AO_TELEFONE_FIXO;
    }
    for (size_t i = 0; i < sizeof moveis / sizeof moveis[0]; i++) {
        if (ao_int_comeca_por(nacional, moveis[i])) {
            return AO_TELEFONE_MOVEL;
        }
    }
    return AO_TELEFONE_INVALIDO;
}

static inline ao_tipo_telefone ao_int_telefone_ler(const char *entrada,
                                                   char nacional[AO_INT_TELEFONE_DIGITOS + 1])
{
    char digitos[AO_INT_TELEFONE_MAXIMO + 1];
    size_t quantos = 0;
    bool tem_mais = false;

    if (!ao_int_telefone_digitos(entrada, digitos, &quantos, &tem_mais)) {
        return AO_TELEFONE_INVALIDO;
    }
    int inicio = ao_int_telefone_indicativo(digitos, quantos, tem_mais);
    if (inicio < 0) {
        return AO_TELEFONE_INVALIDO;
    }
    for (size_t i = 0; i <= AO_INT_TELEFONE_DIGITOS; i++) {
        nacional[i] = digitos[(size_t)inicio + i];
    }
    return ao_int_telefone_classificar(nacional);
}

static inline ao_tipo_telefone ao_telefone_tipo(const char *entrada)
{
    char nacional[AO_INT_TELEFONE_DIGITOS + 1];
    return ao_int_telefone_ler(entrada, nacional);
}

static inline bool ao_telefone_valido(const char *entrada)
{
    return ao_telefone_tipo(entrada) != AO_TELEFONE_INVALIDO;
}

/* "+244 923 456 789" */
static inline bool ao_telefone_formatar(const char *entrada, char *buffer, size_t capacidade)
{
    char nacional[AO_INT_TELEFONE_DIGITOS + 1];
    if (ao_int_telefone_ler(entrada, nacional) == AO_TELEFONE_INVALIDO) {
        return ao_int_falhar(buffer, capacidade);
    }
    ao_int_texto texto = ao_int_texto_novo(buffer, capacidade);
    ao_int_juntar(&texto, "+244");
    for (size_t i = 0; i < AO_INT_TELEFONE_DIGITOS; i++) {
        if (i % 3 == 0) {
            ao_int_juntar_char(&texto, ' ');
        }
        ao_int_juntar_char(&texto, nacional[i]);
    }
    return ao_int_concluir(&texto);
}

/* -------------------------------------------------------------- kwanzas --- */

/* Valor absoluto seguro, mesmo para INT64_MIN. */
static inline uint64_t ao_int_absoluto(int64_t valor)
{
    return valor < 0 ? 0u - (uint64_t)valor : (uint64_t)valor;
}

static inline void ao_int_juntar_milhares(ao_int_texto *texto, uint64_t valor)
{
    char invertido[20];
    size_t n = 0;
    do {
        invertido[n++] = (char)('0' + valor % 10);
        valor /= 10;
    } while (valor > 0);

    while (n > 0) {
        ao_int_juntar_char(texto, invertido[--n]);
        if (n > 0 && n % 3 == 0) {
            ao_int_juntar_char(texto, '.');
        }
    }
}

/* 123456789 cêntimos -> "1.234.567,89 Kz" */
static inline bool ao_kwanzas_formatar(int64_t centimos, char *buffer, size_t capacidade)
{
    uint64_t total = ao_int_absoluto(centimos);
    unsigned fraccao = (unsigned)(total % 100);
    ao_int_texto texto = ao_int_texto_novo(buffer, capacidade);

    if (centimos < 0) {
        ao_int_juntar_char(&texto, '-');
    }
    ao_int_juntar_milhares(&texto, total / 100);
    ao_int_juntar_char(&texto, ',');
    ao_int_juntar_char(&texto, (char)('0' + fraccao / 10));
    ao_int_juntar_char(&texto, (char)('0' + fraccao % 10));
    ao_int_juntar(&texto, " Kz");
    return ao_int_concluir(&texto);
}

static inline const char *ao_int_saltar_espacos(const char *texto)
{
    while (*texto == ' ') {
        texto++;
    }
    return texto;
}

/* Acrescenta um dígito sem ultrapassar o limite. */
static inline bool ao_int_acumular(uint64_t *total, char digito, uint64_t limite)
{
    uint64_t valor = (uint64_t)(digito - '0');
    if (*total > (limite - valor) / 10) {
        return false;
    }
    *total = *total * 10 + valor;
    return true;
}

static inline bool ao_int_tres_digitos(const char *texto)
{
    return ao_int_e_digito(texto[0]) && ao_int_e_digito(texto[1])
        && ao_int_e_digito(texto[2]) && !ao_int_e_digito(texto[3]);
}

/*
 * Lê os kwanzas inteiros. Os milhares podem vir separados por '.' ou por
 * espaço, sempre o mesmo e em grupos de três. Um número começado por zero não
 * tem milhares: "0.500" é recusado em vez de ser lido como quinhentos.
 */
static inline bool ao_int_ler_inteiros(const char **cursor, uint64_t *total,
                                       uint64_t limite)
{
    const char *p = *cursor;
    size_t digitos = 0;
    char separador = '\0';
    bool comeca_por_zero = *p == '0';

    while (ao_int_e_digito(*p)) {
        if (!ao_int_acumular(total, *p++, limite)) {
            return false;
        }
        digitos++;
    }
    if (digitos == 0) {
        return false;
    }
    while ((*p == '.' || *p == ' ') && ao_int_tres_digitos(p + 1)) {
        if (comeca_por_zero || digitos > 3 || (separador != '\0' && *p != separador)) {
            return false;
        }
        separador = *p++;
        for (int i = 0; i < 3; i++) {
            if (!ao_int_acumular(total, *p++, limite)) {
                return false;
            }
        }
        digitos = 3;
    }
    *cursor = p;
    return true;
}

/* Lê os cêntimos opcionais (",5" ou ",50") e junta-os ao total. */
static inline bool ao_int_ler_fraccao(const char **cursor, uint64_t *total,
                                      uint64_t limite)
{
    const char *p = *cursor;
    char dezenas = '0';
    char unidades = '0';

    if (*p == ',') {
        p++;
        if (!ao_int_e_digito(*p)) {
            return false;
        }
        dezenas = *p++;
        if (ao_int_e_digito(*p)) {
            unidades = *p++;
        }
    }
    *cursor = p;
    return ao_int_acumular(total, dezenas, limite)
        && ao_int_acumular(total, unidades, limite);
}

/* Depois do número só se aceitam espaços e o símbolo "Kz". */
static inline bool ao_int_so_resta_simbolo(const char *p)
{
    p = ao_int_saltar_espacos(p);
    if (ao_int_maiuscula(p[0]) == 'K' && ao_int_maiuscula(p[1]) == 'Z') {
        p = ao_int_saltar_espacos(p + 2);
    }
    return *p == '\0';
}

/*
 * Operação inversa de ao_kwanzas_formatar: "1.500,50 Kz" -> 150050.
 * Também aceita "1500,50" e "1 500,5". Em caso de erro devolve false e não
 * altera *centimos.
 */
static inline bool ao_kwanzas_ler(const char *entrada, int64_t *centimos)
{
    if (entrada == NULL || centimos == NULL) {
        return false;
    }
    const char *p = ao_int_saltar_espacos(entrada);
    bool negativo = *p == '-';
    if (negativo) {
        p++;
    }
    uint64_t limite = (uint64_t)INT64_MAX + (negativo ? 1u : 0u);
    uint64_t total = 0;

    if (!ao_int_ler_inteiros(&p, &total, limite)
        || !ao_int_ler_fraccao(&p, &total, limite)
        || !ao_int_so_resta_simbolo(p)) {
        return false;
    }
    if (negativo && total > 0) {
        *centimos = -(int64_t)(total - 1) - 1; /* seguro para INT64_MIN */
    } else {
        *centimos = (int64_t)total;
    }
    return true;
}

/* -------------------------------------------------------------- extenso --- */

#define AO_INT_PERIODO         1000000u              /* escala longa: 10^6 */
#define AO_INT_EXTENSO_LIMITE  1000000000000000000u  /* 10^18, exclusivo */

/* Escreve um número de 1 a 999. */
static inline void ao_int_juntar_centena(ao_int_texto *texto, unsigned valor)
{
    static const char *const unidades[] = {
        "", "um", "dois", "três", "quatro", "cinco", "seis", "sete", "oito", "nove",
        "dez", "onze", "doze", "treze", "catorze", "quinze", "dezasseis",
        "dezassete", "dezoito", "dezanove"
    };
    static const char *const dezenas[] = {
        "", "", "vinte", "trinta", "quarenta", "cinquenta", "sessenta", "setenta",
        "oitenta", "noventa"
    };
    static const char *const centenas[] = {
        "", "cento", "duzentos", "trezentos", "quatrocentos", "quinhentos",
        "seiscentos", "setecentos", "oitocentos", "novecentos"
    };
    unsigned resto = valor % 100;

    if (valor == 100) {
        ao_int_juntar(texto, "cem");
        return;
    }
    ao_int_juntar(texto, centenas[valor / 100]);
    if (valor >= 100 && resto > 0) {
        ao_int_juntar(texto, " e ");
    }
    if (resto < 20) {
        ao_int_juntar(texto, unidades[resto]);
        return;
    }
    ao_int_juntar(texto, dezenas[resto / 10]);
    if (resto % 10 > 0) {
        ao_int_juntar(texto, " e ");
        ao_int_juntar(texto, unidades[resto % 10]);
    }
}

/*
 * Liga um grupo de três algarismos ao texto já escrito. Leva "e" quando é o
 * último grupo e é menor que 100 ou uma centena certa: "mil e cem".
 */
static inline void ao_int_juntar_ligacao(ao_int_texto *texto, size_t inicio,
                                         unsigned grupo, bool e_o_ultimo)
{
    if (texto->usado == inicio) {
        return;
    }
    bool pede_e = e_o_ultimo && (grupo < 100 || grupo % 100 == 0);
    ao_int_juntar(texto, pede_e ? " e " : " ");
}

/* Escreve um período de 1 a 999 999. */
static inline void ao_int_juntar_periodo(ao_int_texto *texto, size_t inicio,
                                         unsigned periodo, bool e_o_ultimo)
{
    unsigned milhares = periodo / 1000;
    unsigned unidades = periodo % 1000;

    if (milhares > 0) {
        ao_int_juntar_ligacao(texto, inicio, milhares, e_o_ultimo && unidades == 0);
        if (milhares > 1) {
            ao_int_juntar_centena(texto, milhares);
            ao_int_juntar_char(texto, ' ');
        }
        ao_int_juntar(texto, "mil");
    }
    if (unidades > 0) {
        ao_int_juntar_ligacao(texto, inicio, unidades, e_o_ultimo);
        ao_int_juntar_centena(texto, unidades);
    }
}

/* Requer valor < AO_INT_EXTENSO_LIMITE. */
static inline void ao_int_juntar_numero(ao_int_texto *texto, uint64_t valor)
{
    static const char *const singular[] = { "", " milhão", " bilião" };
    static const char *const plural[]   = { "", " milhões", " biliões" };
    size_t inicio = texto->usado;
    uint64_t divisor = (uint64_t)AO_INT_PERIODO * AO_INT_PERIODO;

    if (valor == 0) {
        ao_int_juntar(texto, "zero");
        return;
    }
    for (int escala = 2; escala >= 0; escala--, divisor /= AO_INT_PERIODO) {
        unsigned periodo = (unsigned)(valor / divisor % AO_INT_PERIODO);
        if (periodo == 0) {
            continue;
        }
        ao_int_juntar_periodo(texto, inicio, periodo, valor % divisor == 0);
        ao_int_juntar(texto, periodo == 1 ? singular[escala] : plural[escala]);
    }
}

/* 1001 -> "mil e um". Aceita valores abaixo de 10^18. */
static inline bool ao_numero_extenso(uint64_t valor, char *buffer, size_t capacidade)
{
    if (valor >= AO_INT_EXTENSO_LIMITE) {
        return ao_int_falhar(buffer, capacidade);
    }
    ao_int_texto texto = ao_int_texto_novo(buffer, capacidade);
    ao_int_juntar_numero(&texto, valor);
    return ao_int_concluir(&texto);
}

static inline void ao_int_juntar_kwanzas(ao_int_texto *texto, uint64_t kwanzas)
{
    ao_int_juntar_numero(texto, kwanzas);
    if (kwanzas == 1) {
        ao_int_juntar(texto, " kwanza");
        return;
    }
    bool milhoes_certos = kwanzas >= AO_INT_PERIODO && kwanzas % AO_INT_PERIODO == 0;
    ao_int_juntar(texto, milhoes_certos ? " de kwanzas" : " kwanzas");
}

static inline void ao_int_juntar_centimos(ao_int_texto *texto, unsigned centimos)
{
    ao_int_juntar_numero(texto, centimos);
    ao_int_juntar(texto, centimos == 1 ? " cêntimo" : " cêntimos");
}

/* 150050 -> "mil e quinhentos kwanzas e cinquenta cêntimos" */
static inline bool ao_kwanzas_extenso(int64_t centimos, char *buffer, size_t capacidade)
{
    uint64_t total = ao_int_absoluto(centimos);
    uint64_t kwanzas = total / 100;
    unsigned fraccao = (unsigned)(total % 100);
    ao_int_texto texto = ao_int_texto_novo(buffer, capacidade);

    if (centimos < 0) {
        ao_int_juntar(&texto, "menos ");
    }
    if (kwanzas > 0 || fraccao == 0) {
        ao_int_juntar_kwanzas(&texto, kwanzas);
    }
    if (kwanzas > 0 && fraccao > 0) {
        ao_int_juntar(&texto, " e ");
    }
    if (fraccao > 0) {
        ao_int_juntar_centimos(&texto, fraccao);
    }
    return ao_int_concluir(&texto);
}

/* ----------------------------------------------------------- províncias --- */

#define AO_TOTAL_PROVINCIAS 21

/* Devolve o nome da província em ordem alfabética, ou NULL fora do intervalo. */
static inline const char *ao_provincia(size_t indice)
{
    static const char *const provincias[AO_TOTAL_PROVINCIAS] = {
        "Bengo", "Benguela", "Bié", "Cabinda", "Cuando", "Cuanza Norte",
        "Cuanza Sul", "Cubango", "Cunene", "Huambo", "Huíla", "Icolo e Bengo",
        "Luanda", "Lunda Norte", "Lunda Sul", "Malanje", "Moxico",
        "Moxico Leste", "Namibe", "Uíge", "Zaire"
    };
    return indice < AO_TOTAL_PROVINCIAS ? provincias[indice] : NULL;
}

/* Letra base de um acento português em UTF-8 (byte que segue 0xC3), ou 0. */
static inline char ao_int_sem_acento(unsigned char segundo)
{
    /* Maiúsculas (0x80-0x9F) e minúsculas (0xA0-0xBF) diferem em 0x20. */
    switch (segundo | 0x20u) {
    case 0xA0: case 0xA1: case 0xA2: case 0xA3: return 'a';
    case 0xA7:                                  return 'c';
    case 0xA9: case 0xAA:                       return 'e';
    case 0xAD:                                  return 'i';
    case 0xB3: case 0xB4: case 0xB5:            return 'o';
    case 0xBA:                                  return 'u';
    default:                                    return 0;
    }
}

/* Consome uma letra, devolvendo-a em minúscula e sem acento. */
static inline char ao_int_letra_simples(const char **cursor)
{
    const unsigned char *p = (const unsigned char *)*cursor;

    if (p[0] == 0xC3 && p[1] != '\0') {
        char base = ao_int_sem_acento(p[1]);
        if (base != 0) {
            *cursor += 2;
            return base;
        }
    }
    char c = *(*cursor)++;
    return (c >= 'A' && c <= 'Z') ? (char)(c - 'A' + 'a') : c;
}

/* Compara ignorando maiúsculas, acentos e espaços nas pontas. */
static inline bool ao_int_mesmo_nome(const char *entrada, const char *nome)
{
    entrada = ao_int_saltar_espacos(entrada);
    while (*nome != '\0') {
        if (*entrada == '\0'
            || ao_int_letra_simples(&entrada) != ao_int_letra_simples(&nome)) {
            return false;
        }
    }
    return *ao_int_saltar_espacos(entrada) == '\0';
}

/* " uige " -> "Uíge". Devolve o nome oficial, ou NULL se não existir. */
static inline const char *ao_provincia_procurar(const char *nome)
{
    if (nome == NULL) {
        return NULL;
    }
    for (size_t i = 0; i < AO_TOTAL_PROVINCIAS; i++) {
        if (ao_int_mesmo_nome(nome, ao_provincia(i))) {
            return ao_provincia(i);
        }
    }
    return NULL;
}

#endif /* ANGOLA_H */
