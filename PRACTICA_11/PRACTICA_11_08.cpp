// Materia: Programación I, Paralelo 4
// Autor: Dylan Ariel Morales Su
// Carrera del estudiante: Ing. De Sistemas
// Fecha creación: 30/11/2026

#include <iostream>
#include <windows.h>
#include <vector>
#include <string>
#include <ctime>
#include <cstdlib>
using namespace std;

struct estudiante
{
    string nombres;
    int notaFinal;
};

int generarAleatorio(int min, int max)
{
    return rand() % (max - min + 1) + min;
}

void llenarEstudiantes(vector<estudiante> &estudiantes)
{
    estudiante est;
    int n;
    string nombresBase[] = {
        "Dylan Morales", "Sofía Quispe", "Mateo Mamani", "Valeria Condori",
        "Lucas Flores", "Camila Vargas", "Sebastián Rojas", "Isabella Mendoza"
    };
    int totalNombres = 8;

    cout << "Ingrese cuántos registros de estudiantes desea generar: " << endl;
    cin >> n;

    while (n < 1)
    {
        cout << "ERROR. Ingrese una cantidad mayor a 0 " << endl;
        cin >> n;
    }

    system("cls");

    for (int i = 0; i < n; i++)
    {
        int indiceNombre = generarAleatorio(0, totalNombres - 1);
        est.nombres = nombresBase[indiceNombre];
        est.notaFinal = generarAleatorio(0, 100);
        estudiantes.push_back(est);
    }

    cout << "Se generaron " << n << " registros aleatorios con éxito." << endl;
    system("pause");
}

void filtrarCalificaciones(const vector<estudiante> &estudiantes)
{
    system("cls");
    vector<string> aprobados;
    vector<string> reprobados;

    for (int i = 0; i < estudiantes.size(); i++)
    {
        if (estudiantes[i].notaFinal >= 60)
        {
            aprobados.push_back(estudiantes[i].nombres);
        }
        else
        {
            reprobados.push_back(estudiantes[i].nombres);
        }
    }

    cout << "========== ESTUDIANTES APROBADOS (>= 60) ==========" << endl;
    if (aprobados.size() == 0)
    {
        cout << "Ningún estudiante aprobado." << endl;
    }
    else
    {
        for (int i = 0; i < aprobados.size(); i++)
        {
            cout << "- " << aprobados[i] << endl;
        }
    }

    cout << endl;
    cout << "========== ESTUDIANTES REPROBADOS (< 60) ==========" << endl;
    if (reprobados.size() == 0)
    {
        cout << "Ningún estudiante reprobado." << endl;
    }
    else
    {
        for (int i = 0; i < reprobados.size(); i++)
        {
            cout << "- " << reprobados[i] << endl;
        }
    }
}

int main()
{
    SetConsoleOutputCP(65001);
    srand(time(0));
    system("cls");

    vector<estudiante> estudiantes;
    llenarEstudiantes(estudiantes);
    filtrarCalificaciones(estudiantes);

    return 0;
}