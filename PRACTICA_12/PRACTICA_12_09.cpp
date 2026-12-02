// Materia: Programación I, Paralelo 4
// Autor: Dylan Ariel Morales Su 
// Fecha creación: 1/12/2026
// Número de ejercicio: 9

#include <iostream>
#include <windows.h>
#include <fstream>
#include <string>

using namespace std;

void llenarDatos (string nombreArchivo)
{
    ofstream archivo;
    archivo.open(nombreArchivo);
    archivo << "Hola Mundo en C++" << endl;
    archivo << "Ejemplo con letras finales XYZ xyz" << endl;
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

void cifrarMensaje (string archivoEntrada, string archivoSalida)
{
    ifstream archivoLeer;
    ofstream archivoGuardar;
    string lineaDeTexto;

    archivoLeer.open(archivoEntrada);
    archivoGuardar.open(archivoSalida);

    while (getline(archivoLeer, lineaDeTexto))
    {
        for (int i = 0; i < lineaDeTexto.size(); i ++)
        {
            char letra = lineaDeTexto[i];

            if (letra >= 'A' && letra <= 'Z')
            {
                letra = letra + 3;
                if (letra > 'Z')
                {
                    letra = letra - 26;
                }
            }
            else if (letra >= 'a' && letra <= 'z')
            {
                letra = letra + 3;
                if (letra > 'z')
                {
                    letra = letra - 26;
                }
            }

            lineaDeTexto[i] = letra;
        }

        archivoGuardar << lineaDeTexto << endl;
    }

    archivoLeer.close();
    archivoGuardar.close();
}

int main ()
{
    SetConsoleOutputCP(65001);
    system("cls");
    string archivoEntrada = "mensaje.txt";
    string archivoSalida = "mensaje_cifrado.txt";

    llenarDatos (archivoEntrada);
    cout << "--- MENSAJE ORIGINAL ---" << endl;
    mostrarArchivo (archivoEntrada);

    cifrarMensaje (archivoEntrada, archivoSalida);
    cout << "--- MENSAJE CIFRADO ---" << endl;
    mostrarArchivo (archivoSalida);
}
