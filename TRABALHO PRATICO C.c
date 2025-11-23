#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <locale.h> 

#define TOTAL_CORREDORES 3
#define TOTAL_PRATELEIRAS 3
#define NOME_ARQUIVO_BANCO "banco_de_dados.bin"

typedef struct {
    int idAtivo;
    char nomeProduto[50];
    float precoUnitario;
} Produto;

Produto almoxarifado[TOTAL_CORREDORES][TOTAL_PRATELEIRAS];

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
void pausarTela() {
    printf("\n>> Pressione ENTER para continuar...");
    limparBuffer();
    getchar();
}
void limparTela() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}
void atualizarBancoDeDados(char modo) {
    FILE *arquivo = fopen(NOME_ARQUIVO_BANCO, (modo == 'r') ? "rb" : "wb");
    
    if (arquivo == NULL) {
    if (modo == 'r') return;
    printf("Erro crítico: Não foi possível acessar o disco.\n");
    return;
    }
if (modo == 'r') {
    fread(almoxarifado, sizeof(almoxarifado), 1, arquivo);
} else {
    fwrite(almoxarifado, sizeof(almoxarifado), 1, arquivo);
    }
    fclose(arquivo);
}
void mostrarMapaDoAlmoxarifado() {
    limparTela();
    printf("========================================\n");
    printf("      MAPA DO ALMOXARIFADO (ESTOQUE)    \n");
    printf("========================================\n");

    for(int i = 0; i < TOTAL_CORREDORES; i++) {
    printf("\n[ CORREDOR %d ]\n", i + 1);
    for(int j = 0; j < TOTAL_PRATELEIRAS; j++) {
    if(almoxarifado[i][j].idAtivo == 1) {
    printf("   Prateleira %d: %-20s | R$ %.2f\n", 
     j + 1, 
    almoxarifado[i][j].nomeProduto, 
    almoxarifado[i][j].precoUnitario);
    } else {
    printf("   Prateleira %d: [ -- VAZIO -- ]\n", j + 1);
     }
       }
printf("----------------------------------------");
    }
    printf("\n");
}
void cadastrarNovoProduto() {
    int corredor, prateleira;
    mostrarMapaDoAlmoxarifado();
    printf("\n--- ONDE VAMOS GUARDAR? ---\n");
    printf("Digite o numero do Corredor (1 a %d): ", TOTAL_CORREDORES);
    scanf("%d", &corredor);
    printf("Digite o numero da Prateleira (1 a %d): ", TOTAL_PRATELEIRAS);
    scanf("%d", &prateleira);
    int indiceC = corredor - 1;
    int indiceP = prateleira - 1;
    if(indiceC < 0 || indiceC >= TOTAL_CORREDORES || indiceP < 0 || indiceP >= TOTAL_PRATELEIRAS) {
        printf("\nLocal inválido.\n");
        pausarTela();
        return;
    }
    if(almoxarifado[indiceC][indiceP].idAtivo == 1) {
        printf("\nJá existe um produto aí.\n");
        pausarTela();
        return;
    }
    almoxarifado[indiceC][indiceP].idAtivo = 1;
    printf("\nNome do produto: ");
    limparBuffer();
    scanf("%[^\n]", almoxarifado[indiceC][indiceP].nomeProduto);
    printf("Preço unitário: R$ ");
    scanf("%f", &almoxarifado[indiceC][indiceP].precoUnitario);
    atualizarBancoDeDados('w');
    printf("\nProduto cadastrado.\n");
    pausarTela();
}
void removerProduto() {
    int corredor, prateleira;
    mostrarMapaDoAlmoxarifado();
    printf("\n--- QUAL ITEM REMOVER? ---\n");
    printf("Digite o numero do Corredor (1 a %d): ", TOTAL_CORREDORES);
    scanf("%d", &corredor);
    printf("Digite o numero da Prateleira (1 a %d): ", TOTAL_PRATELEIRAS);
    scanf("%d", &prateleira);
    int indiceC = corredor - 1;
    int indiceP = prateleira - 1;
    if(indiceC < 0 || indiceC >= TOTAL_CORREDORES || indiceP < 0 || indiceP >= TOTAL_PRATELEIRAS) {
    printf("\n[X] Ops! Local inválido ou inexistente.\n");
    pausarTela();
    return;
    }
    if(almoxarifado[indiceC][indiceP].idAtivo == 1) {
    almoxarifado[indiceC][indiceP].idAtivo = 0;
    strcpy(almoxarifado[indiceC][indiceP].nomeProduto, "");
    almoxarifado[indiceC][indiceP].precoUnitario = 0.0; 
    atualizarBancoDeDados('w'); 
    printf("\n[!] Sucesso! O item em C%d-P%d foi removido e o local está livre.\n", corredor, prateleira);
    } else {
    printf("\n[i] Este local já estava VAZIO. Nenhuma ação necessária.\n");
    }
    pausarTela();
}
void buscarProduto() {
    char termoBuscado[50];
    char nomeTemp[50];
    char termoTemp[50];
    int encontrou = 0;
    limparTela();
    printf("=== BUSCA DE PRODUTOS ===\n");
    printf("Digite o nome: ");
    limparBuffer();
    scanf("%[^\n]", termoBuscado);
    strcpy(termoTemp, termoBuscado);
    for(int i = 0; termoTemp[i]; i++) termoTemp[i] = tolower(termoTemp[i]);
    printf("\nResultados:\n");
    for(int i = 0; i < TOTAL_CORREDORES; i++) {
    for(int j = 0; j < TOTAL_PRATELEIRAS; j++) {

   if(almoxarifado[i][j].idAtivo == 1) {
    strcpy(nomeTemp, almoxarifado[i][j].nomeProduto);
    for(int k = 0; nomeTemp[k]; k++) nomeTemp[k] = tolower(nomeTemp[k]);

    if(strstr(nomeTemp, termoTemp) != NULL) {
    printf("-> %s (R$ %.2f) | Corredor %d, Prateleira %d\n",
    almoxarifado[i][j].nomeProduto,
    almoxarifado[i][j].precoUnitario,
    i + 1, j + 1);
    encontrou = 1;
    }
    }
    }
    }
if(!encontrou) {
    printf("Nenhum produto encontrado.\n");
    }
    pausarTela();
}
int main() {
    setlocale(LC_ALL, "Portuguese"); 
    memset(almoxarifado, 0, sizeof(almoxarifado));
    atualizarBancoDeDados('r');
    int opcao = 0;
    do {
    limparTela();
    printf("=== SISTEMA DE GESTAO DE ALMOXARIFADO ===\n");
    printf("1. Ver Mapa do Estoque\n");
    printf("2. Cadastrar Produto\n");
    printf("3. Buscar Produto\n");
    printf("4. Remover Produto\n"); 
    printf("5. Sair\n");               
    printf("-----------------------------------------\n");
    printf("Escolha: ");
    scanf("%d", &opcao);
switch(opcao) {
case 1:
    mostrarMapaDoAlmoxarifado();
    pausarTela();
break;
case 2:
    cadastrarNovoProduto();
break;
case 3:
    buscarProduto();
break;
case 4: 
    removerProduto();
break;
case 5:
    printf("\nSaindo...\n");
break;
default:
   printf("\nOpção inválida.\n");
   pausarTela();
        }
    } while (opcao != 5); 
    return 0;
}