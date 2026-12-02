// Materia: Programación I, Paralelo 4
// Autor: Dylan Ariel Morales Su 
// Fecha creación: 1/12/2026
// Número de ejercicio: 8

#include <iostream>
#include <windows.h>
#include <fstream>
#include <string>

using namespace std;

void llenarDatos (string nombreArchivo)
{
    ofstream archivo;
    archivo.open(nombreArchivo);
    archivo << "Hola mundo en C++" << endl;
    archivo << "Esta es una prueba de archivos" << endl;
    archivo << "Programacion basica" << endl;
    archivo.close();
}

void contarLineas (string nombreArchivo)
{
    ifstream archivo;
    int contador = 0;
    string lineaDeTexto;
    archivo.open(nombreArchivo);
    while (getline(archivo, lineaDeTexto))
    {
        contador += 1;
    }
    archivo.close();

    cout << "La cantidad de lineas en el texto fue de: " << contador << " lineas " << endl;
}

void contarPalabras (string nombreArchivo) 
{
    ifstream archivo;
    int contador = 0; 
    archivo.open(nombreArchivo);
    string lineaDeTexto;
    while (!archivo.eof())
    {
        getline (archivo, lineaDeTexto);
        for (int i = 0; i < lineaDeTexto.size(); i ++)
        {
            if (i == 0 && lineaDeTexto[i] != ' ')
            {
                contador += 1;
            }
            else if (lineaDeTexto[i] != ' ' && lineaDeTexto[i-1] == ' ')
            {
                contador += 1;
            } 
        }
    }
    archivo.close();

    cout << "La cantidad de palabras en el texto fue de: " << contador << " palabras " << endl; 
}

void contarCaracteres (string nombreArchivo)
{
    ifstream archivo;
    int contador = 0;
    string lineaDeTexto;
    archivo.open(nombreArchivo);
    while (getline(archivo, lineaDeTexto))
    {
        contador += lineaDeTexto.size();
    }
    archivo.close();

    cout << "La cantidad de caracteres en el texto fue de: " << contador << " caracteres " << endl;
}

int main ()
{
    SetConsoleOutputCP(65001);
    system("cls");
    string nombreArchivo = "documento.txt";

    llenarDatos (nombreArchivo);
    contarLineas (nombreArchivo);
    contarPalabras (nombreArchivo);
    contarCaracteres (nombreArchivo);
}
