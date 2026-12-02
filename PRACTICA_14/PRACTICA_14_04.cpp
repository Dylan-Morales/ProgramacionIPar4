// Materia: Programación I, Paralelo 4
// Autor: Dylan Ariel Morales Su 
// Fecha creación: 2/12/2026
// Número de ejercicio: 4

#include <iostream>
#include <windows.h>

using namespace std;

int mcd (int a, int b)
{
    if (b == 0)
    {
        return a;
    }
    else
    {
        return mcd(b, a % b);
    }
}

int main ()
{
    SetConsoleOutputCP(65001);
    system("cls");
    int num1, num2;

    cout << "Ingrese el primer numero entero: ";
    cin >> num1;
    cout << "Ingrese el segundo numero entero: ";
    cin >> num2;

    cout << "El Maximo Comun Divisor es: " << mcd(num1, num2) << endl;

    return 0;
}
