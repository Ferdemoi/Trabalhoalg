#include <stdio.h>
#include <string.h>

#define N 40
#define M 4

int main()
{
    char nomes[N][60], categoria[N][40];
    int id[N], entradas[N][M], estoque[N], totalEntradas[N];
    float preco[N];
    int Q = 0, opcao = 0, i, j, posicao, idBusca, completo;
    int qtd, novoID, duplicado, vazio, total;
    int soma, cont, maior, menor, normal, baixo, semEstoque, semHistorico;
    int ranking[N], totalCompletos, pos, aux, limite;
    float valorTotal;

    while (opcao != 8) {
        printf("\n==============================\n");
        printf("        MENU - ESTOQUE\n");
        printf("==============================\n");
        printf("1. Cadastrar produtos\n");
        printf("2. Registrar entradas mensais de um produto\n");
        printf("3. Registrar quantidade atual em estoque\n");
        printf("4. Listar todos os produtos (resumo)\n");
        printf("5. Exibir ficha completa de um produto\n");
        printf("6. Estatisticas do estoque\n");
        printf("7. Ranking (Top 5 produtos com maior estoque)\n");
        printf("8. Sair\n");
        printf("==============================\n");
        printf("Opcao: ");
        opcao = 0;
        scanf("%d", &opcao);
        // joga fora o resto da linha: se digitarem letra o scanf nao le nada,
        // a letra fica no teclado e o programa entra em loop infinito.
        // por isso antes de cada scanf a variavel recebe um valor invalido
        while (getchar() != '\n');

        switch (opcao) {
        case 1:
            if (Q == N) {
                printf("\nLimite de %d produtos atingido!\n", N);
            } else {
                do {
                    printf("\nQuantos produtos deseja cadastrar? (1 a %d): ", N - Q);
                    qtd = 0;
                    scanf("%d", &qtd);
                    while (getchar() != '\n');
                    if (qtd < 1 || qtd > N - Q) {
                        printf("Quantidade invalida!\n");
                    }
                } while (qtd < 1 || qtd > N - Q);

                // o produto novo entra na posicao Q (depois dos que ja existem)
                for (i = 0; i < qtd; i++) {
                    printf("\n--- Cadastro do produto %d de %d ---\n", i + 1, qtd);

                    // validacao do ID
                    do {
                        duplicado = 0;
                        printf("ID (inteiro positivo e unico): ");
                        novoID = 0;
                        scanf("%d", &novoID);
                        while (getchar() != '\n');
                        if (novoID > 0) {
                            for (j = 0; j < Q; j++) {
                                if (id[j] == novoID) {
                                    duplicado = 1;
                                }
                            }
                        }
                        if (novoID <= 0) {
                            printf("O ID deve ser maior que zero.\n");
                        } else if (duplicado == 1) {
                            printf("Esse ID ja esta cadastrado!\n");
                        }
                    } while (novoID <= 0 || duplicado == 1);
                    id[Q] = novoID;

                    // validacao do nome (so com espaco tambem conta como vazio)
                    do {
                        printf("Nome do produto: ");
                        fgets(nomes[Q], 60, stdin);
                        nomes[Q][strlen(nomes[Q]) - 1] = '\0';
                        vazio = 1;
                        for (j = 0; nomes[Q][j] != '\0'; j++) {
                            if (nomes[Q][j] != ' ') {
                                vazio = 0;
                            }
                        }
                        if (vazio == 1) {
                            printf("O nome nao pode ficar vazio!\n");
                        }
                    } while (vazio == 1);

                    // validacao da categoria
                    do {
                        printf("Categoria do produto: ");
                        fgets(categoria[Q], 40, stdin);
                        categoria[Q][strlen(categoria[Q]) - 1] = '\0';
                        vazio = 1;
                        for (j = 0; categoria[Q][j] != '\0'; j++) {
                            if (categoria[Q][j] != ' ') {
                                vazio = 0;
                            }
                        }
                        if (vazio == 1) {
                            printf("A categoria nao pode ficar vazia!\n");
                        }
                    } while (vazio == 1);

                    do {
                        printf("Preco unitario (maior que zero): ");
                        preco[Q] = 0;
                        scanf("%f", &preco[Q]);
                        while (getchar() != '\n');
                        if (preco[Q] <= 0) {
                            printf("O preco deve ser maior que zero.\n");
                        }
                    } while (preco[Q] <= 0);

                    // -1 = mes ainda nao lancado
                    estoque[Q] = 0;
                    for (j = 0; j < M; j++) {
                        entradas[Q][j] = -1;
                    }
                    Q++;
                    printf("Produto cadastrado com sucesso!\n");
                }
            }
            break;

        case 2:
            printf("\nDigite o ID do produto: ");
            idBusca = 0;
            scanf("%d", &idBusca);
            while (getchar() != '\n');
            posicao = -1;
            for (i = 0; i < Q; i++) {
                if (id[i] == idBusca) {
                    posicao = i;
                }
            }
            if (posicao == -1) {
                printf("Produto nao encontrado!\n");
            } else {
                for (j = 0; j < M; j++) {
                    do {
                        printf("Digite a quantidade de entradas do mes %d: ", j + 1);
                        entradas[posicao][j] = -1;
                        scanf("%d", &entradas[posicao][j]);
                        while (getchar() != '\n');
                        if (entradas[posicao][j] < 0 ||
                            entradas[posicao][j] > 10000) {
                            printf("Quantidade invalida! Digite de 0 a 10000.\n");
                        }
                    } while (entradas[posicao][j] < 0 ||
                             entradas[posicao][j] > 10000);
                }
                printf("Entradas registradas com sucesso!\n");
            }
            break;

        case 3:
            printf("\nDigite o ID do produto: ");
            idBusca = 0;
            scanf("%d", &idBusca);
            while (getchar() != '\n');
            posicao = -1;
            for (i = 0; i < Q; i++) {
                if (id[i] == idBusca) {
                    posicao = i;
                }
            }
            if (posicao == -1) {
                printf("Produto nao encontrado!\n");
            } else {
                do {
                    printf("Quantidade atual em estoque: ");
                    estoque[posicao] = -1;
                    scanf("%d", &estoque[posicao]);
                    while (getchar() != '\n');
                    if (estoque[posicao] < 0 || estoque[posicao] > 10000) {
                        printf("Quantidade invalida! Digite de 0 a 10000.\n");
                    }
                } while (estoque[posicao] < 0 || estoque[posicao] > 10000);
                printf("Estoque atualizado!\n");
            }
            break;

        case 4:
            if (Q == 0) {
                printf("\nNenhum produto cadastrado!\n");
            } else {
                printf("\n");
                for (i = 0; i < Q; i++) {
                    completo = 1;
                    totalEntradas[i] = 0;
                    for (j = 0; j < M; j++) {
                        if (entradas[i][j] == -1) {
                            completo = 0;
                        } else {
                            totalEntradas[i] = totalEntradas[i] + entradas[i][j];
                        }
                    }

                    printf("ID: %d | %s | %s | R$ %.2f | Estoque: %d | ",
                           id[i], nomes[i], categoria[i], preco[i], estoque[i]);

                    if (completo == 0) {
                        printf("Entradas: INCOMPLETO | SEM HISTORICO\n");
                    } else {
                        printf("Entradas: %d | ", totalEntradas[i]);
                        if (estoque[i] >= 10) {
                            printf("Estoque Normal\n");
                        } else if (estoque[i] > 0) {
                            printf("Estoque Baixo\n");
                        } else {
                            printf("Sem Estoque\n");
                        }
                    }
                }
            }
            break;

        case 5:
            printf("\nDigite o ID do produto: ");
            idBusca = 0;
            scanf("%d", &idBusca);
            while (getchar() != '\n');
            posicao = -1;
            for (i = 0; i < Q; i++) {
                if (id[i] == idBusca) {
                    posicao = i;
                }
            }
            if (posicao == -1) {
                printf("Produto nao encontrado!\n");
            } else {
                printf("\n========== FICHA DO PRODUTO ==========\n");
                printf("ID: %d\n", id[posicao]);
                printf("Nome: %s\n", nomes[posicao]);
                printf("Categoria: %s\n", categoria[posicao]);
                printf("Preco unitario: R$ %.2f\n", preco[posicao]);

                total = 0;
                completo = 1;
                printf("\nEntradas mensais:\n");
                for (j = 0; j < M; j++) {
                    if (entradas[posicao][j] == -1) {
                        printf("Mes %d: Nao lancado\n", j + 1);
                        completo = 0;
                    } else {
                        printf("Mes %d: %d unidade(s)\n", j + 1, entradas[posicao][j]);
                        total += entradas[posicao][j];
                    }
                }

                if (completo == 1) {
                    printf("Total de entradas no periodo: %d\n", total);
                } else {
                    printf("Total de entradas no periodo: INCOMPLETO\n");
                }
                if (completo == 0) {
                    printf("Situacao: SEM HISTORICO (%d unidades em estoque)\n", estoque[posicao]);
                } else if (estoque[posicao] >= 10) {
                    printf("Situacao: Estoque Normal (%d unidades em estoque)\n", estoque[posicao]);
                } else if (estoque[posicao] > 0) {
                    printf("Situacao: Estoque Baixo (%d unidades em estoque)\n", estoque[posicao]);
                } else {
                    printf("Situacao: Sem Estoque (0 unidades em estoque)\n");
                }
                printf("======================================\n");
            }
            break;

        case 6:
            if (Q == 0) {
                printf("\nNenhum produto cadastrado!\n");
            } else {
                soma = 0;
                cont = 0;
                maior = 0;
                menor = 0;
                valorTotal = 0;
                normal = 0;
                baixo = 0;
                semEstoque = 0;
                semHistorico = 0;

                for (i = 0; i < Q; i++) {
                    completo = 1;
                    for (j = 0; j < M; j++) {
                        if (entradas[i][j] == -1) {
                            completo = 0;
                        }
                    }

                    // maior e menor guardam a posicao do produto
                    if (estoque[i] > estoque[maior]) {
                        maior = i;
                    }
                    if (estoque[i] < estoque[menor]) {
                        menor = i;
                    }
                    valorTotal = valorTotal + estoque[i] * preco[i];

                    if (completo == 0) {
                        semHistorico++;
                    } else {
                        soma = soma + estoque[i];
                        cont++;
                        if (estoque[i] >= 10) {
                            normal++;
                        } else if (estoque[i] > 0) {
                            baixo++;
                        } else {
                            semEstoque++;
                        }
                    }
                }

                printf("\n");
                if (cont > 0) {
                    printf("Media de estoque: %.2f\n", (float) soma / cont);
                } else {
                    printf("Media de estoque: nenhum produto com historico completo\n");
                }
                printf("Maior estoque: %d - %s (%d)\n", id[maior], nomes[maior], estoque[maior]);
                printf("Menor estoque: %d - %s (%d)\n", id[menor], nomes[menor], estoque[menor]);
                printf("Valor total do estoque: R$ %.2f\n", valorTotal);
                printf("Estoque Normal: %.1f%%\n", normal * 100.0 / Q);
                printf("Estoque Baixo: %.1f%%\n", baixo * 100.0 / Q);
                printf("Sem Estoque: %.1f%%\n", semEstoque * 100.0 / Q);
                printf("Sem historico: %d produto(s)\n", semHistorico);
            }
            break;

        case 7:
            // guarda em ranking[] a posicao dos produtos com historico completo
            totalCompletos = 0;
            for (i = 0; i < Q; i++) {
                completo = 1;
                for (j = 0; j < M; j++) {
                    if (entradas[i][j] == -1) {
                        completo = 0;
                    }
                }
                if (completo == 1) {
                    ranking[totalCompletos] = i;
                    totalCompletos++;
                }
            }

            // selection sort, do maior estoque pro menor
            for (i = 0; i < totalCompletos - 1; i++) {
                pos = i;
                for (j = i + 1; j < totalCompletos; j++) {
                    if (estoque[ranking[j]] > estoque[ranking[pos]]) {
                        pos = j;
                    }
                }
                aux = ranking[i];
                ranking[i] = ranking[pos];
                ranking[pos] = aux;
            }

            printf("\n========== RANKING - TOP 5 ==========\n");
            if (totalCompletos == 0) {
                printf("Nenhum produto possui historico completo.\n");
            } else {
                limite = totalCompletos;
                if (limite > 5) {
                    limite = 5;
                }
                for (i = 0; i < limite; i++) {
                    posicao = ranking[i];
                    printf("%d lugar - ID: %d | Nome: %s | Estoque: %d\n",
                           i + 1, id[posicao], nomes[posicao], estoque[posicao]);
                }
            }
            printf("=====================================\n");
            break;

        case 8:
            printf("\nPrograma encerrado!\n");
            opcao = 8;
            break;

        default:
            printf("Opcao invalida!\n");
        }
    }
    return 0;
}
