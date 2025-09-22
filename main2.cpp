#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

const int MAX_FILAS = 100;
const int MAX_COLUMNAS = 100;

int main() {
    ifstream archivo("matrices.csv");
    if (!archivo.is_open()) {
        cerr << "Error: no se pudo abrir el archivo matrices.csv\n";
        return 1;
    }

    double A[MAX_FILAS][MAX_COLUMNAS];
    double B[MAX_FILAS][MAX_COLUMNAS];
    double C[MAX_FILAS][MAX_COLUMNAS]; // matriz resultado
    int filasA = 0, columnasA = 0;
    int filasB = 0, columnasB = 0;

    bool leyendoA = true; // true = primera matriz, false = segunda

    string linea;
    while (getline(archivo, linea)) {
        // eliminar espacios al inicio y final
        linea.erase(0, linea.find_first_not_of(" \t\r\n"));
        linea.erase(linea.find_last_not_of(" \t\r\n") + 1);

        // línea vacía indica cambio de matriz
        if (linea.empty()) {
            leyendoA = false;
            continue;
        }

        stringstream ss(linea);
        string cell;
        int col = 0;

        while (getline(ss, cell, ',')) {
            // eliminar espacios alrededor
            cell.erase(0, cell.find_first_not_of(" \t\r\n"));
            cell.erase(cell.find_last_not_of(" \t\r\n") + 1);

            if (!cell.empty()) {
                double num = stod(cell);
                if (leyendoA) A[filasA][col] = num;
                else B[filasB][col] = num;
                col++;
            }
        }
        if (leyendoA) {
            columnasA = col;
            filasA++;
        } else {
            columnasB = col;
            filasB++;
        }
    }

    archivo.close();

    // Mostrar matriz A
    cout << "Matriz A:\n";
    for (int i = 0; i < filasA; i++) {
        for (int j = 0; j < columnasA; j++) cout << A[i][j] << "\t";
        cout << endl;
    }

    // Mostrar matriz B
    cout << "\nMatriz B:\n";
    for (int i = 0; i < filasB; i++) {
        for (int j = 0; j < columnasB; j++) cout << B[i][j] << "\t";
        cout << endl;
    }

    // Multiplicación A x B -> C
    if (columnasA != filasB) {
        cout << "\nNo se puede multiplicar A x B: columnasA != filasB\n";
        return 1;
    }

    // Inicializar C con ceros
    for (int i = 0; i < filasA; i++)
        for (int j = 0; j < columnasB; j++)
            C[i][j] = 0;

    // Multiplicar
    for (int i = 0; i < filasA; i++) {
        for (int j = 0; j < columnasB; j++) {
            for (int k = 0; k < columnasA; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }

    // Mostrar matriz C
    cout << "\nMatriz C = A x B:\n";
    for (int i = 0; i < filasA; i++) {
        for (int j = 0; j < columnasB; j++) cout << C[i][j] << "\t";
        cout << endl;
    }

    return 0;
}
