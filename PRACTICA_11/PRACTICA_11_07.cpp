// Materia: Programación I, Paralelo 4
// Autor: Dylan Ariel Morales Su
// Carrera del estudiante: Ing. De Sistemas
// Fecha creación: 30/11/2026

#include <iostream>
#include <windows.h>
#include <vector>
#include <string>
using namespace std;

struct producto
{
    string nombre;
    string codigo;
    double precio;
};

void rellenarProductos(vector<producto> &productos)
{
    producto prod;
    int n;
    cout << "Ingrese cuántos productos desea registrar: " << endl;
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
        cout << "Ingrese el nombre del producto " << i + 1 << ": " << endl;
        getline(cin, prod.nombre);

        cout << "Ingrese el código del producto " << i + 1 << ": " << endl;
        getline(cin, prod.codigo);

        cout << "Ingrese el precio del producto " << i + 1 << ": " << endl;
        cin >> prod.precio;

        while (prod.precio <= 0)
        {
            cout << "ERROR. Ingrese un precio mayor a 0 " << endl;
            cin >> prod.precio;
        }

        cin.ignore();
        productos.push_back(prod);
    }

    system("pause");
}

void analizarInventario(const vector<producto> &productos)
{
    system("cls");

    int indiceCaro = 0;
    int indiceBarato = 0;

    for (int i = 1; i < productos.size(); i++)
    {
        if (productos[i].precio > productos[indiceCaro].precio)
        {
            indiceCaro = i;
        }
        if (productos[i].precio < productos[indiceBarato].precio)
        {
            indiceBarato = i;
        }
    }

    cout << "========== ANÁLISIS DE INVENTARIO ==========" << endl;
    cout << "Producto más caro   : " << productos[indiceCaro].nombre << endl;
    cout << "Precio más caro     : " << productos[indiceCaro].precio << endl;
    cout << "--------------------------------------------" << endl;
    cout << "Producto más barato : " << productos[indiceBarato].nombre << endl;
    cout << "Precio más barato   : " << productos[indiceBarato].precio << endl;
    cout << "============================================" << endl;
}

int main()
{
    SetConsoleOutputCP(65001);
    system("cls");

    vector<producto> productos;
    rellenarProductos(productos);
    analizarInventario(productos);

    return 0;
}