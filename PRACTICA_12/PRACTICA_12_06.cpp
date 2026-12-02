// Materia: Programación I, Paralelo 4
// Autor: Dylan Ariel Morales Su 
// Fecha creación: 1/12/2026
// Número de ejercicio: 6

#include <iostream>
#include <windows.h>
#include <fstream>
#include <string>

using namespace std;

void llenarTemperaturas (string nombreArchivo)
{
    ofstream archivo;
    archivo.open(nombreArchivo);
    archivo << "Madrid " << 32.5 << endl;
    archivo << "Barcelona " << 28.3 << endl;
    archivo << "Sevilla " << 34.2 << endl;
    archivo << "Valencia " << 31.0 << endl;
    archivo << "Bilbao " << 24.5 << endl;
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

void filtrarTemperaturas (string archivoEntrada, string archivoSalida)
{
    ifstream archivoLeer;
    ofstream archivoGuardar;
    string ciudad;
    double temperatura, limiteN;

    cout << "Ingrese la temperatura minima N para filtrar: " << endl;
    cin >> limiteN;

    archivoLeer.open(archivoEntrada);
    archivoGuardar.open(archivoSalida);

    while (archivoLeer >> ciudad >> temperatura)
    {
        if (temperatura > limiteN)
        {
            archivoGuardar << ciudad << " " << temperatura << endl;
        }
    }

    archivoLeer.close();
    archivoGuardar.close();
    cout << "Archivo " << archivoSalida << " generado correctamente." << endl << endl;
}

int main ()
{
    SetConsoleOutputCP(65001);
    system("cls");
    string archivoEntrada = "temperaturas.txt";
    string archivoSalida = "altas_temperaturas.txt";

    llenarTemperaturas (archivoEntrada);
    cout << "--- TEMPERATURAS REGISTRADAS ---" << endl;
    mostrarArchivo (archivoEntrada);

    filtrarTemperaturas (archivoEntrada, archivoSalida);

    system("pause");
    system("cls");
    cout << "--- ALTAS TEMPERATURAS ---" << endl;
    mostrarArchivo (archivoSalida);
}
