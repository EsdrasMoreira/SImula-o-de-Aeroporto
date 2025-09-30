#include <stdio.h>
#include <stdlib.h>
#include <string.h>


struct aviao {
    int numero_voo;
    char modelo[50];
    char nome[50];
    int passageiros;
    struct aviao *prox;
};

typedef struct {
    struct aviao *ini, *fim;
} FILA;

void criar (FILA *fi){
    fi->ini = fi->fim = NULL;
}

void limpar_buffer (){
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void retirar_linha (char *str){
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n'){
        str[len - 1] = '\0';
    }

}

void adicionar_aviao (FILA *fi){
    struct aviao *novo = malloc(sizeof(struct aviao));
    printf("Numero do voo: ");
    scanf("%d", &novo->numero_voo);
    limpar_buffer();

    printf("Modelo da Aeronave: ");
    fgets(novo->modelo, sizeof(novo->modelo), stdin);
    retirar_linha(novo->modelo);

    printf ("Nome do piloto: ");
    fgets(novo->nome, sizeof(novo->nome), stdin);
    retirar_linha(novo->nome);

    printf("Numero de passageiros: ");
    scanf("%d", &novo->passageiros);
    limpar_buffer();

    novo->prox = NULL;

    if (!fi->ini){
        fi->ini = fi->fim = novo;
    }
    else{
        fi->fim->prox = novo;
        fi->fim = novo;
    }
    printf("\nAeronave adicionada a fila de espera.\n");
}

void quantidade (FILA *fi){
    struct aviao *aux = fi->ini;
    int contador = 0;

    while (aux){
        contador++;
        aux = aux->prox;
    }
    if (contador == 0){
        printf("\nNenhuma Aeronave em espera\n");
    } else if (contador == 1){
        printf ("\n%d Aeronave em espera\n", contador);
    }
    else {
        printf ("\n%d Aeronaves em espera\n", contador);    
    }
}

void autorizar (FILA *fi){
    if (fi->ini){
        struct aviao *temp = fi->ini;
        printf("\nAutorizando decolagem...\n");
        if (fi->ini == fi->fim){
            fi->ini = fi->fim = NULL;
        }
        else{
            fi->ini = fi->ini->prox;
        }
        free(temp);
        return;
    }
    printf ("\nNenhuma Aeronave em espera\n");
    return;
}

void listar (FILA *fi){
    if (!fi->ini){
        printf ("\nFila vazia.\n");
        return;
    }
    else{
        struct aviao *aux = fi->ini;
        printf("\nLista de Aeronaves na fila:\n");
        while (aux){
            printf("Voo: %d | Piloto: %s\n", aux->numero_voo, aux->nome);
            aux = aux->prox;
        }
    }
}

void info_primeiro (FILA *fi){
    if (!fi->ini) {
        printf("\nNenhuma Aeronave na fila.\n");
        return;
    }
    printf ("\nPrimeira Aeronave na espera:\n");
    printf ("Voo: %d\nModelo: %s\nPiloto: %s\nNumero de passageiros: %d\n",fi->ini->numero_voo, fi->ini->modelo, fi->ini->nome, fi->ini->passageiros);
}

void esvaziar (FILA *fi){
    struct aviao *aux = fi->ini, *ant = NULL;
    while (aux){
        ant = aux;
        aux = aux->prox;
        free(ant);        
    }
    fi->ini = fi->fim = NULL;
}

void menu (FILA *fi){
    int opcao;
    while (1){
        printf("\nMenu de Controle da Pista de Decolagem\n");
        printf("1 - Adicionar Aeronave a fila\n");
        printf("2 - Exibir quantidade de Aeronaves em espera\n");
        printf("3 - Autorizar decolagem\n");
        printf("4 - Listar todas as Aeronaves\n");
        printf("5 - Mostrar informacoes da primeira Aeronave\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        limpar_buffer();
        
        switch (opcao){
            case 1:
                system("cls");
                adicionar_aviao(fi);
                break;
            case 2:
                system("cls");
                quantidade(fi);
                break;
            case 3:
                system("cls");
                autorizar(fi);
                break;
            case 4:
                system("cls");
                listar(fi);
                break;
            case 5:
                system("cls");
                info_primeiro(fi);
                break;
            case 0:
                system("cls");
                printf("\nFechando o sistema...\n");
                esvaziar (fi);
                return;
            default:
                printf("\nOpcao invalida. Tente novamente!\n");
        }
    }
}

int main(){
    FILA fila;
    criar(&fila);
    menu(&fila);
    return 0;
}