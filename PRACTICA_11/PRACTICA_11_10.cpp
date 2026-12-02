// Materia: Programación I, Paralelo 4
// Autor: Dylan Ariel Morales Su
// Carrera del estudiante: Ing. De Sistemas
// Fecha creación: 30/11/2026

#include <iostream>
#include <windows.h>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>


using namespace std;


int numeroAleatorio (int min, int max)
{
    return (rand () % (max - min +1)) + min;
}
struct equipo
{   
    string nombre;
    int partidosJugados, victorias, puntosTotales;
};

void registrarEquipos (vector <equipo> &equipos)
{
    equipo equi;
    int n;
    cout << "Ingrese cuántos equipos desea ingresar: " << endl;
    cin >> n;
    while (n < 2)
    {
        cout << "Error. Ingrese por lo menos dos equipo" << endl;
        cin >> n;
    }

    cin.ignore();

    for (int i = 0; i < n; i ++)
    {
        system ("cls");
        cout << "Ingrese el nombre del equipo " << i+1 << ":" << endl;
        getline(cin, equi.nombre);
        equi.partidosJugados = 0;
        equi.victorias = 0;
        equi.puntosTotales = 0;
        equipos.push_back(equi);
    }

    system("pause");
}

void simulacion (vector <equipo> &equipos)
{
    system("cls");
    int n;
    cout << "Ingrese cuántos partidos quiere que se hagan " << endl;
    cin >> n;
    
    while (n < 1)
    {
        cout << "Ingrese una cantidad mayor a 0 " << endl;
        cin >> n;
    }

    for (int i = 0; i < n; i ++)
    {
        int equipoUno = numeroAleatorio(0, equipos.size()-1);
        int equipoDos = numeroAleatorio(0, equipos.size()-1);
        int ganador = numeroAleatorio(0, 1);

        while (equipoUno == equipoDos)
            equipoDos = numeroAleatorio(0, equipos.size()-1);
        
        if (ganador == 0)
        {
            
            equipos[equipoUno].puntosTotales += 3;
            equipos[equipoUno].victorias += 1;
            
        }
        
        if (ganador == 1)
        {
            equipos[equipoDos].puntosTotales += 3;
            equipos[equipoDos].victorias += 1;
        }

        equipos[equipoUno].partidosJugados += 1;
        equipos[equipoDos].partidosJugados += 1;
    }
}

void ordenamiento (vector <equipo> &equipos)
{
    int contador = 0;
    equipo equipoAux;
    while (contador != equipos.size() - 1)
    {
        contador = 0;
        for (int i = 0; i < equipos.size () -1; i ++)
        {
            if (equipos[i].puntosTotales < equipos[i+1].puntosTotales)
            {
                equipoAux = equipos[i+1];
                equipos[i+1] = equipos [i];
                equipos[i] = equipoAux;
            }
        }

        for (int i = 0; i < equipos.size () -1; i ++)
        {
            if (equipos[i].puntosTotales >= equipos[i+1].puntosTotales)
            {
                contador += 1;
            }
        }
    }
}

void tablaOrdenada (vector <equipo> &equipos)
{

    system("cls");
    cout << "======= TABLA DE EQUIPOS ====== \n";
    cout << "Posición: \tEquipo: \tPJ: \tV: \tPT:" << endl;
    for (int i = 0; i < equipos.size() ; i ++)
    {
        cout << "\n\t" << i+1 << "\t" << equipos[i].nombre << " \t\t" << equipos[i].partidosJugados << " \t" << equipos[i].victorias << " \t" << equipos[i].puntosTotales;
    }
    
    cout << "\n===============================";

}

int main ()
{
    SetConsoleOutputCP(65001);
    srand(time(0));
    system("cls");
    
    vector <equipo> equipos;
    registrarEquipos (equipos);
    simulacion (equipos);
    ordenamiento (equipos);
    tablaOrdenada (equipos);
}
