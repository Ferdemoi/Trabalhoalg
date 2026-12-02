#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    int menu = 0, ID[40], entradas[40][4], estoque[40];
    float preco[40];
    char nomes[40][60], categoria[40][40];

    int quantidade = 0, q = 0;
    int i, j, caractere;
    int novoID, buscaID, duplicado, indice;
    int vazio, completo, total, totalCompletos;
    int ranking[40], pos, aux, limite;

    while (menu != 8)
    {
        printf("======================\n");
        printf("      MENU ESTOQUE    \n");
        printf("======================\n");
        printf("1-Cadastrar estoque\n");
        printf("2-Registrar entradas mensais de um produto\n");
        printf("3-Registrar quantidade atual do produto\n");
        printf("4-Listar todos os produtos (resumo)\n");
        printf("5-Exibir ficha completa de um produto\n");
        printf("6-Estatisticas do estoque\n");
        printf("7-Ranking (Top 5 produtos com maior estoque)\n");
        printf("8-Sair\n");
        printf("Escolha: ");

        // LEITURA DO MENU (O que estava faltando)
        menu = 0;
        if (scanf("%d", &menu) != 1)
        {
            printf("Digite uma opcao numerica.\n");
            menu = 0;
        }

        // LIMPEZA DO BUFFER (O que você tinha apagado e é essencial)
        while ((caractere = getchar()) != '\n' && caractere != EOF) {}

        switch (menu)
        {
        case 1: // OPCAO 1 - CADASTRAR PRODUTOS
            if (quantidade == 40)
            {
                printf("Limite de 40 produtos atingido!\n");
            }
            else
            {
                do
                {
                    printf("Quantos produtos deseja cadastrar? (1 a %d): ", 40 - quantidade);

                    // Tirei o espaco do scanf
                    if (scanf("%d", &q) != 1)
                    {
                        q = 0;
                        printf("Digite um numero inteiro.\n");
                    }

                    while ((caractere = getchar()) != '\n' && caractere != EOF) {}

                    if (q < 1 || q > 40 - quantidade)
                    {
                        printf("Quantidade invalida!\n");
                    }

                } while (q < 1 || q > 40 - quantidade);

                for (i = 0; i < q; i++)
                {
                    printf("\n--- Cadastro do produto %d de %d ---\n", i + 1, q);

                    // Validacao do ID
                    do
                    {
                        duplicado = 0;
                        novoID = 0;

                        printf("ID (inteiro positivo e unico): ");

                        if (scanf("%d", &novoID) != 1)
                        {
                            novoID = 0;
                            printf("ID invalido!\n");
                        }

                        while ((caractere = getchar()) != '\n' && caractere != EOF) {}

                        if (novoID > 0)
                        {
                            for (j = 0; j < quantidade; j++)
                            {
                                if (ID[j] == novoID)
                                {
                                    duplicado = 1;
                                }
                            }
                        }

                        if (novoID <= 0)
                        {
                            printf("O ID deve ser maior que zero.\n");
                        }
                        else if (duplicado == 1)
                        {
                            printf("Esse ID ja esta cadastrado!\n");
                        }

                    } while (novoID <= 0 || duplicado == 1);

                    ID[quantidade] = novoID;

                    // Validacao do nome
                    do
                    {
                        printf("Nome do produto: ");

                        if (fgets(nomes[quantidade], sizeof(nomes[quantidade]), stdin) == NULL)
                        {
                            nomes[quantidade][0] = '\0';
                        }
                        else
                        {
                            if (strchr(nomes[quantidade], '\n') != NULL)
                            {
                                // CORRIGIDO: Removida a virgula que dava erro de sintaxe
                                nomes[quantidade][strcspn(nomes[quantidade], "\n")] = '\0';
                            }
                            else
                            {
                                while ((caractere = getchar()) != '\n' && caractere != EOF) {}
                            }
                        }

                        vazio = 1;

                        for (j = 0; nomes[quantidade][j] != '\0'; j++)
                        {
                            if (nomes[quantidade][j] != ' ' && nomes[quantidade][j] != '\t' && nomes[quantidade][j] != '\r')
                            {
                                vazio = 0;
                            }
                        }

                        if (vazio == 1)
                        {
                            printf("O nome nao pode ficar vazio!\n");
                        }

                    } while (vazio == 1);

                    // Validacao da categoria
                    do
                    {
                        printf("Categoria do produto: ");

                        if (fgets(categoria[quantidade], sizeof(categoria[quantidade]), stdin) == NULL)
                        {
                            categoria[quantidade][0] = '\0';
                        }
                        else
                        {
                            if (strchr(categoria[quantidade], '\n') != NULL)
                            {
                                categoria[quantidade][strcspn(categoria[quantidade], "\n")] = '\0';
                            }
                            else
                            {
                                while ((caractere = getchar()) != '\n' && caractere != EOF) {}
                            }
                        }

                        vazio = 1;

                        for (j = 0; categoria[quantidade][j] != '\0'; j++)
                        {
                            if (categoria[quantidade][j] != ' ' && categoria[quantidade][j] != '\t' && categoria[quantidade][j] != '\r')
                            {
                                vazio = 0;
                            }
                        }

                        if (vazio == 1)
                        {
                            printf("A categoria nao pode ficar vazia!\n");
                        }

                    } while (vazio == 1);


                    do
                    {
                        preco[quantidade] = 0;
                        printf("Preco unitario (maior que zero): ");
                        if (scanf("%f", &preco[quantidade]) != 1)
                        {
                            preco[quantidade] = 0;
                            printf("Preco invalido!\n");
                        }
                        while ((caractere = getchar()) != '\n' && caractere != EOF) {}
                        if (!(preco[quantidade] > 0))
                        {
                            printf("O preco deve ser maior que zero.\n");
                        }
                    } while (!(preco[quantidade] > 0));
                    estoque[quantidade] = 0;
                    for (j = 0; j < 4; j++)
                    {
                        entradas[quantidade][j] = -1;
                    }
                    quantidade++;
                    printf("Produto cadastrado com sucesso!\n");
                }
            }
            break;

        case 5:
            printf("Digite o ID do produto: ");
            buscaID = 0;
            if (scanf("%d", &buscaID) != 1)
            {
                buscaID = 0;
                printf("ID invalido!\n");
            }

            while ((caractere = getchar()) != '\n' && caractere != EOF) {}

            indice = -1;

            for (i = 0; i < quantidade; i++)
            {
                if (ID[i] == buscaID)
                    indice = i;

            }

            if (indice == -1)
                printf("Produto nao encontrado!\n");
            else
            {
                printf("\n========== FICHA DO PRODUTO ==========\n");

                printf("ID: %d\n", ID[indice]);
                printf("Nome: %s\n", nomes[indice]);
                printf("Categoria: %s\n", categoria[indice]);
                printf("Preco unitario: R$ %.2f\n", preco[indice]);

                total = 0;
                completo = 1;

                printf("\nEntradas mensais:\n");

                for (j = 0; j < 4; j++)
                {
                    if (entradas[indice][j] == -1)
                    {
                        printf("Mes %d: Nao lancado\n", j + 1);
                        completo = 0;
                    }
                    else
                    {
                        printf("Mes %d: %d unidade(s)\n", j + 1, entradas[indice][j]);
                        total += entradas[indice][j];
                    }
                }

                if (completo == 1)
                    printf("Total de entradas no periodo: %d\n", total);
                else
                    printf("Total de entradas no periodo: INCOMPLETO\n");
                if (completo == 0)
                    printf("Situacao: SEM HISTORICO (%d unidades em estoque)\n", estoque[indice]);
                else if (estoque[indice] >= 10)
                    printf("Situacao: ESTOQUE NORMAL (%d unidades em estoque)\n", estoque[indice]);
                else if (estoque[indice] > 0)
                    printf("Situacao: ESTOQUE BAIXO (%d unidades em estoque)\n", estoque[indice]);
                else
                    printf("Situacao: SEM ESTOQUE (0 unidades em estoque)\n");
                printf("======================================\n");
            }
            break;
        case 7:
            totalCompletos = 0;

            for (i = 0; i < quantidade; i++)
            {
                completo = 1;

                for (j = 0; j < 4; j++)
                {
                    if (entradas[i][j] == -1)
                    {
                        completo = 0;
                    }
                }
                if (completo == 1)
                {
                    ranking[totalCompletos] = i;
                    totalCompletos++;
                }
            }
            for (i = 0; i < totalCompletos - 1; i++)
            {
                pos = i;

                for (j = i + 1; j < totalCompletos; j++)
                {
                    if (estoque[ranking[j]] > estoque[ranking[pos]])
                    {
                        pos = j;
                    }
                }
                aux = ranking[i];
                ranking[i] = ranking[pos];
                ranking[pos] = aux;
            }
            printf("\n========== RANKING - TOP 5 ==========\n");
            if (totalCompletos == 0)
            {
                printf("Nenhum produto possui historico completo.\n");
            }
            else
            {
                limite = totalCompletos;

                if (limite > 5)
                {
                    limite = 5;
                }

                for (i = 0; i < limite; i++)
                {
                    indice = ranking[i];
                    printf("%d lugar - ID: %d | Nome: %s | Estoque: %d\n",i + 1, ID[indice], nomes[indice], estoque[indice]);
                }
            }

            printf("=====================================\n");
            break;

        case 2:
        case 3:
        case 4:
        case 6:
            printf("Essa opcao ainda nao foi implementada.\n");
            break;

        case 8:
            printf("Saindo\n");
            break;

        default: // pra caso o usuario coloque abrobrinha
            printf("Coloque um valor valido.\n");
            break;
        }
    }

    return 0;
}
