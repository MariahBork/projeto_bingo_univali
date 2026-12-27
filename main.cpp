#include <iostream>
#include <cstdlib>
#include <ctime>
#include <time.h>
#include <string.h>
using namespace std;

// O Windows expoe as cores de console por <windows.h>. Fora dele a chamada nao
// existe, e o programa nem compila. Aqui ela vira um no-op com os mesmos
// codigos de cor, para o jogo rodar tambem em Linux e macOS.
#ifdef _WIN32
#include <windows.h>
#else
#define BLACK        0
#define YELLOW       6
#define WHITE        7
#define STD_OUTPUT_HANDLE ((unsigned long)-11)
#define WORD unsigned short
inline void* GetStdHandle(unsigned long) { return nullptr; }
inline int SetConsoleTextAttribute(void*, WORD) { return 0; }
#endif

//Permite a utilização de cores no fundo (backcolor) e cores nos elementos/"parte escrita" (forecolor)
void textcolor (int forecolor, int backcolor) {
	SetConsoleTextAttribute (GetStdHandle(STD_OUTPUT_HANDLE), (WORD) (forecolor | backcolor<<4));
}
//Reseta as cores, voltando para a cor branca
void resetTextColor() {
    textcolor(7, 0);
}

//Gera um número aleatório na cartela dependendo do x (índice da linha)
int gerarNumeroAleatorio(int x) {
    int num = 0;
    switch(x) {
            case 0:
                num = rand() % 15 + 1;//Números entre 1 e 15
            break;
            case 1:
                num = rand() % (30 - 16 + 1) + 16;//Números entre 16 e 30
            break;
            case 2:
                num = rand() % (45 - 31 + 1) + 31;//Números entre 31 e 45
            break;
            case 3:
                num = rand() % (60 - 46 + 1) + 46;//Números entre 46 e 60
            break;
            case 4:
                num = rand() % (75 - 61 + 1) + 61;//Números entre 61 e 75
            break;
        }
        return num;
}

//Ordena o vetor para não repetir nenhum número, passa o x (índice da linha) como parâmetro para a função gerarNumeroAleatorio(x)
void evitarRepeticao(int vet[], int x) {
    int count = 0, size = 5, num = 0;
    while(count < size) {
        num = gerarNumeroAleatorio(x);
        bool unique = true;

        for(int i = 0; i < count; i++) {
            if(vet[i] == num) {
                //Caso o número seja repetido, ocorre o break, voltando para o ínicio do loop (gerando um novo número aleatório)
                unique = false;
                break;
            }
        }
        //Caso o número seja único, o cout é incrementado
        if(unique) {
            vet[count] = num;
            //Caso o count seja igual ao size, todos os números são únicos, portando não existem números repetidos
            count++;
        }
    }
}

//Apenas pega o vetor e o ordena em ordem crescente com o bubble sort
void ordenarCrescente(int vet[]) {
    int size = 5, temp = 0, i = 0, j = 0;
    bool swapped = true;

    for (i=size-1; (i >= 1) && (swapped); i--) {
        swapped = false;
        for (j=0; j < i ;j++) {
            if (vet[j+1] < vet[j]) {
                temp = vet[j];
                vet[j] = vet[j+1];
                vet[j+1] = temp;
                swapped = true;
            }
        }
    }
}

//Preenche a cartela com as funções de ordenação (evitarRepeticao, ordenarCrescente) para cada linha da matriz
void preencherCartela(int mat[5][5]) {
    // A faixa de 15 numeros vale para a COLUNA, nao para a linha: a coluna 1
    // recebe 1-15, a coluna 2 recebe 16-30, e assim por diante. Antes isso era
    // aplicado na linha, o que fazia a cartela nao seguir o bingo de verdade.
    int coluna[5];
    for(int c = 0; c < 5; c++) {
        evitarRepeticao(coluna, c);
        ordenarCrescente(coluna);
        for(int l = 0; l < 5; l++) {
            mat[l][c] = coluna[l];
        }
    }
}

//Compara duas cartelas para ter certeza que elas não vão se repetir
bool compararCartelas(int cartelax[5][5], int cartelay[5][5]) {
    int numerosRepetidos = 0;
    for(int i = 0; i < 5; i++) {
        for(int j = 0; j < 5; j++) {
            if(cartelax[i][j] == cartelay[i][j]) {
                numerosRepetidos++;
            }
        }
    }

    if(numerosRepetidos == 25) {
        return true;
    }
    return false;
}

//Mostra a cartela com os números acertados/marcados na cor amarela e os demais na cor normal (branca)
void mostrarCartela(int cartela[5][5], int listaDeSorteios[], int tamanhoDaListaDeSorteios) {
    cout<<endl;
    cout << "+-------------------+" << endl;//Estética
    bool marcado[5][5] = { false };
    for(int i = 0; i < tamanhoDaListaDeSorteios; i++) {
        for(int j = 0; j < 5; j++) {
            for(int k = 0; k < 5; k++) {
                if(cartela[j][k] == listaDeSorteios[i]) {
                    marcado[j][k] = true;
                }
            }
        }
    }
    for (int j = 0; j < 5; j++) {
        cout << "|"; //Separação de elementos (estética)
        textcolor(7, 0);
        for (int k = 0; k < 5; k++) {
            if (marcado[j][k]) {
                textcolor(6, 0); //Amarelo para números sorteados
            } else {
                textcolor(7, 0); //Branco para números NÃO sorteados
            }
            cout << cartela[j][k] << " ";
             cout << "|";//Delimitação das cartelas (estética)
             textcolor(7, 0);
        }
        cout << endl;
    }
    cout << "+-------------------+" << endl;//Estética
    textcolor(7, 0);
}

//Função que ("faz um sorteio") retorna um número aleatório entre 1 e 75
int sortearNumero() {
    // rand() % 75 devolve 0..74: o 0 entrava (nao existe no bingo) e o 75 nunca saia.
    int num = rand() % 75 + 1;//Números entre 1 e 75

    return num;//retorna o sorteado
}

//Função para gerar o número sorteado (fazer o sorteio) toda vez que for apertado a tecla enter
// Devolve -1 quando o input acabou (EOF). Sem isso, com a entrada fechada o
// cin.get() falha para sempre e o jogo entra em loop infinito imprimindo
// sorteios: ele nunca consegue chegar ao fim das 75 bolas.
int pegarNumeroSorteado() {
    char tecla;
    int sortNumber;
    tecla = cin.get();
    if(cin.eof() || cin.fail()) {
        return -1;
    }
    sortNumber = sortearNumero();
    return sortNumber;
}

//Função que retorna um booleano true toda vez que o número já existe na lista e false caso ele não exista
bool sorteioPresente(int vet[], int tamanhoDaListaDeSorteio, int num) {
    for (int i = 0; i < tamanhoDaListaDeSorteio; ++i) {
        if (vet[i] == num) {
            return true;
        }
    }
    return false;
}

//Função feita para não haver números repetidos na lista de sorteios
// Com as 75 bolas ja sorteadas nao existe mais numero livre: procurar um
// aqui trava o programa para sempre. Quando a lista esta cheia, devolve -1.
void naoRepetirListaSorteio(int vet[], int tamanhoDaListaDeSorteio, int &sorteio) {
    if(tamanhoDaListaDeSorteio >= 75) {
        sorteio = -1;
        return;
    }

    bool numeroUnico = false;

    while(!numeroUnico) {
        sorteio = rand() % 75 + 1;
        if(!sorteioPresente(vet, tamanhoDaListaDeSorteio, sorteio)) {
            numeroUnico = true;
        }
    }
}

//Ordenação da lista de sorteios em ordem crescente utilizando o bubble sort
void ordernarSorteioBubbleSort(int vet[], int tamanhoDaListaDeSorteio) {
    int i, j, cond, temp;
    cond = 1;
    for (i=tamanhoDaListaDeSorteio -1 ; (i >= 1) && (cond == 1); i--) {
    cond = 0;
        for (j=0; j < i ;j++) {
            if (vet[j+1] < vet[j]) {
                temp = vet[j];
                vet[j] = vet[j+1];
                vet[j+1] = temp;
                cond = 1;
            }
        }
    }
}

//Adiciona um item no sorteio depois de fazer as devidas ordenações
void adicionaSorteio(int vet[], int &tamanhoDaListaDeSorteio, int &sorteio) {
    naoRepetirListaSorteio(vet, tamanhoDaListaDeSorteio, sorteio);

    if(sorteio == -1) {
        return; // todas as 75 bolas ja sairam
    }

    cout<<endl;
    cout<<"O numero sorteado e: ";
    textcolor(6, 0);
    cout<<sorteio<<" ";
    textcolor(7, 0);

    vet[tamanhoDaListaDeSorteio] = sorteio;
    tamanhoDaListaDeSorteio++;

    ordernarSorteioBubbleSort(vet, tamanhoDaListaDeSorteio);
}

//Função que mostra a lista de sorteios em ordem crescente
void mostrarSorteio(int vet[], int tamanhoDaListaDeSorteio) {
    cout<<endl;
    cout<<"Numeros sorteados: ";
    for(int i = 0; i < tamanhoDaListaDeSorteio; i++) {
        cout<<vet[i]<<" ";
    }
}

//Função que retorna 1 se um item da cartela for marcado em cada sorteio e 0 caso não for marcado
int marcarBingo(int cartelaDoBingo[5][5], int sorteio) {
    int marcado = 0;
        for(int j = 0; j < 5; j++) {
            for(int k = 0; k < 5; k++) {
                if(cartelaDoBingo[j][k] == sorteio) {
                    marcado = 1;
                }
            }
        }
        return marcado;
}

//Função que retorna string para escrever nome
string inserirNome() {
    string nome;
    cout<<"Digite o seu nome na cartela: ";
    cin>>nome;

    return nome;
}

//Mensagem padrão para o vencedor
void ganhou(string nome, int identificador) {
    cout<<endl;
    cout<<"BINGOOOO!";
    cout<<endl;
    cout<<endl<<"PARABENS! o jogador(a) "<<nome<<" da cartela "<<identificador<<" e o(a) ganhador(a)!"<<endl<<endl;
}

int main()
{
    textcolor(7, 0);
    srand(static_cast<unsigned int>(time(0)));
    bool menu = true;

    string nomeUm;
    string nomeDois;
    string nomeTres;
    string nomeQuatro;
    string nomeCinco;

    //Função que identifica as cartelas em ordem crscente
    int identificadorCartelaUm = 1;
    int identificadorCartelaDois = 2;
    int identificadorCartelaTres = 3;
    int identificadorCartelaQuatro = 4;
    int identificadorCartelaCinco = 5;


    while(menu) {
        textcolor(7, 0);
        int marcadoUm = 0;
        int marcadoDois = 0;
        int marcadoTres = 0;
        int marcadoQuatro = 0;
        int marcadoCinco = 0;

        bool cartelasRepetidas = true;

        int marcadoUmTotal = 0;
        int marcadoDoisTotal = 0;
        int marcadoTresTotal = 0;
        int marcadoQuatroTotal = 0;
        int marcadoCincoTotal = 0;
        int opt;
        bool isRunning = true;
        int tamanhoDaListaDeSorteio = 0;
        cout << "+------------------------+" << endl;
        cout << "|     MENU PRINCIPAL     |" << endl;
        cout << "+------------------------+" << endl;
        cout << "|     OPCAO 0 - JOGAR    |"<< endl;
        cout << "|     OPCAO 1 - SOBRE    |"<< endl;
        cout << "|     OPCAO 2 - SAIR     |"<< endl;
        cout << "+------------------------+" << endl;
        cout<<endl;
        cin>>opt;

        // Sem esta checagem, com a entrada fechada o cin falha, opt mantem o
        // valor anterior e o menu se repete para sempre.
        if(cin.eof() || cin.fail()) {
            menu = false;
            cout<<endl<<"Ate a proxima!"<<endl;
            break;
        }

        if(opt == 2) {
            menu = false;
            cout<<endl;
            cout<<"Ate a proxima!";
            cout<<endl;
        }

        switch(opt) {
            case 0:
                (void)system("cls");
                int sorteio;
                int listaDeSorteios[75];

                int cartelaUm[5][5];
                int cartelaDois[5][5];
                int cartelaTres[5][5];
                int cartelaQuatro[5][5];
                int cartelaCinco[5][5];

                while(cartelasRepetidas) {
                    preencherCartela(cartelaUm);
                    preencherCartela(cartelaDois);
                    preencherCartela(cartelaTres);
                    preencherCartela(cartelaQuatro);
                    preencherCartela(cartelaCinco);

                    // Antes cada linha sobrescrevia o resultado da anterior, entao
                    // so o ultimo par contava, e apenas os pares vizinhos eram
                    // testados: duas cartelas iguais podiam passar. Agora todos os
                    // dez pares sao comparados, e qualquer um igual refaz o sorteio.
                    cartelasRepetidas =
                        compararCartelas(cartelaUm, cartelaDois)      ||
                        compararCartelas(cartelaUm, cartelaTres)      ||
                        compararCartelas(cartelaUm, cartelaQuatro)    ||
                        compararCartelas(cartelaUm, cartelaCinco)     ||
                        compararCartelas(cartelaDois, cartelaTres)    ||
                        compararCartelas(cartelaDois, cartelaQuatro)  ||
                        compararCartelas(cartelaDois, cartelaCinco)   ||
                        compararCartelas(cartelaTres, cartelaQuatro)  ||
                        compararCartelas(cartelaTres, cartelaCinco)   ||
                        compararCartelas(cartelaQuatro, cartelaCinco);
                }

                //Criar os nomes de cada cartela
                nomeUm = inserirNome();
                nomeDois = inserirNome();
                nomeTres = inserirNome();
                nomeQuatro = inserirNome();
                nomeCinco = inserirNome();

                while(isRunning) {
                    marcadoUm = 0;
                    marcadoDois = 0;
                    marcadoTres = 0;
                    marcadoQuatro = 0;
                    marcadoCinco = 0;
                    sorteio = pegarNumeroSorteado();

                    // pegarNumeroSorteado devolve -1 quando a entrada acabou.
                    // Antes o -1 seguia adiante e o jogo imprimia sorteios para
                    // sempre, sem nunca encerrar a partida.
                    if(sorteio == -1) {
                        cout<<endl<<"Entrada encerrada. Voltando ao menu."<<endl;
                        break;
                    }

                    adicionaSorteio(listaDeSorteios, tamanhoDaListaDeSorteio, sorteio);

                    if(sorteio == -1) {
                        cout<<endl<<"Todas as 75 bolas ja foram sorteadas."<<endl;
                        break;
                    }
                    mostrarSorteio(listaDeSorteios, tamanhoDaListaDeSorteio);
                    cout<<endl;

                    marcadoUm = marcarBingo(cartelaUm, sorteio);
                    marcadoDois = marcarBingo(cartelaDois, sorteio);
                    marcadoTres = marcarBingo(cartelaTres, sorteio);
                    marcadoQuatro = marcarBingo(cartelaQuatro, sorteio);
                    marcadoCinco = marcarBingo(cartelaCinco, sorteio);

                    if(marcadoUm == 1) {
                        marcadoUmTotal++;
                    }

                    if(marcadoDois == 1) {
                        marcadoDoisTotal++;
                    }

                    if(marcadoTres == 1) {
                        marcadoTresTotal++;
                    }

                    if(marcadoQuatro == 1) {
                        marcadoQuatroTotal++;
                    }

                    if(marcadoCinco == 1) {
                        marcadoCincoTotal++;
                    }

                    mostrarCartela(cartelaUm, listaDeSorteios, tamanhoDaListaDeSorteio);
                    mostrarCartela(cartelaDois, listaDeSorteios, tamanhoDaListaDeSorteio);
                    mostrarCartela(cartelaTres, listaDeSorteios, tamanhoDaListaDeSorteio);
                    mostrarCartela(cartelaQuatro, listaDeSorteios, tamanhoDaListaDeSorteio);
                    mostrarCartela(cartelaCinco, listaDeSorteios, tamanhoDaListaDeSorteio);

                    if(marcadoUmTotal == 25) {
                        ganhou(nomeUm, identificadorCartelaUm);
                        break;
                    }
                    if(marcadoDoisTotal == 25) {
                        ganhou(nomeDois, identificadorCartelaDois);
                        break;
                    }
                    if(marcadoTresTotal == 25) {
                        ganhou(nomeTres, identificadorCartelaTres);
                        break;
                    }
                    if(marcadoQuatroTotal == 25) {
                        ganhou(nomeQuatro, identificadorCartelaQuatro);
                        break;
                    }
                    if(marcadoCincoTotal == 25) {
                        ganhou(nomeCinco, identificadorCartelaCinco);
                        break;
                    }
                }
            break;

             case 1:
                cout<<endl;
                cout<<"INFORMACOES SOBRE O PROJETO"<<endl;
                cout<<endl;
                cout<<"Disciplina - Algoritmos e Programacao ||"<<endl
                    <<"Professor - Rafael Martins"<<endl
                    <<"Alunos - Miguel Pezzini Kuhr, Eduarda Mendes, Rafael Barbosa e Mariah Bork"<<endl
                    <<"Data - Setembro de 2024"<<endl<<endl;
            break;
        }
    }
    return 0;
}
