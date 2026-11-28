#include <stdio.h>
#include <stdlib.h>

int main()
{
    int menu=0, ID[40], entradas[40][4], estoque[40];
    float preco[40];
    char nomes[40][60], categoria[40][40];
    while(menu!=8)
    {
        printf("======================\n      MENU--ESTOQUE      \n======================\n");
        printf("1-Cadastrar estoque \n2-Registrar entradas mensais de um produto \n3-Registrar quantidade atual do produto \n4-Listar todos os produtos(resumo) \n");
        printf("5-Exibir ficha completa de um produto \n6-Estatísticas do estoque \n7-Ranking(Top 5 produtos com maior estoque \n8-Sair\n");
        scanf("%d", &menu);
        if(menu==1)
        {

        }
        else if(menu==2)
        {

        }
        else if(menu==3)
        {

        }
        else if(menu==4)
        {

        }
        else if(menu==5)
        {

        }
        else if(menu==6)
        {

        }
        else if(menu==7)
        {

        }
        else if(menu==8)
        {

        }
        else
        {
           printf("coloque um valor válido \n");
        }
    }
    return 0;
}
