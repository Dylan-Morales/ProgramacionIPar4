// Materia: Programación I, Paralelo 4
// Autor: Dylan Ariel Morales Su
// Carrera del estudiante: Ingeniería de sistemas
// Fecha creación: 04/11/2026

#include <iostream>
#include <windows.h>

using namespace std;

struct jugador 
{
    char nickname [31];
    int nivel, experiencia;
};


jugador pedirDatos ()
{
    jugador jugadorUno;
    bool validarNickname = false;

    while (!validarNickname)
    {
        cout << "Ingrese el nickname del jugador: " << endl;
        cin.getline(jugadorUno.nickname, 31);

        int caracteres = 0;
        while(jugadorUno.nickname[caracteres] != '\0') // validamos el tamaño del nickname :VV
        {
            caracteres += 1;
        }

        if (caracteres == 0)
            cout << "El nickname del jugador no puede estar vacío " << endl;

        if (caracteres >= 30)
        {
            cout << "El nickname del jugador no puede superar los 30 caracteres " << endl;
            cin.clear();
            cin.ignore(1000, '\n'); // investigacion propia. Se usa para borrar todos los caracteres puestos, si se supera el limite
        }
        if (caracteres > 0 && caracteres < 30)
        {
            cout << "Nickname registrado correctamente " << endl;  
            validarNickname = true;
        }

    }

    cout << "Ingrese el nivel de este jugador: " << endl;
    cin >> jugadorUno.nivel;

    while (jugadorUno.nivel < 1)
    {
        cout << "Ingrese un nivel mayor a 0: " << endl;
        cin >> jugadorUno.nivel;
    }

    jugadorUno.experiencia = 0;
    
    return jugadorUno;
}

void aumentarExperiencia (jugador &jugadorUno)
{
    int experiencia = 0;
    cout << "Ingrese la experiencia que le quiere dar al jugador " << endl;
    cin >> experiencia;
    while (experiencia < 1)
    {
        cout << "Ingrese puntos de experiencia mayores a 0 " << endl;
        cin >> experiencia;
    }


    system("cls");
    cout << "---DATOS ANTES DE INGRESAR LOS PUNTOS DE EXPERIENCIA---" << endl;
    cout << "Nickname: " << jugadorUno.nickname << endl;
    cout << "Nivel: " << jugadorUno.nivel << endl;
    cout << "Puntos de experiencia: " << jugadorUno.experiencia << endl;
    system("pause");

    jugadorUno.experiencia += experiencia;

    while (jugadorUno.experiencia >= 100)
    {
        jugadorUno.nivel += 1;
        jugadorUno.experiencia -= 100;
    }

    cout << "---DATOS DESPUES DE INGRESAR LOS PUNTOS DE EXPERIENCIA---" << endl;
    cout << "Nickname: " << jugadorUno.nickname << endl;
    cout << "Nivel: " << jugadorUno.nivel << endl;
    cout << "Puntos de experiencia: " << jugadorUno.experiencia << endl;

}

int main ()
{
    SetConsoleOutputCP(65001);
    system("cls");
    jugador jugadorUno = pedirDatos ();
    aumentarExperiencia (jugadorUno);
}