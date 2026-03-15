/*Nome: Maria Ellen Guedes Montalvão Matrícula: 232011402/
OBSERVAÇÕES:
- O nome é solicitado assim que o usuário seleciona a opção 1 (iniciar o jogo);
- Utilizei a lógica do grid fornecido pela professora, primeiro verifico a matriz de baixo para cima (0 chão) e (9 teto), e posiciono os números seguindo essa lógica
- O jogo foi desenvolvindo 100% no windows.*/


//Bibliotecas utilizadas
#include <stdio.h> 
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#ifdef _WIN32
    #include <windows.h>
#else
    #include <unistd.h>
#endif

//Variáveis globais que armazenam as cores
#define rosa "\033[35m"
#define vermelho "\033[31m"
#define verde "\033[32m"
#define ciano "\033[36m"
#define negrito "\033[1m"
#define fim "\033[0m"

//Variáveis globais que armazenam valores inteiros
#define l 10 //Quantidade de linhas
#define c 5  //Quantidade de coluna
int tabuleiro[l][c] = {0}; // Matriz que guarda o grid do jogo
int linha = 0; //guarda a linha mais baixa disponível
int colu = 0; //guarda a coluna escolhida pelo usuário
int n_atual; //guarda o número atual que o usuário irá jogar
int n_prox; //guarda o próximo número disponível para o usuário
int pontos = 0; //guarda os pontos do jogador
int martelo = 0; //guarda os martelos acumulados pelo usuário
char name[30]; ///Guarda o nome do atual usuário
int exibir = -1; //Variável que controla a exibição correta da matriz 
int sair = 0; //Variável de controle caso o usuário queira sair no meio do jogo

 //Estrutura que liga o usuario do usuário a pontuação para o ranking
 typedef struct{
    char nome[30];
    int p;
}usuario; //struct para associar o usuario a pontuação

usuario fulano[100];//struct que armazena no máximo 100 usuários


//Funções utilizadas (estão sendo especificadas depois da main)
void limpa_tela();
void welcome();
int menu();
void jogar();
void exibir_t();
void vizinhos();
void derrubar_bloco();
void reorganizar_matriz();
void varrer_grid();
void coluna_escolhida();
void Martelo();
void config();
void comando();
void usuario_ponto();
void rank();
void salvar_rank();
int gameover();

int main(){
    #ifdef _WIN32
        SetConsoleOutputCP(65001);
        SetConsoleCP(65001);
    #endif

    welcome();
    while(1){
        int op = menu();

        switch(op){
        case 1://iniciar o jogo
            usuario_ponto(); //Solicita o usuario do usuário
            jogar(); //Inicia o jogo
            break;
        case 2:
            config(); //Mostra as configurações
            break; 
        case 3:
            comando(); //Mostra as instruções do jogo
            break;
        case 4:
            rank(); //Mostra o ranking
            break;
        case 5:
            printf("Saindo do jogo...\n");
            return 0;
        }
    }

    return 0;
}

//Limpa o terminal
void limpa_tela(){
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

//1.Função boas-vindas
void welcome(){
    limpa_tela();
    printf("Seja bem-vindo(a) ao jogo %sDrop Merge%s de %sAPC%s!!\n", rosa, fim, rosa, fim);
    printf("\nTecle ENTER para prosseguir... ");
    getchar();
}

//2.Menu principal\033[1m3.\033[0m
int menu(){
    int op;
    while(1){
        limpa_tela();
        printf(negrito "\n======= Menu =======\n" fim);
        printf("%s1.%s Iniciar jogo\n", rosa, fim);
        printf("%s2.%s Configurações\n", rosa, fim);
        printf("%s3.%s Instruções\n", rosa, fim);
        printf("%s4.%s Mostrar ranking\n", rosa, fim);
        printf("%s5.%s Sair\n", rosa, fim);
        printf(negrito "====================\n" fim);
        printf("Autoria: %sMaria Ellen%s", rosa, fim);
        printf(negrito "\n====================\n" fim);
        printf("Escolha uma opção: ");
        scanf("%d", &op);
        fflush(stdin);
        
        if(op > 0 && op <= 5){
            break;
        }
    }
    return op;
}

//3. Onde o jogo acontece de fato
void jogar(){
    int ganhos = 0;//Variável que controla o total de martelos ganhos
    FILE *arq = fopen("numeros.txt", "r");
    if(arq == NULL){//Avisa o usuário que o arquivo que contém os números não existe
        printf("Arquivo inexistente!\n");
    }

    //Lê o número atual e o próximo número 
    fscanf(arq, "%d %d", &n_atual, &n_prox);

    int qtd_n = 2; //Flag para contar os números do arquivo, não deixando de usar o último número
    while(qtd_n != 0){ 
        exibir_t();//Exibe a matriz inicialmente
        n_atual = n_prox;//O número que era o próximo passa a ser o atual
        fscanf(arq, "%d", &n_prox);//Lê do arquivo os números

        if(pontos > 9999 * (ganhos+1)){//Controla o ganho de martelos pelo usuário
            martelo++;
            ganhos++;
        }
        if(gameover() == 1){
            exibir = 1; //Flag para exibir a matriz sem pedir para o usuário digitar a coluna, pedida na função que é chamada dentro da exibir_t(), função que exibe a matriz.
            exibir_t();
            salvar_rank();
            printf("Fim de jogo, você %sperdeu!%s\n", vermelho, fim);
            printf("Tecle ENTER para voltar ao menu.\n");
            getchar();
            memset(tabuleiro, 0, sizeof(tabuleiro));//zera a matriz
            pontos = 0;//zera a pontuaçãa
            exibir = -1;//Zera quando o usuário perde para não charmar a função que lê a coluna
            break;
        }
        if(feof(arq)){//feof retorna um valor diferente de 0 caso o final do arquivo for atingido
            exibir++;
            qtd_n--;//Retira um no final do arquivo para que ele possa ler o último número 
            n_prox = 0;
        }
        if(exibir == 1){
            exibir_t();
            salvar_rank();
            memset(tabuleiro, 0, sizeof(tabuleiro));//zera a matriz
            pontos = 0;//zera a pontuaçãa
            exibir = -1;//Zera quando o usuário perde para não charmar a função que lê a coluna
            printf("Você %svenceu%s o jogo! %s:)%s\n", verde, fim, rosa, fim);
            printf("Tecle ENTER para voltar ao menu.\n");
            getchar();
            return;
        }
        if(sair == 1){
            salvar_rank();
            memset(tabuleiro, 0, sizeof(tabuleiro));//zera a matriz
            pontos = 0;//zera a pontuaçãa
            exibir = -1;//Zera quando o usuário perde para não charmar a função que lê a coluna
            sair = 0;
            fflush(stdin);
            return;
        }
    }
}

//3.1 Mostra o tabuleiro na tela e lê a coluna escolhida para derrubar o bloco
void exibir_t(){
    int i, j;
    limpa_tela();
    printf("Pontuação: %s%6d%s | Martelos: %s%4d%s\n\n", rosa, pontos, fim, rosa, martelo, fim);
    if(n_atual == 0 && n_prox == 0){
        printf("           +----+  +----+\n");
        printf("           |    |  |    |     \n");
        printf("           +----+  +----+\n");
    }
    else if(n_atual != 0 && n_prox == 0){
        printf("           +----+  +----+\n");
        printf("           |%s%4d%s|  |    |     \n", ciano, n_atual, fim);
        printf("           +----+  +----+\n");
    }
    else{
        printf("           +----+  +----+\n");
        printf("           |%s%4d%s|  |%s%4d%s|     \n", ciano, n_atual, fim, ciano, n_prox, fim);
        printf("           +----+  +----+\n");
    }
    printf("\t\t\t\t\t\t%sDigite 0 para sair%s\n", rosa, fim);
    for(i = 9; i >= 0; i--){
        printf("  +----+----+----+----+----+\n");
        printf("  |");
        for(j = 0; j < 5; j++){
            if(tabuleiro[i][j] != 0){
                printf("%s%4d%s|", ciano, tabuleiro[i][j], fim);
            }
            else{
                printf("    |");
            }
        }
        printf(" %s%d%s", rosa, i+1, fim); //printar o número das linhas
        printf("\n");
    }
    printf("  +----+----+----+----+----+\n");
    printf("  +----+----+----+----+----+\n");
    printf("  |  %s1%s |  %s2%s |  %s3%s |  %s4%s |  %s5%s |\n", rosa, fim, rosa, fim, rosa, fim, rosa, fim, rosa, fim);
    printf("  +----+----+----+----+----+\n\n");

    if(exibir < 1){//Exibe a matriz chamando a função que o usuário escolherá a coluna
        coluna_escolhida(colu);
    }
    //Caso exibir seja menor que 1, ele so exibe o desenho da matriz cheia
}

//3.2 Derruba o bloco na coluna escolhida pelo usuário
void derrubar_bloco(){
    int achou = 0; //guarda um valor lógico para achaar a primeira linha disponível
    //Busca pela primeira linha disponível na coluna
    for(linha = 0; linha < l; linha++){//As linha são verificadas ao contratio, ou seja, de baixo para cima
        if(tabuleiro[linha][colu] == 0){//busca pelo primeiro elemento "0" que indica linha vazia
            achou = 1;
            break;//saí do laço quando a linha disponível é encontrada, ou seja, tem um elemento igual a 0
        }
    }
    
    if(achou == 1){
        tabuleiro[linha][colu] = n_atual; //aloca o bloco na coluna escolhida na linha mais baixa disponível
    }
}

//3.3 Função que verifica os similares
void vizinhos(){
    //Verificaar vizinhos do atual número a ser derrubado
    int iguais = 0;//variável que será utilizada como expoente, caso haja elementos similares, para determinar o valor do atual númerol
    //Verifica os apenas elementos à direita e abaixo/acima da coluna 0 
    if(colu == 0){
        if(tabuleiro[linha][colu + 1] == n_atual){
            iguais++; //Conta a quantidade de iguais ao n_atual
            tabuleiro[linha][colu + 1] = 0; //Zera a célula que continha um número igual ao n_atual
        }
        if(tabuleiro[linha - 1][colu] == n_atual){
            iguais++; //Conta a quantidade de iguais ao n_atual
            tabuleiro[linha - 1][colu] = 0; //Zera a célula que continha um número igual ao n_atual
        }
    } 
    else if(colu == 4){//Verifica os apenas elementos à esquerda e abaixo/acima da coluna 4
        if(tabuleiro[linha][colu - 1] == n_atual){
            iguais++; //Conta a quantidade de iguais ao n_atual
            tabuleiro[linha][colu - 1] = 0; //Zera a célula que continha um número igual ao n_atual
        }
        if(tabuleiro[linha - 1][colu] == n_atual){
            iguais++; //Conta a quantidade de iguais ao n_atual
            tabuleiro[linha - 1][colu] = 0; //Zera a célula que continha um número igual ao n_atual
        }
    }
    else{//Caso não seja nenhum dos casos acima (colunas 1, 2, 3), verifica à direita, à esquerda e abaixo
        if(tabuleiro[linha][colu - 1] == n_atual){
            iguais++; //Conta a quantidade de iguais ao n_atual
            tabuleiro[linha][colu - 1] = 0; //Zera a célula que continha um número igual ao n_atual
        }
        //verifica o elemento à direita do n_atual
        if(tabuleiro[linha][colu + 1] == n_atual){
            iguais++; //Conta a quantidade de iguais ao n_atual
            tabuleiro[linha][colu + 1] = 0; //Zera a célula que continha um número igual ao n_atual
        }
        //Verifica o elemento uma linha abaixo
        if(tabuleiro[linha - 1][colu] == n_atual){
            iguais++; //Conta a quantidade de iguais ao n_atual
            tabuleiro[linha - 1][colu] = 0; //Zera a célula que continha um número igual ao n_atual
        }
    }
    if(iguais > 0){
        tabuleiro[linha][colu] = n_atual * (pow(2, iguais)); //aloca na coluna escolhida o n_atual * (2 ^ quantidade de iguais)
        pontos +=  tabuleiro[linha][colu]; //Soma o número resultante à pontuação
        iguais = 0; //Zera a quantidade de iguais
    }
    
}
//3.4 Revista a matriz procurando por 0's, realocando os diferentes de 0
void reorganizar_matriz(){
    for(int j = 0; j < c; j++){
        for(int i = 0; i < l-1; i++){
            if(tabuleiro[i][j] == 0 && tabuleiro[i+1][j] != 0){ //Se tiver um número "flutuando" e acima dele um número diferente de zero
                tabuleiro[i][j] = tabuleiro[i+1][j]; //O número diferente de zero é reposicionado na célula "vazia" (continha o 0)
                tabuleiro[i+1][j] = 0; //Zera a célula que possuía o número "flutuando"
            }
        }
    }
    varrer_grid(); //varre o grid após reorganizar a matriz
    
}
//3.5 Varrer matriz após a queda do número atual, para verificar se há similares diferente do número atual
void varrer_grid(){
    int iguais = 0; //conta os elementos adjacentes aos números iguais
    int check = 0; //Flag usuda para varrer o grid até que não tenha mais modificações

    //verifica os elementos a partir da coluna escolhida pelo usuário
        while(check == 0){
            check = 1; //Assume que não ocorreu alterações
            for(int i = 0; i < l; i++){
                //verifica os elementos andando à direita da matriz
                for(int j = colu; j < c; j++){
                    if(i == 0){//condição para não verifica acima da linha 0
                        if(j == 0){//casos especiais da coluna 0, já que não é possível verificar a esquerda dela
                            if(tabuleiro[i][j] != 0 && tabuleiro[0][j] == tabuleiro[i][j+1]){
                                tabuleiro[i][j+1] = 0;
                                iguais++;
                            }
                        }
                        else if(j == 4){ //Casos especiais da coluna 5, já que não é possível verificar a direita dela
                            if(tabuleiro[i][j] != 0 && tabuleiro[i][j] == tabuleiro[i][j-1]){
                                tabuleiro[i][j-1] = 0;
                                iguais++;
                            }
                        }
                        else{//Verificação nas colunas (2, 3 e 4), que são possíveis verificar à direita e esquerda 
                            if(tabuleiro[i][j] != 0 && tabuleiro[i][j] == tabuleiro[i][j-1]){
                                tabuleiro[i][j-1] = 0;
                                iguais++;
                            }
                            if(tabuleiro[i][j] != 0 && tabuleiro[i][j] == tabuleiro[i][j+1]){
                                tabuleiro[i][j+1] = 0;
                                iguais++;
                            }
                        }
                        if(iguais > 0){
                            tabuleiro[i][j] = tabuleiro[i][j] * (pow(2, iguais));
                            pontos += tabuleiro[i][j];    
                            iguais = 0;
                            check = 0; //Caso tenha contecido alterações, zera a vaiável para ela varrer o grid
                            reorganizar_matriz();//Reorganiza a matriz caso números tenham sido combinados
                        }
                    }
                    else{//caso seja as linhas ( 1, 2, 3, 4, 5, 6, 7, 8)
                        if(j == 0){//casos especiais da coluna 0, já que não é possível verificar a esquerda dela
                            if(tabuleiro[i][j] != 0 && tabuleiro[i][j] == tabuleiro[i-1][j]){
                                tabuleiro[i-1][j] =  0;
                                iguais++;
                            }
                            if(tabuleiro[i][j] != 0 && tabuleiro[i][j] == tabuleiro[i][j+1]){
                                tabuleiro[i][j+1] = 0;
                                iguais++;
                            }
                        }
                        else if(j == 4){ //Casos especiais da coluna 4, já que não é possível verificar a direita dela
                            if(tabuleiro[i][j] != 0 && tabuleiro[i][j] == tabuleiro[i-1][j]){
                                tabuleiro[i-1][j] = 0;
                                iguais++;
                            }
                            if(tabuleiro[i][j] != 0 && tabuleiro[i][j] == tabuleiro[i][j-1]){
                                tabuleiro[i][j-1] = 0;
                                iguais++;
                            }
                        }
                        else{//Verificação nas colunas (1, 2 e 3), que são possíveis verificar à direita e esquerda 
                            if(tabuleiro[i][j] != 0 && tabuleiro[i][j] == tabuleiro[i-1][j]){
                                tabuleiro[i-1][j] = 0;
                                iguais++;
                            }
                            if(tabuleiro[i][j] != 0 && tabuleiro[i][j] == tabuleiro[i][j+1]){
                                tabuleiro[i][j+1] = 0;
                                iguais++;
                            }
                            if(tabuleiro[i][j] != 0 && tabuleiro[i][j] == tabuleiro[i][j-1]){
                                tabuleiro[i][j-1] = 0;
                                iguais++;
                            }
                        }
                        if(iguais > 0){
                            tabuleiro[i][j] = tabuleiro[i][j] * (pow(2, iguais));
                            pontos += tabuleiro[i][j];    
                            iguais = 0;
                            check = 0;
                            reorganizar_matriz();//Reorganiza a matriz caso números tenham sido combinados
                        }
                    }
                }    
                //Verifica os elementos andando à esquerda da matriz
                for(int j = colu; j >= 0; j--){
                    if(i == 0){//condição para não verificar abaixo da linha 0
                        if(j == 0){//casos especiais da coluna 0, já que não é possível verificar a esquerda dela
                            if(tabuleiro[i][j] != 0 && tabuleiro[i][j] == tabuleiro[i][j+1]){
                                tabuleiro[i][j+1] = 0;
                                iguais++;
                            }
                        }
                        else if(j == 4){ //Casos especiais da coluna 5, já que não é possível verificar a direita dela
                            if(tabuleiro[i][j] != 0 && tabuleiro[i][j] == tabuleiro[i][j-1]){
                                tabuleiro[i][j-1] = 0;
                                iguais++;
                            }
                        }
                        else{//Verificação nas colunas (2, 3 e 4), que são possíveis verificar à direita e à esquerda 
                            if(tabuleiro[i][j] != 0 && tabuleiro[i][j] == tabuleiro[i][j-1]){
                                tabuleiro[i][j-1] = 0;
                                iguais++;
                            }
                            if(tabuleiro[i][j] != 0 && tabuleiro[i][j] == tabuleiro[i][j+1]){
                                tabuleiro[i][j+1] = 0;
                                iguais++;
                            }
                        }
                        if(iguais > 0){
                            tabuleiro[i][j] = tabuleiro[i][j] * (pow(2, iguais));
                            pontos += tabuleiro[i][j];     
                            iguais = 0;
                            check = 0;
                            reorganizar_matriz();//Reorganiza a matriz caso números tenham sido combinados
                        }
                    }
                    else{//caso seja as linhas (1, 2, 3, 4, 5, 6, 7, 8)
                        if(j == 0){ //Caso seja a coluna 0, para não tentar verificar à esquerda dela
                            if(tabuleiro[i][j] != 0 && tabuleiro[i][j] == tabuleiro[i][j+1]){
                                tabuleiro[i][j+1] = 0;
                                iguais++;
                            }
                            if(tabuleiro[i][j] != 0 && tabuleiro[i][j] == tabuleiro[i+1][j]){
                                tabuleiro[i+1][j] = 0;
                                iguais++;
                            }
                        }
                        else if(j == 4){//Caso seja a coluna 4, para não tentar verificar à direita dela
                            if(tabuleiro[i][j] != 0 && tabuleiro[i][j] == tabuleiro[i][j-1]){
                                tabuleiro[i][j-1] = 0; 
                                iguais++;
                            }
                            if(tabuleiro[i][j] != 0 && tabuleiro[i][j] == tabuleiro[i-1][j]){
                                tabuleiro[i-1][j] = 0;
                                iguais++;
                            }
                        }
                        else{ //Caso seja as demais colunas (1, 2, 3)
                            if(tabuleiro[i][j] != 0 && tabuleiro[i][j] == tabuleiro[i-1][j]){
                                tabuleiro[i-1][j] = 0;
                                iguais++;
                            }
                            if(tabuleiro[i][j] != 0 && tabuleiro[i][j] == tabuleiro[i][j+1]){
                                tabuleiro[i][j+1] = 0;
                                iguais++;
                            }
                            if(tabuleiro[i][j] != 0 && tabuleiro[i][j] == tabuleiro[i][j-1]){
                                tabuleiro[i][j-1] = 0;
                                iguais++;
                            }
                        }
                        if(iguais > 0){
                            tabuleiro[i][j] = tabuleiro[i][j] * (pow(2, iguais));
                            pontos += tabuleiro[i][j];     
                            iguais = 0;
                            check = 0;
                            reorganizar_matriz();//Reorganiza a matriz caso números tenham sido combinados
                        }
                    }
                }   
            }
        }

    } 

//3.6 Recebe a coluna_escolhida escolhida pelo usuário
void coluna_escolhida(){
    while(1){
        printf("Digite uma coluna para derrubar o bloco: ");
        scanf("%d", &colu);//Lê a coluna escolhida pelo usuário
        fflush(stdin);
        colu = colu - 1;//subtraí um da coluna
        if(colu >= 0 && colu < 5 && (tabuleiro[9][colu] == 0 || tabuleiro[9][colu] == n_atual)){
            break;
        }
        else if(colu == -1){//Quando o usuário digitar 0 (irá ocorrer a subtração, por isso -1), sairá do jogo
            sair  = 1;
            return;
        }
    }
    //Posicionar os elementos caso seja a última linha da matriz
    if(tabuleiro[9][colu] == n_atual){
        tabuleiro[9][colu] = n_atual * 2; //
        reorganizar_matriz();
    }    
    else{//Caso não seja a última linha da matriz
        derrubar_bloco();
        vizinhos();
        reorganizar_matriz();
    }

}

//4. Recebe o usuario do usuário e atribuí a pontuação inicial a 0
void usuario_ponto(){
    printf("Digite o seu nome: ");
    scanf(" %s", name); 
}

//5. Mostra/altera as configurações disponíveis do jogo 
void config(){
    int es; //Armazena a escolha do usuário
    while(1){
        limpa_tela();
        printf(negrito "===== Configurações ======\n" fim);
        printf("%s1.%s Zerar ranking\n", rosa, fim);
        printf("%s2.%s Modo de dificuldade\n", rosa, fim);
        printf("%s3.%s Voltar ao menu principal\n", rosa, fim);
        printf(negrito "==========================\n" fim);
        printf("Escolha uma opção: ");
        scanf("%d", &es);
        fflush(stdin);

        //Zera o ranking
        if(es == 1){
            FILE *arq = fopen("usuarios.bin", "wb");
            fclose(arq);
            printf("Ranking zerado.\n");
            printf("Deseja voltar ao menu principal (S/N)? ");
            char o;
            scanf(" %c", &o);
            fflush(stdin);
            o = toupper(o);
            if(o == 'S'){
                break;
                return;
            }
        }
        //Altera a dificuldade do jogo
        else if(es == 2){
            printf("Em desenvolvimento...\n");
            printf("Deseja voltar ao menu principal (S/N)? ");
            char opca;
            scanf(" %c", &opca);
            fflush(stdin);
            opca = toupper(opca);
            if(opca == 'S'){
                break;
            }
        }

        //Volta ao menu principal
        else if(es == 3){
            break;
        }
    }
}

//6. Mostra as intruções do jogo
void comando(){
    while(1){
        limpa_tela();
        printf("%s======================================================= Instruções =================================================================%s\n", negrito, fim);
        printf("O objetivo do jogo é combinar blocos de mesmo número para formar blocos maiores.\n");
        printf("%s======================================================= Como jogar =================================================================%s\n", negrito, fim);
        printf("%s1%s. A cada rodada, um número potência de 2 será gerado, exemplo (2, 4, 8, 16, 32, 64).\n", rosa, fim);
        printf("%s2.%s Você escolherá uma coluna entre 1 e 5 para posicionar o número.\n", rosa, fim);
        printf("%s3.%s Se dois blocos do mesmo valor se tocarem, eles se juntam e formam um bloco com o dobro do valor.\n", rosa, fim);
        printf("%s4.%s A coluna escolhida tem prioridade na junção dos números. Se você posicionar um número e houver um ou mais números\n", rosa, fim);
        printf("   iguais adjacentes a ele, todos serão puxados para essa coluna.\n");
        printf("%s5.%s Sempre que você juntar dois ou mais blocos, o número resultante será somado à sua pontuação.\n", rosa, fim);
        printf("%s6.%s Se você perder e tiver martelos disponíveis, poderá escolher um bloco para eliminar digitando sua posição (linha e coluna).\n", rosa, fim);
        printf("%s7.%s Os martelos são ganhos a cada 10.000 pontos.\n", rosa, fim);
        printf("%s8.%s Caso consiga alocar todos os números disponíveis, você vence.\n", rosa, fim);
        printf("%s9.%s O jogo termina quando não houver mais espaço para alocar novos blocos.\n", rosa, fim);  
        printf("%s10.%s Caso queira sair durante o jogo, basta pressionar 0. Sua pontuação será salva automaticamente.\n", rosa, fim);
        printf("%s====================================================================================================================================%s\n", negrito, fim);


        char opc;
        printf("Quer retornar ao menu (S/N)? ");
        scanf(" %c", &opc);
        fflush(stdin);
        opc = toupper(opc); //converte o caractere para maiúscula
        if(opc == 'S'){
            break;
            return;
        }
    }
}

//7. Função para adicionar o usuário ao arquivo binário
void salvar_rank(){
    FILE *arqv = fopen("usuarios.bin", "ab");//arquivo que guarda o nome e a pontuação dos usuários
    if(arqv == NULL){
    arqv = fopen("usuarios.bin", "wb");//Cria o arquivo que armazena os usuários caso ele não exista
    }
    usuario fulano; //struct que guarda nome e pontos

    strcpy(fulano.nome, name); //copia o nome digitado no ínicio para o arquivo
    fulano.p = pontos; //a struct pontos recebe os pontos do usuário (somente no final do jogo)

    fwrite(&fulano, sizeof(usuario), 1, arqv);//adiciona 1 pessoa ao arquivo binário
    fclose(arqv);
    
}

//8. Ranking do usuário com a maior pontuação, até o usuário com a menor pontuação
void rank(){
    #ifdef _WIN32
    fflush(stdin);
    #else
    getchar();
    #endif
    FILE *arqv = fopen("usuarios.bin", "rb");//abre o arquivo para registrar a pessoa no ranking
    int qtd_jogadores = 0; //Conta o número de usuários que tenham um nome "válido"

    //Estrutura que ordena o usuário com a maior pontuação até a menor pontuação
    
    while (fread(&fulano[qtd_jogadores], sizeof(usuario), 1, arqv)){//ler do arquivo
        qtd_jogadores++;
    }

    fclose(arqv);

    //Ordena o ranking com o blubble sort
    for(int i = 0; i < qtd_jogadores-1; i++){
        for(int j = 0; j < qtd_jogadores-i-1; j++){
            if(fulano[j].p < fulano[j+1].p){
                usuario temp = fulano[j];
                fulano[j] = fulano[j+1];
                fulano[j+1] = temp;
            }
        }
    }

    printf(negrito "\n===== Ranking ======\n" fim);
    if(qtd_jogadores == 0){
        printf("%s\nO ranking está vazio!\n\n%s", rosa, fim);
    }

    for(int i = 0; i < qtd_jogadores; i++){
        printf("%s%3dº%s Nome: %s pontuação: %d\n", rosa, i+1, fim, fulano[i].nome, fulano[i].p);//Imprime a colocação, nome e a pontuação.

    }
    printf("\nTecle ENTER para retornar ao menu.\n");
    getchar();

}

//9. Verificar os martelos do usuário e dá continuidade ao jogo ou encerra o jogo caso o usuário perca e não tenha martelos
int gameover(){
    int over = 0; //Conta se as cinco colunas estão cheias
    for(int j = 0; j < c; j++){//Verifica se a última linha está cheia
         if(tabuleiro[9][j] != 0 && tabuleiro[9][j] != n_atual){//verifica se toda a última linha contém números diferente de 0 e se nenhum dos números é igual ao proxímo número a ser derrubado
            over++;//flag para contar se todas as colunas estão cheias
        }
    }
    if(over == 5){//Se todas as colunas estiverem cheias
        if(martelo > 0){//Se o usuário possuir martelos
            Martelo();//Chama a função
            return 0;//retorna para a função jogar
        }
        else{
            return 1;//Se não, retorna para a função jogar entrando na condição que o usuário perde
        }
    }
    return 0;
}

//10. Martelo, caso o usuário possua, ele poderá utilizar para continuar o jogo
void Martelo(){
    //Se o usuário digitar uma linha inválida, o jogo roda
    int temp = exibir;
    exibir = 1;//Flag para exibir a matriz sem pedir para o usuário digitar a coluna, pedida na função que é chamada dentro da exibir_t(), função que exibe a matriz.
    exibir_t();
    exibir = temp;
    if(martelo > 0){
        while(1){
            printf("Escolha uma %slinha%s e uma %scoluna%s para eliminar um bloco: ", rosa, fim, rosa, fim);
            scanf("%d %d", &linha, &colu); //Lê a linha e a coluna do elemento que o usuário quer eliminar
            getchar();
            linha = linha - 1;
            colu = colu - 1;
            if((linha >= 0 && linha < 10) && (colu >= 0 && colu < 5)){
                break;
            }
        }
        tabuleiro[linha][colu] = 0;
        martelo--;
        reorganizar_matriz();
        return;
    }
}
