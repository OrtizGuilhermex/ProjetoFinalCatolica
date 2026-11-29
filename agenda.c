#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct{
    char nome[50];
    char telefone[20];
    char email[50];
    char cidade[30];
}Contato;

void cabecalho(char titulo[]){
    printf("=============================================\n");
    printf("%s\n", titulo);
    printf("=============================================\n");
}

void mostrar(Contato c, int numero){
    printf("Contato %i\n", numero);
    printf("Nome: %s\n", c.nome);
    printf("Telefone: %s\n", c.telefone);
    printf("E-mail: %s\n", c.email);
    printf("Cidade: %s\n", c.cidade);
    printf("---------------------------------------------\n");
}

Contato lerContato(void){
    Contato c;
    printf("Nome: ");
    scanf(" %49[^\n]", c.nome);
    printf("Telefone: ");
    scanf(" %19[^\n]", c.telefone);
    printf("E-mail: ");
    scanf(" %49[^\n]", c.email);
    printf("Cidade: ");
    scanf(" %29[^\n]", c.cidade);
    return c;
}

int achar(Contato agenda[], int total, char nome[]){
    int i;
    for(i = 0; i < total; i++){
        if(strcmp(agenda[i].nome, nome) == 0){
            return i;
        }
    }
    return -1;
}

void menu(int total){
    printf("\n");
    cabecalho("AGENDA DE CONTATOS");
    printf("1 - Incluir contato\n");
    printf("2 - Listar contatos\n");
    printf("3 - Consultar contato pelo nome\n");
    printf("4 - Excluir contato\n");
    printf("5 - Alterar contato\n");
    printf("6 - Ordenar contatos (A a Z)\n");
    printf("7 - Sair\n");
    printf("Contatos cadastrados: %i\n", total);
    printf("Escolha uma opcao: ");
}

int incluir(Contato agenda[], int total){
    cabecalho("INCLUIR CONTATO");
    if(total >= MAX){
        printf("Agenda cheia.\n");
        return total;
    }
    agenda[total] = lerContato();
    printf("Contato incluido.\n");
    return total + 1;
}

void listar(Contato agenda[], int total){
    int i;
    cabecalho("LISTA DE CONTATOS");
    if(total == 0){
        printf("Agenda vazia.\n");
    }
    for(i = 0; i < total; i++){
        mostrar(agenda[i], i + 1);
    }
}

void consultar(Contato agenda[], int total){
    char busca[50];
    int i;
    int achou = 0;
    cabecalho("CONSULTAR CONTATO PELO NOME");
    printf("Digite o nome (ou parte do nome): ");
    scanf(" %49[^\n]", busca);
    for(i = 0; i < total; i++){
        if(strstr(agenda[i].nome, busca) != NULL){
            mostrar(agenda[i], i + 1);
            achou = 1;
        }
    }
    if(achou == 0){
        printf("Contato nao encontrado.\n");
    }
}

int excluir(Contato agenda[], int total){
    char busca[50];
    int pos, i;
    cabecalho("EXCLUIR CONTATO");
    printf("Digite o nome: ");
    scanf(" %49[^\n]", busca);
    pos = achar(agenda, total, busca);
    if(pos == -1){
        printf("Contato nao encontrado.\n");
        return total;
    }
    for(i = pos; i < total - 1; i++){
        agenda[i] = agenda[i + 1];
    }
    printf("Contato excluido.\n");
    return total - 1;
}

void alterar(Contato agenda[], int total){
    char busca[50];
    int pos;
    cabecalho("ALTERAR CONTATO");
    printf("Digite o nome: ");
    scanf(" %49[^\n]", busca);
    pos = achar(agenda, total, busca);
    if(pos == -1){
        printf("Contato nao encontrado.\n");
        return;
    }
    printf("Digite os novos dados:\n");
    agenda[pos] = lerContato();
    printf("Contato alterado.\n");
}

void ordenar(Contato agenda[], int total){
    Contato aux;
    int i, j;
    for(i = 0; i < total - 1; i++){
        for(j = 0; j < total - 1 - i; j++){
            if(strcmp(agenda[j].nome, agenda[j + 1].nome) > 0){
                aux = agenda[j];
                agenda[j] = agenda[j + 1];
                agenda[j + 1] = aux;
            }
        }
    }
}

int main(void){
    Contato agenda[MAX];
    int total = 0;
    int opcao = 0;

    while(opcao != 7){
        menu(total);
        scanf("%i", &opcao);
        switch(opcao){
            case 1:
                total = incluir(agenda, total);
                break;
            case 2:
                listar(agenda, total);
                break;
            case 3:
                consultar(agenda, total);
                break;
            case 4:
                total = excluir(agenda, total);
                break;
            case 5:
                alterar(agenda, total);
                break;
            case 6:
                ordenar(agenda, total);
                listar(agenda, total);
                break;
            case 7:
                break;
            default:
                printf("Opcao invalida.\n");
        }
    }
    return 0;
}