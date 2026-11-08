#include <bits/stdc++.h>
#include "../path_result.h"

using namespace std;

void backtracking(const vector<vector<int>>& types, const vector<vector<long long>>& values, int&  P, int vidas, long long puntaje, string camino, int fila, int columna, int& N, int& M, PathResult&  resultado){

    if(types[fila][columna] == -1){

        vidas--;
        puntaje -= P;
        if(vidas == 0) return;
    }
    else if(types[fila][columna] == 1){

        puntaje += values[fila][columna];
    }
    if(fila == N - 1 && columna == M - 1){

        if(!resultado.found || resultado.score < puntaje){

            resultado.found = true;
            resultado.path = camino;
            resultado.remaining_lives = vidas;
            resultado.score = puntaje;
        }

        return;
    }

    if(fila < N -1 && types[fila + 1][columna] != 0){

        backtracking(types, values, P, vidas, puntaje, camino + "D", fila + 1, columna, N, M, resultado);
    }
    if(columna < M - 1 && types[fila][columna + 1] != 0){

        backtracking(types, values, P, vidas, puntaje, camino + "R", fila, columna + 1, N, M, resultado);
    }
}

PathResult solveBruteForce(int n, int m, int v, int p, const vector<vector<int>>& types, const vector<vector<long long>>& values){

    PathResult resultado{false, 0, "", v};
    int fila = 0, columna = 0;
    backtracking(types, values, p, resultado.remaining_lives, resultado.score, resultado.path, fila, columna, n, m, resultado);
    return resultado;
}