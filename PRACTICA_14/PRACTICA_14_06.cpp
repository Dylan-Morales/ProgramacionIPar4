// Materia: Programación I, Paralelo 4
// Autor: Dylan Ariel Morales Su 
// Fecha creación: 2/12/2026
// Número de ejercicio: 6

#include <iostream>
#include <windows.h>
#include <vector>

using namespace std;

bool sonIguales (vector<int> v1, vector<int> v2, int indice)
{
    if (indice < 0)
    {
        return true;
    }
    else if (v1[indice] != v2[indice])
    {
        return false;
    }
    else
    {
        return sonIguales(v1, v2, indice - 1);
    }
}

int main ()
{
    SetConsoleOutputCP(65001);
    system("cls");
    int cant1, cant2, valor;
    vector<int> v1, v2;

    cout << "Ingrese la cantidad de elementos del primer vector: ";
    cin >> cant1;
    for (int i = 0; i < cant1; i ++)
    {
        cout << "Vector 1 - Elemento " << i + 1 << ": ";
        cin >> valor;
        v1.push_back(valor);
    }

    cout << "Ingrese la cantidad de elementos del segundo vector: ";
    cin >> cant2;
    for (int i = 0; i < cant2; i ++)
    {
        cout << "Vector 2 - Elemento " << i + 1 << ": ";
        cin >> valor;
        v2.push_back(valor);
    }

    if (v1.size() != v2.size())
    {
        cout << "Los vectores NO son iguales (tienen diferente tamano)." << endl;
    }
    else
    {
        if (sonIguales(v1, v2, v1.size() - 1))
        {
            cout << "Los vectores SON iguales." << endl;
        }
        else
        {
            cout << "Los vectores NO son iguales." << endl;
        }
    }

    return 0;
}
