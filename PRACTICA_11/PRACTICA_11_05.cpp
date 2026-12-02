// Materia: Programación I, Paralelo 4
// Autor: Dylan Ariel Morales Su
// Carrera del estudiante: Ing. De Sistemas
// Fecha creación: 04/11/2026

#include <iostream>
#include <windows.h>
#include <vector>
using namespace std;

struct cancion
{
    char titulo[100];
    char artista[100];
    int duracionSegundos;
};

void rellenarDatos(vector<cancion> &canciones)
{
    cancion can;
    int n;
    cout << "Ingrese cuántas canciones quiere meter en su playlist: " << endl;
    cin >> n;

    while (n < 1)
    {
        cout << "Ingrese un número mayor a 0 " << endl;
        cin >> n;
    }
    cin.ignore();
    system("cls");

    for (int i = 0; i < n; i++)
    {
        cout << "Ingrese el nombre de la canción " << i + 1 << ":" << endl;
        cin.getline(can.titulo, 100);

        cout << "Ingrese el artista de la canción " << i + 1 << ":" << endl;
        cin.getline(can.artista, 100);

        cout << "Ingrese la duración de la canción (segundos) " << i + 1 << ":" << endl;
        cin >> can.duracionSegundos;
        while (can.duracionSegundos <= 0)
        {
            cout << "ERROR. Ingrese una duración mayor a 0 " << endl;
            cin >> can.duracionSegundos;
        }
        cin.ignore();

        canciones.push_back(can);
    }

    system("pause");
}

void mostrarDuracionTotal(const vector<cancion> &canciones)
{
    int totalSegundos = 0;
    for (int i = 0; i < canciones.size(); i++)
    {
        totalSegundos += canciones[i].duracionSegundos;
    }

    int minutos = totalSegundos / 60;
    int segundos = totalSegundos % 60;

    cout << "=======================================" << endl;
    cout << "Duración total de la playlist: " << minutos << " minutos y " << segundos << " segundos" << endl;
    cout << "=======================================" << endl;
}

void mostrarCanciones(const vector<cancion> &canciones)
{
    system("cls");
    for (int i = 0; i < canciones.size(); i++)
    {
        int contador = 0;
        int duracionTemp = canciones[i].duracionSegundos;

        cout << "========== CANCIÓN " << i + 1 << " ==========" << endl;
        cout << "Título de la canción    : " << canciones[i].titulo << endl;
        cout << "Artista de la canción   : " << canciones[i].artista << endl;
        while (duracionTemp > 59)
        {
            duracionTemp -= 60;
            contador += 1;
        }
        cout << "Duración de la canción  : " << contador << " Minutos, " << duracionTemp << " segundos" << endl;
        cout << "=======================================" << endl;
    }

    mostrarDuracionTotal(canciones);
}

int main()
{
    SetConsoleOutputCP(65001);
    system("cls");
    vector<cancion> canciones;
    rellenarDatos(canciones);
    mostrarCanciones(canciones);
    return 0;
}