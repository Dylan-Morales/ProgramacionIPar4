// Materia: Programación I, Paralelo 4
// Autor: Dylan Ariel Morales Su
// Carrera del estudiante: Ingeniería de sistemas
// Fecha creación: 04/11/2026

#include <iostream>
#include <windows.h>

using namespace std;

struct cuenta
{
    char titular [31];
    int numeroDeCuenta;
    double saldo;
};

cuenta llenarDatos ()
{
    cuenta cuentaUno;
    bool validarTitular = false;
    while (!validarTitular)
    {
        int caracteres = 0;
        cout << "Ingrese el nombre del titular de la cuenta: " << endl;
        cin.getline(cuentaUno.titular, 31);

        while (cuentaUno.titular[caracteres] != '\0')
            caracteres += 1;
        
        if (caracteres == 0)
            cout << "ERROR. El títular no puede ser un nombre vacío " << endl;
        
        if (caracteres >= 30)
        {
            cout << "ERROR. Se supera el máximo de caracteres (30)" << endl;
            cin.clear();
            cin.ignore(1000, '\n');
        }
        if (caracteres > 0 && caracteres < 30)
        {
            cout << "Titular de la cuenta añadido correctamente " << endl;
            validarTitular = true;
        }
    }

    cout << "Ingrese el número de cuenta: " << endl;
    cin >> cuentaUno.numeroDeCuenta;

    cout << "Ingrese el saldo con el que cuenta su cuenta: " << endl;
    cin >> cuentaUno.saldo;

    return cuentaUno;
}

void depositar (cuenta &cuentaUno, double monto)
{
    cuentaUno.saldo += monto;
    cout << "Depósito realizado con éxito " << endl;
}

void retirar (cuenta &cuentaUno, double monto)
{
    while (monto > cuentaUno.saldo)
    {
        cout << "Saldo insuficiente, ingrese nueva cantidad a retirar: " << endl;
        cin >> monto;
        while (monto <= 0)
        {
            cout << "La cantidad de retiro debe ser mayor a 0 " << endl;
            cin >> monto;
        }
    }

    cuentaUno.saldo -= monto;
    system("cls");
    cout << "Se retiró el dinero correctamente " << endl;
    cout << "Nuevo saldo en la cuenta: " << cuentaUno.saldo << endl;
}

int main ()
{
    SetConsoleOutputCP(65001);
    system("cls");
    cuenta cuentaUno = llenarDatos();

    double montoDeposito;
    system("cls");
    cout << "Ingrese cuanto quiere depositar a su cuenta " << endl;
    cin >> montoDeposito;
    while (montoDeposito <= 0)
    {
        cout << "El deposito debe ser mayor a 0 " << endl;
        cin >> montoDeposito;
    }
    depositar(cuentaUno, montoDeposito);
    system("pause");

    double montoRetiro;
    system("cls");
    cout << "DISPONIBLE EN LA CUENTA: " << cuentaUno.saldo << endl;
    cout << "---------------------------------------------" << endl;
    cout << "Ingrese cuánto quiere retirar a su cuenta: " << endl;
    cin >> montoRetiro;
    while (montoRetiro <= 0)
    {
        cout << "La cantidad de retiro debe ser mayor a 0 " << endl;
        cin >> montoRetiro;
    }
    retirar(cuentaUno, montoRetiro);

    return 0;
}