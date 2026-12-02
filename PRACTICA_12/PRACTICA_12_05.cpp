// Materia: Programación I, Paralelo 4
// Autor: Dylan Ariel Morales Su 
// Fecha creación: 1/12/2026
// Número de ejercicio: 5

#include <iostream>
#include <windows.h>
#include <fstream>
#include <string>

using namespace std;

void llenarProductos (string nombreArchivo)
{
    ofstream archivo;
    archivo.open(nombreArchivo);
    archivo << "Manzana 1.50" << endl;
    archivo << "Banana 0.80" << endl;
    archivo << "Leche 2.20" << endl;
    archivo << "Pan 1.00" << endl;
    archivo << "Arroz 3.50" << endl;
    archivo.close();
}

void mostrarProductos (string nombreArchivo)
{
    ifstream archivo;
    string lineaDeTexto;
    archivo.open(nombreArchivo);
    cout << "--- LISTA DE PRODUCTOS ---" << endl;
    while (getline(archivo, lineaDeTexto))
    {
        cout << lineaDeTexto << endl;
    }
    archivo.close();
    cout << endl;
}

void actualizarPrecio (string nombreArchivo)
{
    string productoBuscado, nuevoPrecio, lineaDeTexto;
    string todoElArchivo = "";
    bool encontrado = false;

    ifstream archivo;

    cout << "Ingrese el nombre del producto que desea actualizar: " << endl;
    cin >> productoBuscado;

    archivo.open(nombreArchivo);

    while (getline(archivo, lineaDeTexto))
    {
        int pos = lineaDeTexto.find(productoBuscado, 0);

        if (pos == 0)
        {
            encontrado = true;
            cout << "Producto encontrado (" << lineaDeTexto << "). Ingrese el nuevo precio: " << endl;
            cin >> nuevoPrecio;
            todoElArchivo += productoBuscado + " " + nuevoPrecio + "\n";
        }
        else
        {
            todoElArchivo += lineaDeTexto + "\n";
        }
    }

    archivo.close();

    if (encontrado == true)
    {
        ofstream archivoActualizar;
        archivoActualizar.open(nombreArchivo);
        archivoActualizar << todoElArchivo;
        archivoActualizar.close();
        cout << "Precio actualizado correctamente." << endl;
    }
    else
    {
        cout << "El producto no existe." << endl;
    }
}

int main ()
{
    SetConsoleOutputCP(65001);
    system("cls");
    string nombreArchivo = "productos.txt";
    
    llenarProductos (nombreArchivo);
    mostrarProductos (nombreArchivo);
    actualizarPrecio (nombreArchivo);
    system("pause");
    system("cls");
    mostrarProductos (nombreArchivo);
}
