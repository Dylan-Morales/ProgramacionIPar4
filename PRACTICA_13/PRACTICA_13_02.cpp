// Materia: Programación I, Paralelo 4
// Autor: Dylan Ariel Morales Su 
// Fecha creación: 2/12/2026
// Número de ejercicio: 2

#include <iostream>
#include <windows.h>
#include <fstream>
#include <string>

using namespace std;

struct structProducto
{
    int codigo;
    char nombre[30];
    int cantidadInicial;
    double precioUnitario;
};

bool existeProducto (string archivoProductos, int codigoBuscado)
{
    ifstream archivoLectura;
    structProducto producto;
    archivoLectura.open(archivoProductos, ios::in | ios::binary);

    while (archivoLectura.read((char*)&producto, sizeof(structProducto)))
    {
        if (producto.codigo == codigoBuscado)
        {
            archivoLectura.close();
            return true;
        }
    }

    archivoLectura.close();
    return false;
}

int obtenerCantidadVendida (string archivoVentas, int codigoProducto)
{
    ifstream archivoLectura;
    string lineaDeTexto;
    int totalVendido = 0;

    archivoLectura.open(archivoVentas);

    while (getline(archivoLectura, lineaDeTexto))
    {
        int pos1 = lineaDeTexto.find(";", 0);
        int pos2 = lineaDeTexto.find(";", pos1 + 1);
        int pos3 = lineaDeTexto.find(";", pos2 + 1);

        if (pos1 != -1 && pos2 != -1 && pos3 != -1)
        {
            int codLeido = 0;
            for (int i = pos2 + 1; i < pos3; i ++)
            {
                if (lineaDeTexto[i] >= '0' && lineaDeTexto[i] <= '9')
                {
                    codLeido = codLeido * 10 + (lineaDeTexto[i] - '0');
                }
            }

            int cantLeida = 0;
            for (int i = pos3 + 1; i < lineaDeTexto.size(); i ++)
            {
                if (lineaDeTexto[i] >= '0' && lineaDeTexto[i] <= '9')
                {
                    cantLeida = cantLeida * 10 + (lineaDeTexto[i] - '0');
                }
            }

            if (codLeido == codigoProducto)
            {
                totalVendido += cantLeida;
            }
        }
    }

    archivoLectura.close();
    return totalVendido;
}

void adicionarProducto (string archivoProductos)
{
    system("cls");
    structProducto producto;
    ofstream archivoEscritura;

    cout << "--- ADICIONAR PRODUCTO ---" << endl;
    cout << "Ingrese el codigo del producto: ";
    cin >> producto.codigo;
    cin.ignore();

    if (existeProducto(archivoProductos, producto.codigo))
    {
        cout << "Ya existe un producto con ese codigo." << endl;
    }
    else
    {
        cout << "Ingrese el nombre del producto: ";
        cin.getline(producto.nombre, 30);
        cout << "Ingrese la cantidad inicial: ";
        cin >> producto.cantidadInicial;
        cout << "Ingrese el precio unitario: ";
        cin >> producto.precioUnitario;
        cin.ignore();

        archivoEscritura.open(archivoProductos, ios::out | ios::binary | ios::app);
        archivoEscritura.write((char*)&producto, sizeof(structProducto));
        archivoEscritura.close();

        cout << "Producto registrado correctamente." << endl;
    }
    system("pause");
}

void listadoProductos (string archivoProductos, string archivoVentas)
{
    system("cls");
    ifstream archivoLectura;
    structProducto producto;

    cout << "CODIGO\tNOMBRE PRODUCTO\t\tCANTIDAD INICIAL\tPRECIO\tCANTIDAD VENDIDA\tTOTAL" << endl;
    archivoLectura.open(archivoProductos, ios::in | ios::binary);

    while (archivoLectura.read((char*)&producto, sizeof(structProducto)))
    {
        int cantidadVendida = obtenerCantidadVendida(archivoVentas, producto.codigo);
        double total = cantidadVendida * producto.precioUnitario;

        cout << producto.codigo << "\t"
             << producto.nombre << "\t\t"
             << producto.cantidadInicial << "\t\t\t"
             << producto.precioUnitario << "\t"
             << cantidadVendida << "\t\t\t"
             << total << endl;
    }

    archivoLectura.close();
    cout << endl;
    system("pause");
}

void buscarProducto (string archivoProductos)
{
    system("cls");
    ifstream archivoLectura;
    structProducto producto;
    int codigoBuscado;
    bool encontrado = false;

    cout << "--- BUSCAR PRODUCTO POR CODIGO ---" << endl;
    cout << "Ingrese el codigo del producto a buscar: ";
    cin >> codigoBuscado;
    cin.ignore();

    archivoLectura.open(archivoProductos, ios::in | ios::binary);

    while (archivoLectura.read((char*)&producto, sizeof(structProducto)))
    {
        if (producto.codigo == codigoBuscado)
        {
            encontrado = true;
            cout << "Codigo: " << producto.codigo << endl;
            cout << "Nombre: " << producto.nombre << endl;
            cout << "Cantidad inicial: " << producto.cantidadInicial << endl;
            cout << "Precio unitario: " << producto.precioUnitario << endl;
        }
    }

    archivoLectura.close();

    if (!encontrado)
    {
        cout << "No se encontro ningun producto con ese codigo." << endl;
    }
    system("pause");
}

void modificarProducto (string archivoProductos)
{
    system("cls");
    ifstream archivoLectura;
    ofstream archivoTemp;
    structProducto producto;
    int codigoBuscado;
    bool encontrado = false;

    cout << "--- MODIFICAR PRODUCTO ---" << endl;
    cout << "Ingrese el codigo del producto a modificar: ";
    cin >> codigoBuscado;
    cin.ignore();

    archivoLectura.open(archivoProductos, ios::in | ios::binary);
    archivoTemp.open("TEMP.BIN", ios::out | ios::binary);

    while (archivoLectura.read((char*)&producto, sizeof(structProducto)))
    {
        if (producto.codigo == codigoBuscado)
        {
            encontrado = true;
            cout << "Producto actual: " << producto.nombre << endl;
            cout << "Ingrese el nuevo nombre del producto: ";
            cin.getline(producto.nombre, 30);
            cout << "Ingrese la nueva cantidad inicial: ";
            cin >> producto.cantidadInicial;
            cout << "Ingrese el nuevo precio unitario: ";
            cin >> producto.precioUnitario;
            cin.ignore();
        }
        archivoTemp.write((char*)&producto, sizeof(structProducto));
    }

    archivoLectura.close();
    archivoTemp.close();

    if (encontrado)
    {
        ifstream leerTemp;
        ofstream escribirOriginal;
        leerTemp.open("TEMP.BIN", ios::in | ios::binary);
        escribirOriginal.open(archivoProductos, ios::out | ios::binary);

        while (leerTemp.read((char*)&producto, sizeof(structProducto)))
        {
            escribirOriginal.write((char*)&producto, sizeof(structProducto));
        }

        leerTemp.close();
        escribirOriginal.close();
        cout << "Producto modificado correctamente." << endl;
    }
    else
    {
        cout << "No se encontro ningun producto con ese codigo." << endl;
    }
    system("pause");
}

void adicionarVentas (string archivoProductos, string archivoVentas)
{
    system("cls");
    ofstream archivoEscritura;
    string ciCliente, nombreCliente;
    int codigoProducto, cantidad;

    cout << "--- ADICIONAR VENTAS DEL PRODUCTO ---" << endl;
    cout << "Ingrese el codigo del producto comprado: ";
    cin >> codigoProducto;
    cin.ignore();

    if (!existeProducto(archivoProductos, codigoProducto))
    {
        cout << "El codigo de producto ingresado no existe." << endl;
    }
    else
    {
        cout << "Ingrese el CI del cliente: ";
        getline(cin, ciCliente);
        cout << "Ingrese el nombre del cliente: ";
        getline(cin, nombreCliente);
        cout << "Ingrese la cantidad comprada: ";
        cin >> cantidad;
        cin.ignore();

        archivoEscritura.open(archivoVentas, ios::app);
        archivoEscritura << ciCliente << "; " << nombreCliente << "; " << codigoProducto << "; " << cantidad << endl;
        archivoEscritura.close();

        cout << "Venta registrada correctamente." << endl;
    }
    system("pause");
}

int main ()
{
    SetConsoleOutputCP(65001);
    string archivoProductos = "PRODUCTOS.BIN";
    string archivoVentas = "VENTAS.txt";
    int opcion;

    do
    {
        system("cls");
        cout << "MENU FARMACIAS CHAVEZ" << endl;
        cout << "1. Adicionar Producto" << endl;
        cout << "2. Listado de Productos" << endl;
        cout << "3. Buscar un producto por codigo" << endl;
        cout << "4. Modificar un producto" << endl;
        cout << "5. Adicionar ventas del producto" << endl;
        cout << "6. Salir" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;
        cin.ignore();

        switch (opcion)
        {
            case 1:
                adicionarProducto(archivoProductos);
                break;
            case 2:
                listadoProductos(archivoProductos, archivoVentas);
                break;
            case 3:
                buscarProducto(archivoProductos);
                break;
            case 4:
                modificarProducto(archivoProductos);
                break;
            case 5:
                adicionarVentas(archivoProductos, archivoVentas);
                break;
            case 6:
                cout << "Saliendo del programa..." << endl;
                break;
            default:
                cout << "Opcion no valida." << endl;
                system("pause");
                break;
        }
    }
    while (opcion != 6);

    return 0;
}
