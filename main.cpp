#include <iostream>
#include <cstdlib> // genera numeros random
#include <ctime>   // genera numeros en tiempo real

using namespace std;

int main() {
    int m, n;
    cout << "\nIngresa el numero de filas (m): ";
    cin >> m;
    cout << "Ingresa el numero de columnas (n): ";
    cin >> n;

    srand(time(0)); // Semilla para los números aleatorios

    int matriz[m][n];

    // Llenar la matriz con valores aleatorios (0 a 99)
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            matriz[i][j] = rand() % 100;
        }
    }

    // Mostrar la matriz
    cout << endl << "Matriz generada:" << endl;
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cout << matriz[i][j] << "\t";
        }
        cout << endl;
    }
    cout << endl;
    return 0;
}
