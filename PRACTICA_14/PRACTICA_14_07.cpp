// Materia: Programación I, Paralelo 4
// Autor: Dylan Ariel Morales Su 
// Fecha creación: 2/12/2026
// Número de ejercicio: 7

#include <iostream>
#include <windows.h>

using namespace std;

int funcionQ (int n)
{
    if (n == 1)
    {
        return 1;
    }
    else
    {
        return (n * n) + funcionQ(n - 1);
    }
}

int main ()
{
    SetConsoleOutputCP(65001);
    system("cls");
    int n;

    cout << "Ingrese el valor de n: ";
    cin >> n;

    cout << "El resultado de Q(" << n << ") es: " << funcionQ(n) << endl;

    return 0;
}
