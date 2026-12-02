// Materia: Programación I, Paralelo 4
// Autor: Dylan Ariel Morales Su 
// Fecha creación: 2/12/2026
// Número de ejercicio: 3

#include <iostream>
#include <windows.h>

using namespace std;

int fibonacci (int n)
{
    if (n == 0)
    {
        return 0;
    }
    else if (n == 1)
    {
        return 1;
    }
    else
    {
        return fibonacci(n - 1) + fibonacci(n - 2);
    }
}

int main ()
{
    SetConsoleOutputCP(65001);
    system("cls");
    int posicion;

    cout << "Ingrese la posicion (n) en la secuencia de Fibonacci: ";
    cin >> posicion;

    cout << "El numero de Fibonacci en la posicion " << posicion << " es: " << fibonacci(posicion) << endl;

    return 0;
}
