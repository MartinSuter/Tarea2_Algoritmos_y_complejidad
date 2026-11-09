// INF-221, Tarea 2, semestre 2026-2.
// Fuentes: enunciado de la Tarea 2. Programa principal desarrollado con apoyo de Codex (OpenAI).
// Cada algoritmo se ejecuta en un proceso separado para medir su pico de memoria en Linux.

#include <algorithm>
#include <cerrno>
#include <filesystem>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>
#include <stdexcept>
#include <sys/resource.h>
#include <sys/wait.h>
#include <unistd.h>
#include "path_result.h"

using namespace std;
namespace archivos = std::filesystem;

// Firmas de los algoritmos definidos en algorithms/
PathResult solveBruteForce(int n, int m, int v, int p,
                          const std::vector<std::vector<int>>& types,
                          const std::vector<std::vector<long long>>& values);

PathResult solveDP(int n, int m, int v, int p,
                   const std::vector<std::vector<int>>& types,
                   const std::vector<std::vector<long long>>& values);

PathResult solveGreedy(int n, int m, int v, int p,
                       const std::vector<std::vector<int>>& types,
                       const std::vector<std::vector<long long>>& values);

struct Grilla {
    int n, m, v, p;
    vector<vector<int>> types;
    vector<vector<long long>> values;
};

struct Medicion {
    bool encontro;
    long long puntaje;
    double tiempoMicrosegundos;
    long memoriaKiB;
};

using Algoritmo = decltype(&solveDP);

Grilla leerGrilla(const archivos::path& rutaEntrada){

    ifstream entrada(rutaEntrada);
    if(!entrada) throw runtime_error("No se pudo abrir " + rutaEntrada.string());

    Grilla grilla;
    if(!(entrada >> grilla.n >> grilla.m >> grilla.v >> grilla.p) ||
       grilla.n <= 0 || grilla.m <= 0 || grilla.v <= 0 || grilla.p <= 0){

        throw runtime_error("Encabezado inválido en " + rutaEntrada.string());
    }

    grilla.types.assign(grilla.n, vector<int>(grilla.m));
    grilla.values.assign(grilla.n, vector<long long>(grilla.m));

    for(auto& fila : grilla.types){
        for(int& tipo : fila){
            if(!(entrada >> tipo) || tipo < -1 || tipo > 1){
                throw runtime_error("Matriz de tipos inválida en " + rutaEntrada.string());
            }
        }
    }

    for(auto& fila : grilla.values){
        for(long long& valor : fila){
            if(!(entrada >> valor)){
                throw runtime_error("Matriz de valores incompleta en " + rutaEntrada.string());
            }
        }
    }

    if(grilla.types.front().front() != 1 || grilla.types.back().back() != 1){
        throw runtime_error("El inicio y la meta deben ser normales en " + rutaEntrada.string());
    }

    return grilla;
}

Medicion ejecutarAlgoritmo(Algoritmo algoritmo, const Grilla& grilla, const archivos::path& rutaSalida){

    int canalMedicion[2];
    if(pipe(canalMedicion) == -1) throw runtime_error("No se pudo crear el canal de medición");

    pid_t proceso = fork();
    if(proceso == -1){
        close(canalMedicion[0]);
        close(canalMedicion[1]);
        throw runtime_error("No se pudo iniciar el proceso del algoritmo");
    }

    if(proceso == 0){

        close(canalMedicion[0]);
        auto inicio = chrono::steady_clock::now();
        PathResult resultado = algoritmo(grilla.n, grilla.m, grilla.v, grilla.p, grilla.types, grilla.values);
        auto termino = chrono::steady_clock::now();
        double tiempo = chrono::duration<double, micro>(termino - inicio).count();

        ofstream salida(rutaSalida);
        if(resultado.found){
            salida << resultado.score << '\n' << resultado.path << '\n' << resultado.remaining_lives << '\n';
        }
        else{
            salida << "SIN SOLUCION\n";
        }
        salida.close();
        if(!salida) _exit(1);

        Medicion medicion{resultado.found, resultado.score, tiempo, 0};
        ssize_t bytesEscritos = write(canalMedicion[1], &medicion, sizeof(medicion));
        close(canalMedicion[1]);
        _exit(bytesEscritos == sizeof(medicion) ? 0 : 1);
    }

    // El proceso principal recoge el pico de memoria y lee el resumen del resultado.
    close(canalMedicion[1]);
    int estado;
    rusage recursos{};
    pid_t procesoTerminado;
    do {
        procesoTerminado = wait4(proceso, &estado, 0, &recursos);
    } while(procesoTerminado == -1 && errno == EINTR);

    Medicion medicion{};
    ssize_t bytesLeidos = read(canalMedicion[0], &medicion, sizeof(medicion));
    close(canalMedicion[0]);

    if(procesoTerminado == -1 || !WIFEXITED(estado) || WEXITSTATUS(estado) != 0 ||
       bytesLeidos != sizeof(medicion)){

        throw runtime_error("Falló la ejecución o la escritura de " + rutaSalida.string());
    }

    medicion.memoriaKiB = recursos.ru_maxrss;
    return medicion;
}

void registrarMedicion(ofstream& archivo, const string& instancia, const Grilla& grilla,
                       const string& nombreAlgoritmo, const Medicion& medicion){

    archivo << instancia << ',' << grilla.n << ',' << grilla.m << ',' << grilla.v << ',' << grilla.p
            << ',' << nombreAlgoritmo << ',' << (medicion.encontro ? "OK" : "SIN SOLUCION")
            << ',' << medicion.tiempoMicrosegundos << ',' << medicion.memoriaKiB << ',';

    if(medicion.encontro) archivo << medicion.puntaje;
    archivo << ',';
}

void procesarInstancia(const archivos::path& rutaEntrada, const archivos::path& carpetaSalida,
                       ofstream& archivoMediciones){

    Grilla grilla = leerGrilla(rutaEntrada);
    string instancia = rutaEntrada.stem().string();
    auto rutaDP = carpetaSalida / (instancia + "_dp_out.txt");
    auto rutaGreedy = carpetaSalida / (instancia + "_greedy_out.txt");

    Medicion medicionDP = ejecutarAlgoritmo(solveDP, grilla, rutaDP);
    Medicion medicionGreedy = ejecutarAlgoritmo(solveGreedy, grilla, rutaGreedy);

    if(static_cast<long long>(grilla.n) + grilla.m <= 32){

        auto rutaFuerzaBruta = carpetaSalida / (instancia + "_bruteforce_out.txt");
        Medicion medicionFuerzaBruta = ejecutarAlgoritmo(solveBruteForce, grilla, rutaFuerzaBruta);

        if(medicionFuerzaBruta.encontro != medicionDP.encontro ||
           (medicionDP.encontro && medicionFuerzaBruta.puntaje != medicionDP.puntaje)){

            throw runtime_error("Fuerza bruta y DP discrepan en " + instancia);
        }

        registrarMedicion(archivoMediciones, instancia, grilla, "bruteforce", medicionFuerzaBruta);
        archivoMediciones << '\n';
    }

    registrarMedicion(archivoMediciones, instancia, grilla, "dp", medicionDP);
    archivoMediciones << '\n';
    registrarMedicion(archivoMediciones, instancia, grilla, "greedy", medicionGreedy);

    if(medicionGreedy.encontro && medicionDP.encontro){
        archivoMediciones << medicionDP.puntaje - medicionGreedy.puntaje;
    }
    archivoMediciones << '\n';
}

int main(int argc, char* argv[]){

    if(argc > 2){
        cerr << "Uso: " << argv[0] << " [ruta_de_la_grilla]\n";
        return 1;
    }

    try {
        vector<archivos::path> rutasEntrada;
        if(argc == 2){
            rutasEntrada.emplace_back(argv[1]);
        }
        else{
            for(const auto& entrada : archivos::directory_iterator("data/grid_input")){
                if(entrada.is_regular_file() && entrada.path().extension() == ".txt"){
                    rutasEntrada.push_back(entrada.path());
                }
            }
            sort(rutasEntrada.begin(), rutasEntrada.end());
        }

        if(rutasEntrada.empty()) throw runtime_error("No hay archivos .txt en data/grid_input");

        archivos::path carpetaSalida = "data/grid_output";
        archivos::path carpetaMediciones = "data/measurements";
        archivos::create_directories(carpetaSalida);
        archivos::create_directories(carpetaMediciones);

        ofstream archivoMediciones(carpetaMediciones / "mediciones.csv");
        if(!archivoMediciones) throw runtime_error("No se pudo abrir el archivo de mediciones");
        archivoMediciones << "instancia,n,m,v,p,algoritmo,estado,tiempo_us,memoria_kib,puntaje,brecha\n";

        for(const auto& rutaEntrada : rutasEntrada){
            procesarInstancia(rutaEntrada, carpetaSalida, archivoMediciones);
        }

        archivoMediciones.close();
        if(!archivoMediciones) throw runtime_error("No se pudieron guardar las mediciones");

        cout << "Instancias procesadas: " << rutasEntrada.size() << '\n';
    }
    catch(const exception& error){
        cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
