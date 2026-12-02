// Materia: Programación I, Paralelo 4
// Autor: Dylan Ariel Morales Su 
// Fecha creación: 1/12/2026
// Número de ejercicio: 4

#include <iostream>
#include <windows.h>
#include <fstream>

#include <string>

using namespace std;

void llenarDatos (string nombreArchivo)
{
    string texto;
    ofstream archivo;
    cout << "Ingrese cualquier dato que quiera " << endl;
    getline (cin, texto);
    archivo.open(nombreArchivo);
    archivo << texto;
    archivo.close();
    system("pause");
}

void buscarfrase (string nombreArchivo)
{
    system("cls");
    string frase, lineaDeTexto;
    ifstream archivo;
    int contador = 0;
    cout << "Ingrese la frase que desea buscar " << endl;
    getline(cin, frase);
    archivo.open(nombreArchivo);
    if (!frase.empty())
    {
        while (getline (archivo, lineaDeTexto)) // RECOMENDACION DE LA IA USAR ESTO EN VEZ DE !archivo.eof()
        {
            int pos = lineaDeTexto.find(frase, 0);
            while (pos != -1)
            {
                contador += 1;
                pos = lineaDeTexto.find(frase, pos + frase.size());
            }
        }
        cout << "La frase: " << frase << " se repite: " << contador << " veces " << endl;
    }
    else
        cout << "Usted no ha ingresado nada" << endl;
    archivo.close();

}

int main ()
{
    SetConsoleOutputCP(65001);
    system("cls");
    string nombreArchivo = "datos.txt";
    llenarDatos (nombreArchivo);
    buscarfrase (nombreArchivo);

}


