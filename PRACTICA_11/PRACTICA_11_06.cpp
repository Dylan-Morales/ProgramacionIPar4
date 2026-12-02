// Materia: Programación I, Paralelo 4
// Autor: Dylan Ariel Morales Su
// Carrera del estudiante: Ing. De Sistemas
// Fecha creación: 04/11/2026

#include <iostream>
#include <windows.h>
#include <vector>
#include <string>
using namespace std;

struct contacto 
{
    string nombreCompleto;
    int telefono;
};

void llenarContactos (vector <contacto> &contactos)
{
    contacto con;
    int n;
    cout << "Ingrese cuántos contactos desea añadir: " << endl;
    cin >> n;

    while (n < 1)
    {
        cout << "ERROR. Ingrese una cantidad de contactos mayor a 0 " << endl;
        cin >> n;
    }

    cin.ignore();
    system("cls");

    for (int i = 0; i < n; i ++)
    {
        cout << "Ingrese el nombre del contacto " << i+1 << ": " << endl;
        getline(cin, con.nombreCompleto);

        cout << "Ingrese el teléfono del contacto " << i+1 << ": " << endl;
        cin >> con.telefono;

        while (con.telefono <= 0)
        {
            cout << "ERROR. Ingrese un número de teléfono válido " << endl;
            cin >> con.telefono;
        }

        cin.ignore();
        contactos.push_back(con);
    }

    system("pause");
}

void buscarContactos (const vector <contacto> &contactos, string busqueda)
{
    system("cls");
    bool encontrado = false;

    cout << "========== RESULTADOS DE BÚSQUEDA ==========" << endl;
    for (int i = 0; i < contactos.size(); i ++)
    {
        if (contactos[i].nombreCompleto.find(busqueda) != string::npos)
        {
            cout << "Contacto " << i+1 << endl;
            cout << "Nombre   : " << contactos[i].nombreCompleto << endl;
            cout << "Teléfono : " << contactos[i].telefono << endl;
            cout << "--------------------------------------------" << endl;
            encontrado = true;
        }
    }

    if (!encontrado)
    {
        cout << "No se encontraron contactos con \"" << busqueda << "\"." << endl;
    }
}

int main ()
{
    SetConsoleOutputCP(65001);
    system("cls");

    vector <contacto> contactos;
    string busqueda;

    llenarContactos (contactos);

    system("cls");
    cout << "Ingrese el nombre o texto a buscar: " << endl;
    getline(cin, busqueda);

    buscarContactos (contactos, busqueda);

    return 0;
}