// Materia: Programación I, Paralelo 4
// Autor: Dylan Ariel Morales Su
// Carrera del estudiante: Ing. De Sistemas
// Fecha creación: 30/11/2026

#include <iostream>
#include <windows.h>
#include <vector>
#include <string>
using namespace std;

struct tarea
{
    string descripcion;
    bool completada;
};

void rellenarTareas(vector<tarea> &tareas)
{
    tarea tar;
    int n;
    cout << "Ingrese cuántas tareas desea registrar: " << endl;
    cin >> n;

    while (n < 1)
    {
        cout << "ERROR. Ingrese una cantidad mayor a 0 " << endl;
        cin >> n;
    }

    cin.ignore();
    system("cls");

    for (int i = 0; i < n; i++)
    {
        cout << "Ingrese la descripción de la tarea " << i + 1 << ": " << endl;
        getline(cin, tar.descripcion);
        tar.completada = false;
        tareas.push_back(tar);
    }

    system("pause");
}

void mostrarPendientes(const vector<tarea> &tareas)
{
    system("cls");
    bool hayPendientes = false;

    cout << "========== TAREAS PENDIENTES ==========" << endl;
    for (int i = 0; i < tareas.size(); i++)
    {
        if (tareas[i].completada == false)
        {
            cout << i + 1 << ". " << tareas[i].descripcion << " [Pendiente]" << endl;
            hayPendientes = true;
        }
    }

    if (!hayPendientes)
    {
        cout << "No hay tareas pendientes." << endl;
    }

    cout << "=======================================" << endl;
    system("pause");
}

void marcarCompletada(vector<tarea> &tareas)
{
    system("cls");

    cout << "========== LISTA DE TAREAS ==========" << endl;
    for (int i = 0; i < tareas.size(); i++)
    {
        cout << i + 1 << ". " << tareas[i].descripcion;
        if (tareas[i].completada)
        {
            cout << " [Completada]" << endl;
        }
        else
        {
            cout << " [Pendiente]" << endl;
        }
    }
    cout << "=====================================" << endl;

    int indice;
    cout << "Ingrese el número (índice) de la tarea a marcar como completada (1 a " << tareas.size() << "): " << endl;
    cin >> indice;

    while (indice < 1 || indice > tareas.size())
    {
        cout << "ERROR. Ingrese un número de tarea válido (1 a " << tareas.size() << "): " << endl;
        cin >> indice;
    }

    tareas[indice - 1].completada = true;
    cout << "Tarea marcada como completada con éxito." << endl;
    system("pause");
}

void menuTareas(vector<tarea> &tareas)
{
    int contador = 0;
    int opcion;

    while (contador == 0)
    {
        system("cls");
        cout << "========== MENÚ TO-DO LIST ==========" << endl;
        cout << "1. Mostrar solo las tareas pendientes" << endl;
        cout << "2. Marcar una tarea como completada" << endl;
        cout << "3. Salir" << endl;
        cout << "=====================================" << endl;
        cout << "Elija una opción: " << endl;
        cin >> opcion;

        while (opcion != 1 && opcion != 2 && opcion != 3)
        {
            cout << "ERROR. Opción no válida, ingrese 1, 2 o 3: " << endl;
            cin >> opcion;
        }

        switch (opcion)
        {
            case 1:
                mostrarPendientes(tareas);
                break;

            case 2:
                marcarCompletada(tareas);
                break;

            case 3:
                contador = 1;
                cout << "Saliendo del programa..." << endl;
                break;
        }
    }
}

int main()
{
    SetConsoleOutputCP(65001);
    system("cls");

    vector<tarea> tareas;
    rellenarTareas(tareas);
    menuTareas(tareas);

    return 0;
}