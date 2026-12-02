// Materia: Programación I, Paralelo 4
// Autor: Dylan Ariel Morales Su 
// Fecha creación: 1/12/2026
// Número de ejercicio: 1

#include <iostream>
#include <windows.h>
#include <fstream>
#include <string>

using namespace std;

struct structEstudiante
{
    char ci[10];
    char nombres[30];
    char apellidos[30];
};

struct structNotas
{
    char ci[10];
    char materia[30];
    int nota;
};

bool existeEstudiante (string archivoEstudiantes, char ciBuscado[10])
{
    ifstream archivoLectura;
    structEstudiante estudiante;
    archivoLectura.open(archivoEstudiantes, ios::in | ios::binary);

    while (archivoLectura.read((char*)&estudiante, sizeof(structEstudiante)))
    {
        if (string(estudiante.ci) == string(ciBuscado))
        {
            archivoLectura.close();
            return true;
        }
    }

    archivoLectura.close();
    return false;
}

bool existeNotaMateria (string archivoNotas, char ciBuscado[10], char materiaBuscada[30])
{
    ifstream archivoLectura;
    structNotas notaEst;
    archivoLectura.open(archivoNotas, ios::in | ios::binary);

    while (archivoLectura.read((char*)&notaEst, sizeof(structNotas)))
    {
        if (string(notaEst.ci) == string(ciBuscado) && string(notaEst.materia) == string(materiaBuscada))
        {
            archivoLectura.close();
            return true;
        }
    }

    archivoLectura.close();
    return false;
}

void ingresarEstudiante (string archivoEstudiantes)
{
    system("cls");
    structEstudiante estudiante;
    ofstream archivoEscritura;

    cout << "--- INGRESO DE DATOS ESTUDIANTES ---" << endl;
    cout << "Ingrese el CI: ";
    cin.getline(estudiante.ci, 10);

    if (existeEstudiante(archivoEstudiantes, estudiante.ci))
    {
        cout << "Ya existe un estudiante registrado con ese CI." << endl;
    }
    else
    {
        cout << "Ingrese los nombres: ";
        cin.getline(estudiante.nombres, 30);
        cout << "Ingrese los apellidos: ";
        cin.getline(estudiante.apellidos, 30);

        archivoEscritura.open(archivoEstudiantes, ios::out | ios::binary | ios::app);
        archivoEscritura.write((char*)&estudiante, sizeof(structEstudiante));
        archivoEscritura.close();

        cout << "Estudiante registrado correctamente." << endl;
    }
    system("pause");
}

void ingresarNotas (string archivoEstudiantes, string archivoNotas)
{
    system("cls");
    structNotas notaEst;
    ofstream archivoEscritura;

    cout << "--- INGRESO DE MATERIAS Y NOTAS ---" << endl;
    cout << "Ingrese el CI del estudiante: ";
    cin.getline(notaEst.ci, 10);

    if (!existeEstudiante(archivoEstudiantes, notaEst.ci))
    {
        cout << "No existe ningun estudiante con ese CI." << endl;
    }
    else
    {
        cout << "Ingrese la materia: ";
        cin.getline(notaEst.materia, 30);

        if (existeNotaMateria(archivoNotas, notaEst.ci, notaEst.materia))
        {
            cout << "Ya existe una nota registrada para esa materia en este estudiante." << endl;
        }
        else
        {
            cout << "Ingrese la nota: ";
            cin >> notaEst.nota;
            cin.ignore();

            archivoEscritura.open(archivoNotas, ios::out | ios::binary | ios::app);
            archivoEscritura.write((char*)&notaEst, sizeof(structNotas));
            archivoEscritura.close();

            cout << "Nota registrada correctamente." << endl;
        }
    }
    system("pause");
}

void reporteEstudiantes (string archivoEstudiantes, string archivoNotas)
{
    system("cls");
    ifstream leerEstudiantes;
    ifstream leerNotas;
    structEstudiante estudiante;
    structNotas notaEst;

    cout << "--- REPORTE DE ESTUDIANTES Y NOTAS ---" << endl;
    leerEstudiantes.open(archivoEstudiantes, ios::in | ios::binary);

    while (leerEstudiantes.read((char*)&estudiante, sizeof(structEstudiante)))
    {
        cout << "CI: " << estudiante.ci << endl;
        cout << "Estudiante: " << estudiante.nombres << " " << estudiante.apellidos << endl;
        cout << "Notas:" << endl;

        bool tieneNotas = false;
        leerNotas.open(archivoNotas, ios::in | ios::binary);
        while (leerNotas.read((char*)&notaEst, sizeof(structNotas)))
        {
            if (string(notaEst.ci) == string(estudiante.ci))
            {
                cout << "  - " << notaEst.materia << ": " << notaEst.nota << endl;
                tieneNotas = true;
            }
        }
        leerNotas.close();

        if (!tieneNotas)
        {
            cout << "  Sin notas registradas." << endl;
        }
        cout << "--------------------------------------" << endl;
    }

    leerEstudiantes.close();
    system("pause");
}

int main ()
{
    SetConsoleOutputCP(65001);
    string archivoEstudiantes = "Estudiantes.bin";
    string archivoNotas = "Notas.bin";
    int opcion;

    do
    {
        system("cls");
        cout << "=== MENU PRINCIPAL ===" << endl;
        cout << "1. Ingreso de datos estudiantes" << endl;
        cout << "2. Ingreso de materias y notas" << endl;
        cout << "3. Reporte de estudiantes y notas ingresadas" << endl;
        cout << "4. Salir" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;
        cin.ignore();

        switch (opcion)
        {
            case 1:
                ingresarEstudiante(archivoEstudiantes);
                break;
            case 2:
                ingresarNotas(archivoEstudiantes, archivoNotas);
                break;
            case 3:
                reporteEstudiantes(archivoEstudiantes, archivoNotas);
                break;
            case 4:
                cout << "Saliendo del programa..." << endl;
                break;
            default:
                cout << "Opcion no valida." << endl;
                system("pause");
                break;
        }
    }
    while (opcion != 4);

    return 0;
}
