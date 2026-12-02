// Materia: Programación I, Paralelo 4
// Autor: Dylan Ariel Morales Su 
// Fecha creación: 2/12/2026
// Número de ejercicio: 8

#include <iostream>
#include <windows.h>

using namespace std;

void conjeturaUllman (int n)
{
    cout << n << " ";
    if (n == 1)
    {
        return;
    }
    else if (n % 2 == 0)
    {
        conjeturaUllman(n / 2);
    }
    else
    {
        conjeturaUllman((n * 3) + 1);
    }
}

int main ()
{
    SetConsoleOutputCP(65001);
    system("cls");
    int n;

    cout << "Ingrese un numero entero mayor a 1: ";
    cin >> n;

    if (n > 1)
    {
        conjeturaUllman(n);
        cout << endl;
    }
    else
    {
        cout << "El numero debe ser mayor a 1." << endl;
    }

    return 0;
}
