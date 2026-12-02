// Materia: Programación I, Paralelo 4
// Autor: Dylan Ariel Morales Su 
// Fecha creación: 1/12/2026
// Número de ejercicio: 1

#include <iostream>
#include <fstream>
#include <windows.h>
#include <string>

using namespace std;

void pedirDatos (string nombreArchivo)
{
    int n;
    string nombre;
    ofstream archivo;
    archivo.open(nombreArchivo);
    cout << "Ingrese cuántos nombres desea ingresar en una lista: " << endl;
    cin >> n;
    
    while (n < 1)
    {   
        cout << "Ingrese al meno un nombre " << endl;
        cin >> n;
    }

    cin.ignore();

    for (int i = 0; i < n; i ++)
    {
        cout << "Ingrese el nombre " << i+1 << ":" << endl;
        getline(cin, nombre);
        archivo << nombre << endl;
    }

    archivo.close();
    
    system("pause");
}

void mostrarArchivo (string nombreArchivo)
{
    system("cls");
    ifstream archivo;
    archivo.open(nombreArchivo);
    string lineaDeTexto;
    cout << "Nombres ingresados: " << endl;
    while (!archivo.eof())
    {
        getline (archivo, lineaDeTexto);
        cout << lineaDeTexto << endl;
    }

    archivo.close();
}

int main ()
{   
    SetConsoleOutputCP(65001);
    system("cls");
    string nombreArchivo = "nombres.txt";
    pedirDatos (nombreArchivo);
    mostrarArchivo (nombreArchivo);
}