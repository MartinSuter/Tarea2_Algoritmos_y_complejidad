#include <bits/stdc++.h>
#include "../path_result.h"

using namespace std;

PathResult solveDP(int n, int m, int v, int p, const vector<vector<int>>& types, const vector<vector<long long>>& values){

    PathResult resultado{false, 0, "", 0};
    vector<vector<vector<long long>>> tabla(n, vector<vector<long long>> ( m, vector<long long>(v + 1, LLONG_MIN)));
    tabla[0][0][v] = values[0][0];
    for(int fila = 0; fila < n; fila++){

        for(int columna = 0; columna < m; columna++){

            if(fila == 0 && columna == 0) continue;
            if(types[fila][columna] == 0) continue;
            int vidasaux;

            for(int vidas = 1; vidas <= v; vidas++){

                long long mejor = LLONG_MIN;
                if(fila > 0){
                    
                    if(types[fila][columna] == 1){

                        if(tabla[fila - 1][columna][vidas] > mejor){

                            mejor = tabla[fila-1][columna][vidas];
                        }

                    } else if(types[fila][columna] == -1){

                        if(vidas == v) continue;
                        vidasaux = vidas + 1;
                        if(tabla[fila - 1][columna][vidasaux] > mejor){

                            mejor = tabla[fila - 1][columna][vidasaux];
                        }
                    }
                } 
                if(columna > 0){

                    if(types[fila][columna] == 1){

                        if(tabla[fila][columna - 1][vidas] > mejor){

                            mejor = tabla[fila][columna - 1][vidas];
                        }

                    } else if(types[fila][columna] == -1){

                        if(vidas == v) continue;
                        vidasaux= vidas + 1;
                        if(tabla[fila][columna - 1][vidasaux] > mejor){

                            mejor = tabla[fila][columna - 1][vidasaux];
                        }
                    }
                }

                if(types[fila][columna] == -1 && mejor != LLONG_MIN) mejor -= p;
                else if(types[fila][columna] == 1 && mejor != LLONG_MIN) mejor += values[fila][columna];
                tabla[fila][columna][vidas] = mejor;
            }
        }
    }
    long long mejor = LLONG_MIN;
    int vidas_finales = 0;
    for(int vidas = v; vidas > 0; vidas--){

        if(tabla[n-1][m-1][vidas] > mejor) {
            
            vidas_finales = vidas;
            mejor = tabla[n - 1][m - 1][vidas];
        }
    }

    if(mejor > LLONG_MIN){

        bool continuar = true;
        int fila = n-1, columna = m-1;
        string camino = "";
        int vidasaux = vidas_finales;
        while(continuar){

            if(fila > 0){

                if(types[fila][columna] == 1){

                    if((tabla[fila - 1][columna][vidasaux] != LLONG_MIN) && (tabla[fila - 1][columna][vidasaux] + values[fila][columna] == tabla[fila][columna][vidasaux])){

                        camino = "D" + camino;
                        fila--;
                    }
                }
                else{

                    if((tabla[fila - 1][columna][vidasaux + 1] != LLONG_MIN) && (tabla[fila - 1][columna][vidasaux + 1] - p == tabla[fila][columna][vidasaux])){

                        camino = "D" + camino;
                        fila--;
                        vidasaux++;
                    }
                }
            }
            if(columna > 0){

                if(types[fila][columna] == 1){

                    if((tabla[fila][columna - 1][vidasaux] != LLONG_MIN) && (tabla[fila][columna - 1][vidasaux] + values[fila][columna] == tabla[fila][columna][vidasaux])){

                        camino = "R" + camino;
                        columna--;
                    }
                }
                else{

                    if((tabla[fila][columna - 1][vidasaux + 1] != LLONG_MIN) && (tabla[fila][columna - 1][vidasaux + 1] - p == tabla[fila][columna][vidasaux])){

                        camino = "R" + camino;
                        columna--;
                        vidasaux++;
                    }
                }
            }

            if(fila == 0 && columna == 0) break;
        }
        resultado.found = true;
        resultado.path = camino;
        resultado.remaining_lives = vidas_finales;
        resultado.score = mejor;
    }

    return resultado;
}