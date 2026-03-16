#include <iostream>
#include "bugiganga.cpp"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

using namespace std;

typedef struct FileHeader{      //CabecalhoArquivo
    unsigned short BfType;      //tipo do arquivo -> estamos usando BMP
    unsigned long BfSize;       //tamanho do arquivo
    unsigned short BfReser1;    //campo reservado 1 - deve ser ZERO
    unsigned short BfReser2;    //campo reservado 1 - deve ser ZERO
    unsigned long BfOffSetBits; //Especifica o deslocamento, em bytes, para o in�cio da �rea de dados da imagem,
                                //a partir do in�cio deste cabe�alho.
}HEADER;

typedef struct BitMapHeader{ //informacoes sobre o tamanho da imagem
unsigned int BiSize; //tamanho do cabecalho
unsigned int BiWidth;   //Largura da imagem em pixels
unsigned int BiHeight;  //Altura da imagem em pixels
unsigned short BiPlanes; //N�mero de planos de imagem. Sempre 1
unsigned short BitCount; //Quantidade de Bits por pixel (1,4,8,24,32) - usamos 2
unsigned int BiCompress;
unsigned long int BiSizeImag; //Tamanho da imagem em byte
unsigned int BiXPPMeter; //Resolu��o horizontal em pixels por metro
unsigned int BiYPPMeter; //Resolu��o vertical em pixels por metro
unsigned int BiClrUsed; //N�mero de cores usadas na imagem.
unsigned int BiClrImpor; //N�mero de cores importantes (realmente usadas) na imagem.
}INFO;

int main()
{
unsigned long int size_i;
HEADER hea;
INFO inf;
char choice;
int i=0, j=0, resultado=0, aux=0, media_total=0, a=0, b=0, c=0;
unsigned int media1=0;

//CRIA ARQUIVO DE IMAGEM
FILE *fp;
fp = fopen("fin.BMP","rb");
if(fp==NULL)
{
printf("\n\nErro, A imagem nao pode ser aberta, o programa sera fechado\n\n");
return 1;
}

fread(&hea,14,1,fp);
fread(&inf,40,1,fp);

size_i = inf.BiWidth * inf.BiHeight * 3;

unsigned char *pixels = (unsigned char*) malloc(size_i);
fread(pixels,size_i,1,fp);

unsigned char *media_cinza = (unsigned char*) malloc(size_i/3);
unsigned char *media_cinzaG = (unsigned char*) malloc(size_i/3);

fclose(fp);


printf("\nStarting program last compiled on %s at time %s \n\n",__DATE__,__TIME__);
printf("\n---------------------------------------------------------\n");
printf(" menu de escolhas de funcoes de manipulacao de imagens");
printf("\n---------------------------------------------------------\n");
printf("\n ");
printf("Digite...\n");
printf("a - Abrir a imagem e criar uma copia da mesma;\n");
printf("b - Abrir a imagem e criar uma copia em tons de cinza;\n");
printf("c - Abrir a imagem e retirar todos os tons de uma determinada cor primaria;\n");
printf("d - Abrir a imagem e deixar somente uma cor primaria;\n");
printf("e - A partir da imagem em tons de cinza, fazer um filtro de borrar a imagem 3x3;\n");
printf("f - A partir da imagem em tons de cinza, fazer um filtro de borrar a imagem 9x9;\n");
scanf("%c", &choice);
printf("Opcao escolhida: %c\n", choice);

    switch(choice){
        case 'a':
            FILE *p_nova_imagem;
            p_nova_imagem = fopen("nova_imagem.BMP","wb");
            if(p_nova_imagem==NULL)
            {
            printf("\n\nErro, A imagem n�o pode ser aberta, o programa ser� fechado\n\n");
            return 2;
            }

            fwrite(&hea,14,1,p_nova_imagem);
            fwrite(&inf,40,1,p_nova_imagem);

            fwrite(pixels,size_i,1,p_nova_imagem);

            fclose(p_nova_imagem);
            break;
        case 'b':
            FILE *p_cinza;
            p_cinza = fopen("cinza.BMP","wb");
            if(p_cinza==NULL)
            {
            printf("\n\nErro, A imagem n�o pode ser aberta, o programa ser� fechado\n\n");
            return 2;
            }

            fwrite(&hea,14,1,p_cinza);
            fwrite(&inf,40,1,p_cinza);

            unsigned int media;
            for (int i = 0; i < size_i; i+=3){

            media = (pixels[i]+pixels[i+1]+pixels[i+2])/3;

            pixels[i] = media;
            pixels[i+1] =media;
            pixels[i+2] = media;
            }

            fwrite(pixels,size_i,1,p_cinza);

            fclose(p_cinza);
            break;
        case 'c':
            FILE *p_no_color;
            p_no_color = fopen("no_color.BMP","wb");
            if(p_no_color==NULL)
            {
            printf("\n\nErro, A imagem nao pode ser aberta, o programa ser� fechado\n\n");
            return 2;
            }

            fwrite(&hea,14,1,p_no_color);
            fwrite(&inf,40,1,p_no_color);

            int cor;
            printf("Escolha a cor que deseja retirar\n\n1->Azul\n2->Verde\n3->Vermelho\n\n");
            scanf("%i", &cor);

            for (int i = 0; i < size_i; i+=3){

            if(cor == 1) pixels[i] = 0; //AZUL
            if(cor == 2) pixels[i+1] = 0; //VERDE
            if(cor == 3) pixels[i+2] = 0; //VERMELHO
            }

            fwrite(pixels,size_i,1,p_no_color);

            fclose(p_no_color);
            break;
        case 'd':
            FILE *p_only_blue;
            p_only_blue = fopen("only_blue.BMP","wb");
            if(p_only_blue==NULL)
            {
            printf("\n\nErro, A imagem n�o pode ser aberta, o programa ser� fechado\n\n");
            return 2;
            }

            fwrite(&hea,14,1,p_only_blue);
            fwrite(&inf,40,1,p_only_blue);

            unsigned int only_blue;
            for (int i = 0; i < size_i; i+=3){

            pixels[i+1] = 0;
            pixels[i+2] = 0;
            }
            fwrite(pixels,size_i,1,p_only_blue);

            fclose(p_only_blue);
            break;
        case 'e':
            FILE *p_borra;
            p_borra = fopen("borrada.BMP","wb");
            if(p_borra==NULL)
            {
            printf("\n\nErro, A imagem n�o pode ser aberta, o programa ser� fechado\n\n");
            return 2;
            }

            fwrite(&hea,14,1,p_borra);
            fwrite(&inf,40,1,p_borra);

            for (i = 0; i < size_i; i+=3){

            media_cinza[aux] = (pixels[i]+pixels[i+1]+pixels[i+2])/3;

            if(i>(inf.BiWidth*3) && i<(size_i-(inf.BiWidth*3))){ //recuo nas bordas (em cima e em baixo) - i maior q n bytes linha 1 e menor q n bytes ultima linha

                for(a=-1; a<2; a++){
                    media_total += media_cinza[aux+a-inf.BiWidth];
                    media_total += media_cinza[aux+a];
                    media_total += media_cinza[aux+a+inf.BiWidth];
                }
                media_total /= 9;

                //colocando o valor de media_total em cada byte do pixel do meio
                pixels[i] = media_total;
                pixels[i+1] =media_total;
                pixels[i+2] = media_total;
            }else{
                pixels[i] = 0;
                pixels[i+1] = 0;
                pixels[i+2] = 0;
            }
            aux++;
            }

            fwrite(pixels,size_i,1,p_borra);

            fclose(p_borra);
            break;
        case 'f':
            FILE *p_borra9;
            p_borra9 = fopen("borrada_9.BMP","wb");
            if(p_borra9==NULL)
            {
            printf("\n\nErro, A imagem n�o pode ser aberta, o programa ser� fechado\n\n");
            return 2;
            }

            fwrite(&hea,14,1,p_borra9);
            fwrite(&inf,40,1,p_borra9);

            for (i = 0; i < size_i; i+=3){

            media_cinza[aux] = (pixels[i]+pixels[i+1]+pixels[i+2])/3;

            if(i>(inf.BiWidth*3*4) && i<(size_i-(inf.BiWidth*3*4))){ //recuo nas bordas (em cima e em baixo) - i maior q n bytes linha 1 e menor q n bytes ultima linha

                 for(a=-4; a<5; a++){
                    media_total += media_cinza[aux+a-(4*inf.BiWidth)];
                    media_total += media_cinza[aux+a-(3*inf.BiWidth)];
                    media_total += media_cinza[aux+a-(2*inf.BiWidth)];
                    media_total += media_cinza[aux+a-inf.BiWidth];
                    media_total += media_cinza[aux+a];
                    media_total += media_cinza[aux+a+inf.BiWidth];
                    media_total += media_cinza[aux+a+(2*inf.BiWidth)];
                    media_total += media_cinza[aux+a+(3*inf.BiWidth)];
                    media_total += media_cinza[aux+a+(4*inf.BiWidth)];
                 }
                media_total /= 81;          

                //colocando o valor de media_total em cada byte do pixel do meio
                pixels[i] = media_total;
                pixels[i+1] = media_total;
                pixels[i+2] = media_total;
            }else{
                pixels[i] = 0;
                pixels[i+1] = 0;
                pixels[i+2] = 0;
            }
            aux++;
            }

            fwrite(pixels,size_i,1,p_borra9);            

            fclose(p_borra9);
            break;
        }

    return 0;
}
