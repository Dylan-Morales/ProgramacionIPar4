// Materia: Programación I, Paralelo 4
// Autor: Dylan Ariel Morales Su
// Carrera del estudiante: Ing. De Sistemas
// Fecha creación: 04/11/2026

#include <iostream>
#include <windows.h>
#include <string>

using namespace std;

struct paquete
{
    string codigoRastreo;
    char direccion[50];
    double peso;
    char estado[20];
};

void rellenarDatos(paquete &paqueteUno)
{
    paqueteUno.codigoRastreo = "LPZ-8492031-BO"; // Código de rastreo arbitrario, no se específica en el ejercicio
    bool verificador = false;

    while (!verificador)
    {
        cout << "Ingrese la dirección de su domicilio: " << endl;
        cin.getline(paqueteUno.direccion, 51);
        int contador = 0;
        while (paqueteUno.direccion[contador] != '\0')
        {
            contador += 1;
        }

        if (contador == 0 || contador >= 50)
        {
            cout << "ERROR. Ingrese una dirección válida (máx. 50 caracteres) " << endl;
            cin.clear();
            cin.ignore(1000, '\n');
        }
        else
        {
            cout << "Dirección añadida con éxito " << endl;
            verificador = true;
        }
    }

    cout << "Ingrese el peso del producto (Kg)" << endl;
    cin >> paqueteUno.peso;

    while (paqueteUno.peso < 1)
    {
        cout << "Ingrese un peso mayor a 0 Kg " << endl;
        cin >> paqueteUno.peso;
    }

    strcpy(paqueteUno.estado, "En Tránsito");
    cout << "Su paquete está: " << paqueteUno.estado << endl;
    system("pause");
}

void recibirPaquete(paquete &paqueteUno)
{
    system("cls");
    strcpy(paqueteUno.estado, "Entregado");

    cout << "========== RECIBO DE ENTREGA ==========" << endl;
    cout << "Código de rastreo : " << paqueteUno.codigoRastreo << endl;
    cout << "Dirección         : " << paqueteUno.direccion << endl;
    cout << "Peso              : " << paqueteUno.peso << " Kg" << endl;
    cout << "Estado            : " << paqueteUno.estado << endl;
    cout << "=======================================" << endl;
    cout << "El tamaño de toda la estructura es: " << sizeof(paqueteUno) << " bytes" << endl;
}

int main()
{
    SetConsoleOutputCP(65001);
    system("cls");
    paquete paqueteUno;
    rellenarDatos(paqueteUno);
    recibirPaquete(paqueteUno);
    return 0;
}