// Materia: Programación I, Paralelo 4
// Autor: Dylan Ariel Morales Su 
// Fecha creación: 2/12/2026
// Número de ejercicio: 2

#include <iostream>
#include <windows.h>

using namespace std;

int potencia (int a, int n)
{
    if (n == 0)
    {
        return 1;
    }
    else
    {
        return a * potencia(a, n - 1);
    }
}

int main ()
{
    SetConsoleOutputCP(65001);
    system("cls");
    int base, exponente;

    cout << "Ingrese la base (a): ";
    cin >> base;
    cout << "Ingrese el exponente (n): ";
    cin >> exponente;

    cout << "El resultado de " << base << "^" << exponente << " es: " << potencia(base, exponente) << endl;

    return 0;
}
