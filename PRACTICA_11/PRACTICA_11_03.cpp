// Materia: Programación I, Paralelo 4
// Autor: Dylan Ariel Morales Su
// Carrera del estudiante: Ingeniería de sistemas
// Fecha creación: 04/11/2026

#include <iostream>
#include <windows.h>

using namespace std;

struct tiempo
{
    int horas, minutos, segundos;
};

tiempo pedirDatos ()
{   
    tiempo tiempito; 
    cout << "Ingrese las horas de su tiempo " << endl;
    cin >> tiempito.horas;

    while (tiempito.horas < 0)
    {
        cout << "Ingrese horas de 0 para arriba" << endl;
        cin >> tiempito.horas;
    }

    cout << "Ingrese los minutos de su tiempo " << endl; 
    cin >> tiempito.minutos;

    while (tiempito.minutos < 0 || tiempito.minutos > 59)
    {
        cout << "Los minutos no pueden ser menores a 0 o mayores a 59 " << endl; 
        cin >> tiempito.minutos; 
    }

    cout << "Ingrese los segundos de su tiempo " << endl; 
    cin >> tiempito.segundos;

    while (tiempito.segundos < 0 || tiempito.segundos > 59)
    {
        cout << "Los segundos no pueden ser menores a 0 o mayores a 59 " << endl; 
        cin >> tiempito.segundos;
    }

    return tiempito;
}

tiempo sumaDeTiempos (tiempo tiempoUno, tiempo tiempoDos)
{
    tiempo tiempoTotal;
    int horas, minutos, segundos;
    tiempoTotal.minutos = 0;
    tiempoTotal.horas = 0;
    tiempoTotal.segundos = 0;

    segundos = tiempoUno.segundos + tiempoDos.segundos;

    if (segundos > 59)
    {
        tiempoTotal.minutos += 1;
        segundos -= 60;
    }

    minutos = tiempoUno.minutos + tiempoDos.minutos + tiempoTotal.minutos;

    if (minutos > 59)
    {
        tiempoTotal.horas += 1;
        minutos -= 60;
    }

    tiempoTotal.segundos = segundos;
    tiempoTotal.minutos = minutos;
    tiempoTotal.horas += tiempoUno.horas + tiempoDos.horas;
    return tiempoTotal;
}

int main ()
{
    SetConsoleOutputCP(65001);
    system("cls");
    tiempo tiempoUno, tiempoDos, tiempoTotal;
    cout << "--- TIEMPO UNO ---" << endl;
    tiempoUno = pedirDatos();
    system("cls");
    cout << "--- TIEMPO DOS ---" << endl;
    tiempoDos = pedirDatos();
    system("cls");
    tiempoTotal = sumaDeTiempos(tiempoUno, tiempoDos);
    cout << "--- TIEMPO TOTAL (SUMA DE AMBOS TIEMPOS) ---" << endl;
    cout << "Horas: " << tiempoTotal.horas << endl;
    cout << "Minutos: " << tiempoTotal.minutos << endl;
    cout << "Segundos: " << tiempoTotal.segundos << endl;
}