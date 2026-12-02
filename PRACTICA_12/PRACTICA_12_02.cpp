// Materia: Programación I, Paralelo 4
// Autor: Dylan Ariel Morales Su 
// Fecha creación: 1/12/2026
// Número de ejercicio: 2

#include <iostream>
#include <fstream>
#include <windows.h>
#include <string>

using namespace std;

void escribirTexto (string nombreArchivo)
{
    ofstream archivo;
    archivo.open(nombreArchivo);
    string texto; 
    cout << "Ingrese cualquier texto para detectar cuantas palabras tiene " << endl; 
    getline(cin, texto);
    archivo << texto;

    archivo.close();
    system ("pause");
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

int main ()
{
    SetConsoleOutputCP(65001);
    system("cls");
    string nombreArchivo = "texto.txt";
    escribirTexto (nombreArchivo);
    contarPalabras (nombreArchivo);
}