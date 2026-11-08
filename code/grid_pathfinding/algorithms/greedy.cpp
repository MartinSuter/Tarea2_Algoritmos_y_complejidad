#include <bits/stdc++.h>
#include "../path_result.h"

using namespace std;

void greedy(const vector<vector<int>>& types, const vector<vector<long long>>& values, PathResult& resultado, int& n, int& m, int& p, int fila, int columna, long long puntaje, int vidas, string camino){
    
    bool continuar = true;
    while(continuar){

        if(types[fila][columna] == 1){

            puntaje += values[fila][columna];

        } else if (types[fila][columna] == -1){

            puntaje -= p;
            vidas--;
        }

        if(fila == n-1 && columna == m-1) break;

        int aux1, aux2;
        if(fila == n - 1) aux1 = 0;
        else aux1 = types[fila + 1][columna];
        
        if(columna == m-1) aux2 = 0;
        else aux2 = types[fila][columna + 1];

        if(aux1 == 0 && aux2 == 0) return;
        if(vidas == 1){

            if((aux1 == -1 && aux2 == -1) || (aux1 == 0 && aux2 == -1) || (aux1 == -1 && aux2 == 0)) return;
            else if (aux1 == -1 && aux2 == 1){

                camino += "R";
                columna++;
            } else if (aux1 == 1 && aux2 == -1){

                camino += "D";
                fila++;
            } else if(aux1 == 1 && aux2 == 1){

                if(values[fila + 1][columna] > values[fila][columna + 1]){

                    camino += "D";
                    fila++;
                } else {

                    camino += "R";
                    columna++;
                }
            } else if(aux1 == 0 && aux2 == 1){

                camino += "R";
                columna++;
            } else {

                camino += "D";
                fila++;
            }
        }
        else{

            if(aux1 == 0){

                camino += "R";
                columna++;
            } else if(aux2 == 0){

                camino += "D";
                fila++;
            } else if(aux1 == -1 && aux2 == -1){

                camino += "R";
                columna++;
            } else if(aux1 == -1 && aux2 == 1){

                if(-p > values[fila][columna + 1]){

                    camino += "D";
                    fila++;
                } else{

                    camino += "R";
                    columna++;
                }
            } else if(aux1== 1 && aux2 == -1){

                if(-p < values[fila + 1][columna]){

                    camino += "D";
                    fila++;
                } else{

                    camino += "R";
                    columna++;
                }
            } else if(aux1 == 1 && aux2 == 1){

                if(values[fila + 1][columna] > values[fila][columna + 1]){

                    camino += "D";
                    fila++;
                } else{

                    camino += "R";
                    columna++;
                }
            }
        }

    }

    resultado.found = true;
    resultado.path = camino;
    resultado.remaining_lives = vidas;
    resultado.score = puntaje;
}

PathResult solveGreedy(int n, int m, int v, int p, const vector<vector<int>>& types, const vector<vector<long long>>& values){

    PathResult resultado{false, 0, "", v};
    greedy(types, values, resultado, n, m, p, 0, 0, resultado.score, v, resultado.path);
    return resultado;
}