// Materia: Programación I, Paralelo 4
// Autor: Dylan Ariel Morales Su 
// Fecha creación: 2/12/2026
// Número de ejercicio: 1

#include <iostream>
#include <windows.h>

using namespace std;

int sumarDigitos (int n)
{
    if (n == 0)
    {
        return 0;
    }
    else
    {
        return (n % 10) + sumarDigitos(n / 10);
    }
}

int main ()
{
    SetConsoleOutputCP(65001);
    system("cls");
    int numero;

    cout << "Ingrese un numero entero positivo: ";
    cin >> numero;

    cout << "La suma de los digitos es: " << sumarDigitos(numero) << endl;

    return 0;
}
