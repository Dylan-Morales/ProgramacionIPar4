// Materia: Programación I, Paralelo 4
// Autor: Dylan Ariel Morales Su 
// Fecha creación: 1/12/2026
// Número de ejercicio: 7

#include <iostream>
#include <windows.h>
#include <fstream>
#include <string>

using namespace std;

void llenarCalificaciones (string nombreArchivo)
{
    ofstream archivo;
    archivo.open(nombreArchivo);
    archivo << "Juan 7.5 8.0 9.5 6.5" << endl;
    archivo << "Ana 8.0 7.5 9.0 8.5" << endl;
    archivo << "Luis 6.0 6.5 7.0 5.5" << endl;
    archivo.close();
}

void mostrarArchivo (string nombreArchivo)
{
    ifstream archivo;
    string lineaDeTexto;
    archivo.open(nombreArchivo);
    while (getline(archivo, lineaDeTexto))
    {
        cout << lineaDeTexto << endl;
    }
    archivo.close();
    cout << endl;
}

void calcularPromedios (string archivoEntrada, string archivoSalida)
{
    ifstream archivoLeer;
    ofstream archivoGuardar;
    string nombre;
    double n1, n2, n3, n4, promedio;

    archivoLeer.open(archivoEntrada);
    archivoGuardar.open(archivoSalida);

    while (archivoLeer >> nombre >> n1 >> n2 >> n3 >> n4)
    {
        promedio = (n1 + n2 + n3 + n4) / 4.0;
        archivoGuardar << nombre << " " << promedio << endl;
    }

    archivoLeer.close();
    archivoGuardar.close();
    cout << "Archivo " << archivoSalida << " generado correctamente." << endl << endl;
}

int main ()
{
    SetConsoleOutputCP(65001);
    system("cls");
    string archivoEntrada = "calificaciones.txt";
    string archivoSalida = "promedios.txt";

    llenarCalificaciones (archivoEntrada);
    cout << "--- CALIFICACIONES ---" << endl;
    mostrarArchivo (archivoEntrada);

    calcularPromedios (archivoEntrada, archivoSalida);

    system("pause");
    system("cls");
    cout << "--- PROMEDIOS ---" << endl;
    mostrarArchivo (archivoSalida);
}
