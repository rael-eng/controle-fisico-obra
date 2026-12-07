/*
 * PROGRAMA : Controle Fisico de Obra
 * Disciplina: Bases de Programacao - Engenharia de Computacao - UVA
 * Integrante: Israel Ulrichsen Monteiro
 * Matricula: 1260214369
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <ctype.h>
#include <math.h>

#define TOTAL_ATIVIDADES 18
#define PONTUACAO_TOTAL 250.0f
#define TOTAL_DIAS_PREV 22
#define TOLERANCIA_PP 0.05f

float pesoAtividade[TOTAL_ATIVIDADES] = {
    10.0f, 12.0f, 5.0f, 3.0f,
    10.0f, 33.0f, 10.0f, 5.0f,
    12.5f, 20.0f, 35.0f, 15.0f, 8.0f,
    12.5f, 12.5f, 20.0f, 20.0f, 6.5f
};

float percentualRealizado[TOTAL_ATIVIDADES] = {0.0f};

int diaPrevisto[TOTAL_DIAS_PREV] = {
    1, 2, 3, 4, 7, 8, 9, 10, 11, 14, 15,
    16, 17, 21, 22, 23, 24, 25, 28, 31, 32, 35
};

float pontosPrevistos[TOTAL_DIAS_PREV] = {
    8.5f, 19.9f, 27.0f, 36.0f, 56.5f, 83.0f,
    90.5f, 94.5f, 100.5f, 113.875f, 130.0f,
    149.25f, 166.0f, 183.0f, 199.125f,
    211.25f, 225.75f, 234.625f, 243.5f,
    246.1f, 248.375f, 250.0f
};

void limparBuffer(void);
int lerInteiroFaixa(int minimo, int maximo);
float lerRealFaixa(float minimo, float maximo);
char lerSimNao(void);
void exibirMenu(void);
void exibirNomeAtividade(int indice);
int disciplinaDaAtividade(int indice);
void registrarUmaAtividade(void);
void registrarTodasAtividades(void);
void listarAtividades(void);
float calcularAFG(void);
int diaDoCronograma(int dia, int mes);
float pontosPrevistosNoDia(int diaCronograma);
void compararComPrevisto(void);
void exibirAFGRealizado(void);
void estatisticas(void);
void resumoPorDisciplina(void);
void calculadoraDePontos(void);
void carregarDemonstracao(void);

void limparBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int lerInteiroFaixa(int minimo, int maximo)
{
    char linha[100];
    char *fim;
    long valor;

    while (1) {
        printf("Valor inteiro (%d a %d): ", minimo, maximo);

        if (scanf("%99s", linha) != 1) {
            printf("\nFim da entrada. Encerrando.\n");
            exit(0);
        }
        limparBuffer();

        errno = 0;
        valor = strtol(linha, &fim, 10);

        if (fim != linha && *fim == '\0' && errno != ERANGE &&
            valor >= minimo && valor <= maximo) {
            return (int)valor;
        }

        printf("Entrada invalida! Digite um inteiro de %d a %d.\n",
               minimo, maximo);
    }
}

float lerRealFaixa(float minimo, float maximo)
{
    char linha[100];
    char *fim;
    float valor;

    while (1) {
        printf("Valor (%.1f a %.1f): ", minimo, maximo);

        if (scanf("%99s", linha) != 1) {
            printf("\nFim da entrada. Encerrando.\n");
            exit(0);
        }
        limparBuffer();

        errno = 0;
        valor = strtof(linha, &fim);

        if (fim != linha && *fim == '\0' && errno != ERANGE &&
            isfinite(valor) && valor >= minimo && valor <= maximo) {
            return valor;
        }

        printf("Entrada invalida! Digite um numero de %.1f a %.1f.\n",
               minimo, maximo);
    }
}

char lerSimNao(void)
{
    char resposta;

    while (1) {
        printf("Deseja continuar? (S/N): ");

        if (scanf(" %c", &resposta) != 1) {
            printf("\nFim da entrada. Encerrando.\n");
            exit(0);
        }
        limparBuffer();

        resposta = (char)toupper((unsigned char)resposta);
        if (resposta == 'S' || resposta == 'N') {
            return resposta;
        }

        printf("Resposta invalida! Digite S ou N.\n");
    }
}

void exibirMenu(void)
{
    printf("\n---------------- MENU ----------------\n");
    printf(" 1 - Registrar avanco de UMA atividade\n");
    printf(" 2 - Registrar avanco de TODAS as atividades\n");
    printf(" 3 - Listar atividades e avanco\n");
    printf(" 4 - Calcular AFG realizado\n");
    printf(" 5 - Comparar realizado x previsto (por data)\n");
    printf(" 6 - Estatisticas das atividades\n");
    printf(" 7 - Resumo por disciplina\n");
    printf(" 8 - Calculadora de pontos pelos criterios\n");
    printf(" 9 - Carregar dados de demonstracao (18/11)\n");
    printf(" 0 - Sair\n");
    printf("--------------------------------------\n");
}

void exibirNomeAtividade(int indice)
{
    switch (indice) {
        case 0:  printf("SP-01 Supressao vegetal"); break;
        case 1:  printf("SP-02 Limpeza dos dispositivos"); break;
        case 2:  printf("DM-01 Demolicao"); break;
        case 3:  printf("VQ-01 Verificacao de qualidade 1"); break;
        case 4:  printf("LP-01 Verificacao de cotas"); break;
        case 5:  printf("LP-02 Estaqueamento linear"); break;
        case 6:  printf("LP-03 Estaqueamento escadas"); break;
        case 7:  printf("VQ-02 Verificacao de qualidade 2"); break;
        case 8:  printf("DR-01 Escavacao e compactacao"); break;
        case 9:  printf("DR-02 Montagem de formas (drenag.)"); break;
        case 10: printf("DR-03 Concretagem (drenagem)"); break;
        case 11: printf("DR-04 Adicional de implantacao"); break;
        case 12: printf("VQ-03 Verificacao de qualidade 3"); break;
        case 13: printf("ES-01 Escavacao dos lances"); break;
        case 14: printf("ES-02 Formas das escadas"); break;
        case 15: printf("ES-03 Armadura das escadas"); break;
        case 16: printf("ES-04 Concretagem das escadas"); break;
        case 17: printf("VQ-04 Verificacao final"); break;
        default: printf("Atividade desconhecida"); break;
    }
}

int disciplinaDaAtividade(int indice)
{
    if (indice <= 3) return 1;
    else if (indice <= 7) return 2;
    else if (indice <= 12) return 3;
    else return 4;
}

void registrarUmaAtividade(void)
{
    int numero;
    float novoPercentual;

    printf("\nQual atividade? (1 a %d):\n", TOTAL_ATIVIDADES);
    numero = lerInteiroFaixa(1, TOTAL_ATIVIDADES);

    printf("Atividade: ");
    exibirNomeAtividade(numero - 1);
    printf("\nAvanco acumulado atual: %.1f%%\n",
           percentualRealizado[numero - 1]);

    printf("Informe o NOVO percentual acumulado (nao pode diminuir).\n");
    novoPercentual = lerRealFaixa(percentualRealizado[numero - 1], 100.0f);
    percentualRealizado[numero - 1] = novoPercentual;

    printf("Registrado: %.1f%%\n", novoPercentual);
}

void registrarTodasAtividades(void)
{
    int i;

    printf("\nSera feita a leitura de %d atividades, uma a uma.\n",
           TOTAL_ATIVIDADES);

    if (lerSimNao() == 'N') {
        printf("Operacao cancelada.\n");
        return;
    }

    for (i = 0; i < TOTAL_ATIVIDADES; i++) {
        printf("\n[%d/%d] ", i + 1, TOTAL_ATIVIDADES);
        exibirNomeAtividade(i);
        printf(" (atual %.1f%%)\n", percentualRealizado[i]);
        percentualRealizado[i] =
            lerRealFaixa(percentualRealizado[i], 100.0f);
    }

    printf("\nTodas as atividades foram registradas.\n");
}

void listarAtividades(void)
{
    int i;

    printf("\n%-3s %6s %8s %8s  %s\n",
           "N", "Peso", "Avanco", "Pontos", "Atividade");

    for (i = 0; i < TOTAL_ATIVIDADES; i++) {
        printf("%-3d %6.1f %7.1f%% %8.2f  ",
               i + 1,
               pesoAtividade[i],
               percentualRealizado[i],
               pesoAtividade[i] * percentualRealizado[i] / 100.0f);
        exibirNomeAtividade(i);
        printf("\n");
    }
}

float calcularAFG(void)
{
    int i;
    float pontos = 0.0f;

    for (i = 0; i < TOTAL_ATIVIDADES; i++) {
        pontos += pesoAtividade[i] * percentualRealizado[i] / 100.0f;
    }

    return pontos;
}

int diaDoCronograma(int dia, int mes)
{
    if (mes == 11) return dia - 2;
    return dia + 28;
}

float pontosPrevistosNoDia(int diaCronograma)
{
    int i = 0;
    float pontos = 0.0f;

    while (i < TOTAL_DIAS_PREV && diaPrevisto[i] <= diaCronograma) {
        pontos = pontosPrevistos[i];
        i++;
    }

    return pontos;
}

void compararComPrevisto(void)
{
    int mes, dia, diaCrono;
    float pontosReal, pontosPrev, afgReal, afgPrev, desvio;

    printf("\nData de referencia (03/11/2026 a 07/12/2026).\n");
    mes = lerInteiroFaixa(11, 12);

    if (mes == 11) {
        dia = lerInteiroFaixa(3, 30);
    } else {
        dia = lerInteiroFaixa(1, 7);
    }

    diaCrono = diaDoCronograma(dia, mes);
    pontosPrev = pontosPrevistosNoDia(diaCrono);
    pontosReal = calcularAFG();
    afgPrev = pontosPrev * 100.0f / PONTUACAO_TOTAL;
    afgReal = pontosReal * 100.0f / PONTUACAO_TOTAL;
    desvio = afgReal - afgPrev;

    printf("\nData: %02d/%02d/2026 (dia %d do cronograma)\n",
           dia, mes, diaCrono);
    printf("AFG previsto : %6.2f%% (%.2f pts)\n", afgPrev, pontosPrev);
    printf("AFG realizado: %6.2f%% (%.2f pts)\n", afgReal, pontosReal);
    printf("Desvio       : %+6.2f p.p.\n", desvio);

    if (fabs(desvio) < TOLERANCIA_PP) {
        printf("Situacao: NO PRAZO\n");
    } else if (desvio > 0) {
        printf("Situacao: ADIANTADA em %.2f pontos\n",
               fabs(pontosReal - pontosPrev));
    } else {
        printf("Situacao: ATRASADA em %.2f pontos\n",
               fabs(pontosReal - pontosPrev));
    }
}

void exibirAFGRealizado(void)
{
    float pontos = calcularAFG();

    printf("\nAFG realizado: %.2f%% (%.2f de %.0f pontos)\n",
           pontos * 100.0f / PONTUACAO_TOTAL,
           pontos,
           PONTUACAO_TOTAL);
}

void estatisticas(void)
{
    int i, concluidas = 0, naoIniciadas = 0;
    int indiceMaior = 0, indiceMenor = 0;
    float soma = 0.0f;

    for (i = 0; i < TOTAL_ATIVIDADES; i++) {
        soma += percentualRealizado[i];

        if (percentualRealizado[i] > percentualRealizado[indiceMaior]) {
            indiceMaior = i;
        }
        if (percentualRealizado[i] < percentualRealizado[indiceMenor]) {
            indiceMenor = i;
        }
        if (percentualRealizado[i] >= 100.0f) {
            concluidas++;
        } else if (percentualRealizado[i] <= 0.0f) {
            naoIniciadas++;
        }
    }

    printf("\n--- ESTATISTICAS ---\n");
    printf("Media simples dos percentuais: %.2f%%\n",
           soma / TOTAL_ATIVIDADES);

    printf("Maior avanco: ");
    exibirNomeAtividade(indiceMaior);
    printf(" (%.1f%%)\n", percentualRealizado[indiceMaior]);

    printf("Menor avanco: ");
    exibirNomeAtividade(indiceMenor);
    printf(" (%.1f%%)\n", percentualRealizado[indiceMenor]);

    printf("Concluidas: %d | Nao iniciadas: %d | Em andamento: %d\n",
           concluidas,
           naoIniciadas,
           TOTAL_ATIVIDADES - concluidas - naoIniciadas);
}

void resumoPorDisciplina(void)
{
    int i, disciplina;
    float pontosMaximos[5] = {0};
    float pontosObtidos[5] = {0};

    for (i = 0; i < TOTAL_ATIVIDADES; i++) {
        disciplina = disciplinaDaAtividade(i);
        pontosMaximos[disciplina] += pesoAtividade[i];
        pontosObtidos[disciplina] +=
            pesoAtividade[i] * percentualRealizado[i] / 100.0f;
    }

    printf("\n--- RESUMO POR DISCIPLINA ---\n");

    for (disciplina = 1; disciplina <= 4; disciplina++) {
        switch (disciplina) {
            case 1: printf("01 Supressao e demolicao      : "); break;
            case 2: printf("02 Levantamento topografico   : "); break;
            case 3: printf("03 Dispositivos de drenagem   : "); break;
            case 4: printf("04 Estruturas (escadas)       : "); break;
        }

        printf("%6.2f / %6.2f pts (%5.1f%%)\n",
               pontosObtidos[disciplina],
               pontosMaximos[disciplina],
               pontosObtidos[disciplina] * 100.0f /
               pontosMaximos[disciplina]);
    }
}

void calculadoraDePontos(void)
{
    int tipo;
    float quantidade, pontos;

    printf("\n1-Supressao (m2)  2-Demolicao (m)\n");
    printf("3-Estaqueamento linear (m)  4-Estaqueamento de escadas (lances)\n");
    tipo = lerInteiroFaixa(1, 4);

    printf("Informe a quantidade (positiva):\n");

    if (tipo == 4) {
        quantidade = (float)lerInteiroFaixa(1, 100000);
    } else {
        quantidade = lerRealFaixa(0.1f, 100000.0f);
    }

    switch (tipo) {
        case 1:
            pontos = fmin(quantidade / 90.0f, 10.0f);
            break;
        case 2:
            pontos = fmin(quantidade / 50.0f, 5.0f);
            break;
        case 3:
            pontos = ceil(quantidade / 40.0f);
            break;
        default:
            pontos = floor(quantidade) * 2.0f;
            break;
    }

    printf("Pontuacao correspondente: %.2f pontos\n", pontos);
}

void carregarDemonstracao(void)
{
    int i;
    float demo[TOTAL_ATIVIDADES] = {
        100, 100, 100, 100,
        100, 100, 100, 100,
        100, 85, 70, 80,
        0, 55, 0, 0, 0, 0
    };

    for (i = 0; i < TOTAL_ATIVIDADES; i++) {
        percentualRealizado[i] = demo[i];
    }

    printf("\nDados de demonstracao carregados (avanco ate 18/11/2026).\n");
}

int main(void)
{
    int opcao;

    printf("=== CONTROLE FISICO DE OBRA - 250 PONTOS ===\n");

    do {
        exibirMenu();
        opcao = lerInteiroFaixa(0, 9);

        switch (opcao) {
            case 1: registrarUmaAtividade(); break;
            case 2: registrarTodasAtividades(); break;
            case 3: listarAtividades(); break;
            case 4: exibirAFGRealizado(); break;
            case 5: compararComPrevisto(); break;
            case 6: estatisticas(); break;
            case 7: resumoPorDisciplina(); break;
            case 8: calculadoraDePontos(); break;
            case 9: carregarDemonstracao(); break;
            case 0: printf("\nEncerrando o programa. Ate logo!\n"); break;
        }
    } while (opcao != 0);

    return 0;
}
