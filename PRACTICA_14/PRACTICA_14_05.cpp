// Materia: Programación I, Paralelo 4
// Autor: Dylan Ariel Morales Su 
// Fecha creación: 2/12/2026
// Número de ejercicio: 5

#include <iostream>
#include <windows.h>
#include <vector>

using namespace std;

int sumarVector (vector<int> numeros, int indice)
{
    if (indice < 0)
    {
        return 0;
    }
    else
    {
        return numeros[indice] + sumarVector(numeros, indice - 1);
    }
}

int main ()
{
    SetConsoleOutputCP(65001);
    system("cls");
    int cantidad, valor;
    vector<int> numeros;

    cout << "Ingrese la cantidad de elementos del vector: ";
    cin >> cantidad;

    for (int i = 0; i < cantidad; i ++)
    {
        cout << "Ingrese el elemento " << i + 1 << ": ";
        cin >> valor;
        numeros.push_back(valor);
    }

    cout << "La suma de los elementos del vector es: " << sumarVector(numeros, numeros.size() - 1) << endl;

    return 0;
}
