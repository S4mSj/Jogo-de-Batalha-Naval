#include <iostream>
using namespace std;

const int TAM = 10;
const int TAM_HAB = 5;

// Inicializa tabuleiro com água
void inicializarTabuleiro(int tab[TAM][TAM])
{
    for(int i = 0; i < TAM; i++)
        for(int j = 0; j < TAM; j++)
            tab[i][j] = 0;
}

// Exibe tabuleiro
void exibirTabuleiro(int tab[TAM][TAM])
{
    cout << "\nTABULEIRO FINAL:\n\n";

    for(int i = 0; i < TAM; i++)
    {
        for(int j = 0; j < TAM; j++)
        {
            cout << tab[i][j] << " ";
        }
        cout << endl;
    }
}

// Posicionar navio horizontal
void navioHorizontal(int tab[TAM][TAM], int lin, int col)
{
    for(int i = 0; i < 3; i++)
        tab[lin][col+i] = 3;
}

// Posicionar navio vertical
void navioVertical(int tab[TAM][TAM], int lin, int col)
{
    for(int i = 0; i < 3; i++)
        tab[lin+i][col] = 3;
}

// Criar habilidade CONE
void criarCone(int hab[TAM_HAB][TAM_HAB])
{
    int centro = TAM_HAB/2;

    for(int i = 0; i < TAM_HAB; i++)
    {
        for(int j = 0; j < TAM_HAB; j++)
        {
            if(j >= centro - i && j <= centro + i)
                hab[i][j] = 1;
            else
                hab[i][j] = 0;
        }
    }
}

// Criar habilidade CRUZ
void criarCruz(int hab[TAM_HAB][TAM_HAB])
{
    int centro = TAM_HAB/2;

    for(int i = 0; i < TAM_HAB; i++)
    {
        for(int j = 0; j < TAM_HAB; j++)
        {
            if(i == centro || j == centro)
                hab[i][j] = 1;
            else
                hab[i][j] = 0;
        }
    }
}

// Criar habilidade OCTAEDRO (losango)
void criarOctaedro(int hab[TAM_HAB][TAM_HAB])
{
    int centro = TAM_HAB/2;

    for(int i = 0; i < TAM_HAB; i++)
    {
        for(int j = 0; j < TAM_HAB; j++)
        {
            if(abs(i-centro) + abs(j-centro) <= centro)
                hab[i][j] = 1;
            else
                hab[i][j] = 0;
        }
    }
}

// Aplicar habilidade no tabuleiro
void aplicarHabilidade(int tab[TAM][TAM], int hab[TAM_HAB][TAM_HAB], int origemLin, int origemCol)
{
    int offset = TAM_HAB/2;

    for(int i = 0; i < TAM_HAB; i++)
    {
        for(int j = 0; j < TAM_HAB; j++)
        {
            int lin = origemLin + i - offset;
            int col = origemCol + j - offset;

            if(lin >= 0 && lin < TAM && col >= 0 && col < TAM)
            {
                if(hab[i][j] == 1 && tab[lin][col] == 0)
                {
                    tab[lin][col] = 5;
                }
            }
        }
    }
}

int main()
{
    int tabuleiro[TAM][TAM];

    int cone[TAM_HAB][TAM_HAB];
    int cruz[TAM_HAB][TAM_HAB];
    int octaedro[TAM_HAB][TAM_HAB];

    inicializarTabuleiro(tabuleiro);

    // Posicionar navios
    navioHorizontal(tabuleiro, 1, 1);
    navioVertical(tabuleiro, 5, 7);

    // Criar habilidades
    criarCone(cone);
    criarCruz(cruz);
    criarOctaedro(octaedro);

    // Aplicar habilidades
    aplicarHabilidade(tabuleiro, cone, 2, 7);
    aplicarHabilidade(tabuleiro, cruz, 7, 2);
    aplicarHabilidade(tabuleiro, octaedro, 6, 6);

    // Mostrar resultado
    exibirTabuleiro(tabuleiro);

    return 0;
}
