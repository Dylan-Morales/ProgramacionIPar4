// Materia: Programación I, Paralelo 4
// Autor: Dylan Ariel Morales Su 
// Fecha creación: 1/12/2026
// Número de ejercicio: 3

#include <iostream>
#include <fstream>
#include <windows.h>
#include <string>

using namespace std;

struct estudiantes
{
    string nombre;
    int edad;
    float promedio;
};

void registrarEstudiantes (string nombreArchivo)
{
    ofstream archivo;
    estudiantes est;
    int n;
    archivo.open(nombreArchivo);
    
    archivo << "========== LISTA ESTUDIANTES ==========" << endl;
    cout  << "Ingrese cuántos estudiantes desea registrar " << endl;
    cin >> n;
    while (n < 1)
    {
        cout << "ERROR. Ingrese al menos 1 estudiante" << endl;
        cin >> n;
    }

    system("cls");

    for (int i = 0; i < n; i ++)
    {
        cin.ignore(1000, '\n');
        cout << "Ingrese el nombre del estudiante " << i+1 << ":" << endl;
        getline(cin, est.nombre);
        cout << "Ingrese la edad del estudiante " << i+1  << ":" << endl;
        cin >> est.edad;
        while (est.edad < 1)
        {
            cout << "ERROR. El estudiante debe tener al menos un año de edad " << endl;
            cin >> est.edad;
        }

        cout << "Ingrese el promedio del estudiante " << endl;
        cin >> est.promedio;
        
        while (est.promedio < 0)
        {
            cout << "ERROR. El promedio del estudiante debe ser mayor a 0 " << endl;
            cin >> est.promedio;
        }

        archivo << "Nombre: \t" << est.nombre << endl;
        archivo << "Edad: \t\t" << est.edad << endl;
        archivo << "Promedio: \t" << est.promedio << endl;
        archivo << endl; 
    }
    archivo.close();
    system("pause");
}

void leerEstudiantes (string nombreArchivo)
{
    system("cls");
    string lineaDeTexto;
    ifstream archivo;
    archivo.open(nombreArchivo);
    while(!archivo.eof())
    {
        getline(archivo, lineaDeTexto);
        cout << lineaDeTexto << endl;
    }

    archivo.close();
}

int main ()
{
    SetConsoleOutputCP(65001);
    system("cls");
    string nombreArchivo = "estudiantes.txt";
    registrarEstudiantes (nombreArchivo);
    leerEstudiantes (nombreArchivo);
}