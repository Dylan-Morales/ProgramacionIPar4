// Materia: Programación I, Paralelo 4
// Autor: Dylan Ariel Morales Su 
// Fecha creación: 2/12/2026
// Número de ejercicio: 3

#include <iostream>
#include <windows.h>
#include <fstream>
#include <string>

using namespace std;

struct structPizza
{
    int codigo;
    char nombre[30];
    char tipo[20];
    char tamano[20];
    double precio;
};

void copiarTexto (char destino[], string origen)
{
    int i = 0;
    for (i = 0; i < origen.size(); i ++)
    {
        destino[i] = origen[i];
    }
    destino[i] = '\0';
}

bool existePizza (string archivoPizzas, int codigoBuscado)
{
    ifstream archivoLectura;
    structPizza pizza;
    archivoLectura.open(archivoPizzas, ios::in | ios::binary);

    while (archivoLectura.read((char*)&pizza, sizeof(structPizza)))
    {
        if (pizza.codigo == codigoBuscado)
        {
            archivoLectura.close();
            return true;
        }
    }

    archivoLectura.close();
    return false;
}

string seleccionarTamano ()
{
    int opcionTamano;
    cout << "Seleccione el tamano:" << endl;
    cout << "1. XS" << endl;
    cout << "2. MEDIANA" << endl;
    cout << "3. GRANDE" << endl;
    cout << "4. FAMILIAR" << endl;
    cout << "5. INTERMINABLE" << endl;
    cout << "Opcion: ";
    cin >> opcionTamano;
    cin.ignore();

    switch (opcionTamano)
    {
        case 1:
            return "XS";
        case 2:
            return "MEDIANA";
        case 3:
            return "GRANDE";
        case 4:
            return "FAMILIAR";
        case 5:
            return "INTERMINABLE";
        default:
            return "MEDIANA";
    }
}

int obtenerCantidadVendida (string archivoVentas, int codigoPizza, string tamanoPizza)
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
            for (int i = pos1 + 1; i < pos2; i ++)
            {
                if (lineaDeTexto[i] >= '0' && lineaDeTexto[i] <= '9')
                {
                    codLeido = codLeido * 10 + (lineaDeTexto[i] - '0');
                }
            }

            string tamLeido = "";
            for (int i = pos2 + 1; i < pos3; i ++)
            {
                if (lineaDeTexto[i] != ' ')
                {
                    tamLeido += lineaDeTexto[i];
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

            if (codLeido == codigoPizza && tamLeido == tamanoPizza)
            {
                totalVendido += cantLeida;
            }
        }
    }

    archivoLectura.close();
    return totalVendido;
}

void adicionarPizza (string archivoPizzas)
{
    system("cls");
    structPizza pizza;
    ofstream archivoEscritura;
    int opcionTipo;
    double precioBase;

    cout << "--- ADICIONAR PIZZA ---" << endl;
    cout << "Ingrese el codigo de la pizza: ";
    cin >> pizza.codigo;
    cin.ignore();

    if (existePizza(archivoPizzas, pizza.codigo))
    {
        cout << "Ya existe una pizza registrada con ese codigo." << endl;
    }
    else
    {
        cout << "Ingrese el nombre de la pizza: ";
        cin.getline(pizza.nombre, 30);

        cout << "Seleccione el tipo de pizza:" << endl;
        cout << "1. TRADICIONAL" << endl;
        cout << "2. ESPECIAL (+10%)" << endl;
        cout << "Opcion: ";
        cin >> opcionTipo;
        cin.ignore();

        if (opcionTipo == 2)
        {
            copiarTexto(pizza.tipo, "ESPECIAL");
        }
        else
        {
            copiarTexto(pizza.tipo, "TRADICIONAL");
        }

        string tamanoElegido = seleccionarTamano();
        copiarTexto(pizza.tamano, tamanoElegido);

        cout << "Ingrese el precio base (tradicional): ";
        cin >> precioBase;
        cin.ignore();

        if (string(pizza.tipo) == "ESPECIAL")
        {
            pizza.precio = precioBase * 1.10;
        }
        else
        {
            pizza.precio = precioBase;
        }

        archivoEscritura.open(archivoPizzas, ios::out | ios::binary | ios::app);
        archivoEscritura.write((char*)&pizza, sizeof(structPizza));
        archivoEscritura.close();

        cout << "Pizza registrada correctamente." << endl;
    }
    system("pause");
}

void listadoPizzas (string archivoPizzas, string archivoVentas)
{
    system("cls");
    ifstream archivoLectura;
    structPizza pizza;

    cout << "LISTADO DE PIZZAS" << endl << endl;
    cout << "CODIGO\tNOMBRE\t\tTIPO\t\tTAMANO\t\tPRECIO\tCANTIDAD\tTOTAL" << endl;

    archivoLectura.open(archivoPizzas, ios::in | ios::binary);

    while (archivoLectura.read((char*)&pizza, sizeof(structPizza)))
    {
        int cantidad = obtenerCantidadVendida(archivoVentas, pizza.codigo, string(pizza.tamano));
        double total = cantidad * pizza.precio;

        cout << pizza.codigo << "\t"
             << pizza.nombre << "\t\t"
             << pizza.tipo << "\t"
             << pizza.tamano << "\t\t"
             << pizza.precio << "\t"
             << cantidad << "\t\t"
             << total << endl;
    }

    archivoLectura.close();
    cout << endl;
    system("pause");
}

void modificarPrecioPizza (string archivoPizzas)
{
    system("cls");
    ifstream archivoLectura;
    ofstream archivoTemp;
    structPizza pizza;
    int codigoBuscado;
    double nuevoPrecioBase;
    bool encontrado = false;

    cout << "--- MODIFICAR PRECIO DE LA PIZZA ---" << endl;
    cout << "Ingrese el codigo de la pizza: ";
    cin >> codigoBuscado;
    cin.ignore();

    archivoLectura.open(archivoPizzas, ios::in | ios::binary);
    archivoTemp.open("TEMP.BIN", ios::out | ios::binary);

    while (archivoLectura.read((char*)&pizza, sizeof(structPizza)))
    {
        if (pizza.codigo == codigoBuscado)
        {
            encontrado = true;
            cout << "Pizza: " << pizza.nombre << " (" << pizza.tipo << " - " << pizza.tamano << ")" << endl;
            cout << "Precio actual: " << pizza.precio << endl;
            cout << "Ingrese el nuevo precio base (tradicional): ";
            cin >> nuevoPrecioBase;
            cin.ignore();

            if (string(pizza.tipo) == "ESPECIAL")
            {
                pizza.precio = nuevoPrecioBase * 1.10;
            }
            else
            {
                pizza.precio = nuevoPrecioBase;
            }
        }
        archivoTemp.write((char*)&pizza, sizeof(structPizza));
    }

    archivoLectura.close();
    archivoTemp.close();

    if (encontrado)
    {
        ifstream leerTemp;
        ofstream escribirOriginal;
        leerTemp.open("TEMP.BIN", ios::in | ios::binary);
        escribirOriginal.open(archivoPizzas, ios::out | ios::binary);

        while (leerTemp.read((char*)&pizza, sizeof(structPizza)))
        {
            escribirOriginal.write((char*)&pizza, sizeof(structPizza));
        }

        leerTemp.close();
        escribirOriginal.close();
        cout << "Precio actualizado correctamente." << endl;
    }
    else
    {
        cout << "No se encontro ninguna pizza con ese codigo." << endl;
    }
    system("pause");
}

void eliminarPizza (string archivoPizzas)
{
    system("cls");
    ifstream archivoLectura;
    ofstream archivoTemp;
    structPizza pizza;
    int codigoBuscado;
    bool encontrado = false;

    cout << "--- ELIMINAR UNA PIZZA ---" << endl;
    cout << "Ingrese el codigo de la pizza a eliminar: ";
    cin >> codigoBuscado;
    cin.ignore();

    archivoLectura.open(archivoPizzas, ios::in | ios::binary);
    archivoTemp.open("TEMP.BIN", ios::out | ios::binary);

    while (archivoLectura.read((char*)&pizza, sizeof(structPizza)))
    {
        if (pizza.codigo == codigoBuscado)
        {
            encontrado = true;
        }
        else
        {
            archivoTemp.write((char*)&pizza, sizeof(structPizza));
        }
    }

    archivoLectura.close();
    archivoTemp.close();

    if (encontrado)
    {
        ifstream leerTemp;
        ofstream escribirOriginal;
        leerTemp.open("TEMP.BIN", ios::in | ios::binary);
        escribirOriginal.open(archivoPizzas, ios::out | ios::binary);

        while (leerTemp.read((char*)&pizza, sizeof(structPizza)))
        {
            escribirOriginal.write((char*)&pizza, sizeof(structPizza));
        }

        leerTemp.close();
        escribirOriginal.close();
        cout << "Pizza eliminada correctamente." << endl;
    }
    else
    {
        cout << "No se encontro ninguna pizza con ese codigo." << endl;
    }
    system("pause");
}

void adicionarVenta (string archivoPizzas, string archivoVentas)
{
    system("cls");
    ofstream archivoEscritura;
    string carnetCliente;
    int codigoPizza, cantidad;

    cout << "--- ADICIONAR VENTA DE PIZZAS ---" << endl;
    cout << "Ingrese el codigo de la pizza: ";
    cin >> codigoPizza;
    cin.ignore();

    if (!existePizza(archivoPizzas, codigoPizza))
    {
        cout << "No existe ninguna pizza con ese codigo." << endl;
    }
    else
    {
        cout << "Ingrese el carnet del cliente: ";
        getline(cin, carnetCliente);

        string tamanoPizza = seleccionarTamano();

        cout << "Ingrese la cantidad de pizzas vendidas: ";
        cin >> cantidad;
        cin.ignore();

        archivoEscritura.open(archivoVentas, ios::app);
        archivoEscritura << carnetCliente << ";" << codigoPizza << ";" << tamanoPizza << ";" << cantidad << endl;
        archivoEscritura.close();

        cout << "Venta registrada correctamente." << endl;
    }
    system("pause");
}

int main ()
{
    SetConsoleOutputCP(65001);
    string archivoPizzas = "PRODUCTO.BIN";
    string archivoVentas = "VENTAS.TXT";
    int opcion;

    do
    {
        system("cls");
        cout << "MENU PIZZERIA ELIS" << endl;
        cout << "1. Adicionar Pizza" << endl;
        cout << "2. Listado de Pizzas" << endl;
        cout << "3. Modificar el precio de la Pizza segun el codigo" << endl;
        cout << "4. Eliminar una Pizza" << endl;
        cout << "5. Adicionar Venta de Pizzas" << endl;
        cout << "6. Salir" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;
        cin.ignore();

        switch (opcion)
        {
            case 1:
                adicionarPizza(archivoPizzas);
                break;
            case 2:
                listadoPizzas(archivoPizzas, archivoVentas);
                break;
            case 3:
                modificarPrecioPizza(archivoPizzas);
                break;
            case 4:
                eliminarPizza(archivoPizzas);
                break;
            case 5:
                adicionarVenta(archivoPizzas, archivoVentas);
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
