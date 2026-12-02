// Materia: Programación I, Paralelo 4
// Autor: Dylan Ariel Morales Su 
// Fecha creación: 2/12/2026
// Número de ejercicio: 4

#include <iostream>
#include <windows.h>
#include <fstream>
#include <string>

using namespace std;

struct structEstudiante
{
    char carnet[15];
    char nombres[30];
    char apellidos[30];
    char materia[30];
    int paralelo;
};

double convertirDecimal (string texto)
{
    double entero = 0;
    double decimal = 0;
    double divisor = 1;
    bool punto = false;

    for (int i = 0; i < texto.size(); i ++)
    {
        if (texto[i] == '.')
        {
            punto = true;
        }
        else if (texto[i] >= '0' && texto[i] <= '9')
        {
            if (!punto)
            {
                entero = entero * 10 + (texto[i] - '0');
            }
            else
            {
                divisor = divisor * 10;
                decimal = decimal + (texto[i] - '0') / divisor;
            }
        }
    }
    return entero + decimal;
}

int convertirEntero (string texto)
{
    int numero = 0;
    for (int i = 0; i < texto.size(); i ++)
    {
        if (texto[i] >= '0' && texto[i] <= '9')
        {
            numero = numero * 10 + (texto[i] - '0');
        }
    }
    return numero;
}

string quitarEspaciosExtremos (string texto)
{
    int inicio = 0;
    int fin = texto.size() - 1;
    while (inicio <= fin && texto[inicio] == ' ')
    {
        inicio ++;
    }
    while (fin >= inicio && texto[fin] == ' ')
    {
        fin --;
    }
    string limpio = "";
    for (int i = inicio; i <= fin; i ++)
    {
        limpio += texto[i];
    }
    return limpio;
}

bool existeEstudiante (string archivoEstudiantes, string carnetBuscado, string materiaBuscada, int paraleloBuscado)
{
    ifstream archivoLectura;
    structEstudiante estudiante;
    archivoLectura.open(archivoEstudiantes, ios::in | ios::binary);

    while (archivoLectura.read((char*)&estudiante, sizeof(structEstudiante)))
    {
        if (string(estudiante.carnet) == carnetBuscado &&
            string(estudiante.materia) == materiaBuscada &&
            estudiante.paralelo == paraleloBuscado)
        {
            archivoLectura.close();
            return true;
        }
    }

    archivoLectura.close();
    return false;
}

void adicionarEstudiante (string archivoEstudiantes)
{
    system("cls");
    structEstudiante estudiante;
    ofstream archivoEscritura;

    cout << "--- ADICIONAR ESTUDIANTE ---" << endl;
    cout << "Ingrese el Carnet de Identidad: ";
    cin.getline(estudiante.carnet, 15);
    cout << "Ingrese los Nombres: ";
    cin.getline(estudiante.nombres, 30);
    cout << "Ingrese los Apellidos: ";
    cin.getline(estudiante.apellidos, 30);
    cout << "Ingrese la Materia: ";
    cin.getline(estudiante.materia, 30);
    cout << "Ingrese el Paralelo: ";
    cin >> estudiante.paralelo;
    cin.ignore();

    if (existeEstudiante(archivoEstudiantes, string(estudiante.carnet), string(estudiante.materia), estudiante.paralelo))
    {
        cout << "El estudiante ya esta registrado en esa materia y paralelo." << endl;
    }
    else
    {
        archivoEscritura.open(archivoEstudiantes, ios::out | ios::binary | ios::app);
        archivoEscritura.write((char*)&estudiante, sizeof(structEstudiante));
        archivoEscritura.close();
        cout << "Estudiante registrado correctamente." << endl;
    }
    system("pause");
}

void listadoEstudiantes (string archivoEstudiantes, string archivoNotas)
{
    system("cls");
    ifstream archivoEst;
    structEstudiante estudiante;
    double sumaPromedios = 0;
    int cantidadEstudiantes = 0;

    cout << "CARNET\tNOMBRES\t\tAPELLIDOS\tMATERIA\t\tPARALELO\tNOTA HABILITACION\tESTADO" << endl;

    archivoEst.open(archivoEstudiantes, ios::in | ios::binary);

    while (archivoEst.read((char*)&estudiante, sizeof(structEstudiante)))
    {
        ifstream leerNotas;
        string lineaDeTexto;
        double notaHabilitacion = 0;
        bool tieneNotaMenor60 = false;
        bool tieneNotas = false;

        leerNotas.open(archivoNotas);
        while (getline(leerNotas, lineaDeTexto))
        {
            int pos1 = lineaDeTexto.find(";", 0);
            int pos2 = lineaDeTexto.find(";", pos1 + 1);
            int pos3 = lineaDeTexto.find(";", pos2 + 1);
            int pos4 = lineaDeTexto.find(";", pos3 + 1);

            if (pos1 != -1 && pos2 != -1 && pos3 != -1 && pos4 != -1)
            {
                string ciLeido = "";
                for (int i = 0; i < pos1; i ++)
                {
                    ciLeido += lineaDeTexto[i];
                }
                ciLeido = quitarEspaciosExtremos(ciLeido);

                string matLeida = "";
                for (int i = pos1 + 1; i < pos2; i ++)
                {
                    matLeida += lineaDeTexto[i];
                }
                matLeida = quitarEspaciosExtremos(matLeida);

                string parTexto = "";
                for (int i = pos2 + 1; i < pos3; i ++)
                {
                    parTexto += lineaDeTexto[i];
                }
                int parLeido = convertirEntero(parTexto);

                string notaTexto = "";
                for (int i = pos3 + 1; i < pos4; i ++)
                {
                    notaTexto += lineaDeTexto[i];
                }
                double notaLeida = convertirDecimal(notaTexto);

                string porcTexto = "";
                for (int i = pos4 + 1; i < lineaDeTexto.size(); i ++)
                {
                    porcTexto += lineaDeTexto[i];
                }
                double porcLeido = convertirDecimal(porcTexto);

                if (ciLeido == string(estudiante.carnet) &&
                    matLeida == string(estudiante.materia) &&
                    parLeido == estudiante.paralelo)
                {
                    tieneNotas = true;
                    notaHabilitacion += notaLeida * (porcLeido / 100.0);
                    if (notaLeida < 60)
                    {
                        tieneNotaMenor60 = true;
                    }
                }
            }
        }
        leerNotas.close();

        string estado;
        if (!tieneNotas)
        {
            estado = "SIN NOTAS";
        }
        else if (tieneNotaMenor60)
        {
            estado = "NO HABILITADO, TIENE UNA NOTA MENOR A 60";
        }
        else if (notaHabilitacion >= 60)
        {
            estado = "HABILITADO";
        }
        else
        {
            estado = "NO HABILITADO";
        }

        cout << estudiante.carnet << "\t"
             << estudiante.nombres << "\t\t"
             << estudiante.apellidos << "\t\t"
             << estudiante.materia << "\t"
             << estudiante.paralelo << "\t\t"
             << notaHabilitacion << "\t\t\t"
             << estado << endl;

        sumaPromedios += notaHabilitacion;
        cantidadEstudiantes += 1;
    }

    archivoEst.close();

    cout << endl;
    if (cantidadEstudiantes > 0)
    {
        cout << "Promedio de las notas de habilitacion: " << sumaPromedios / cantidadEstudiantes << endl;
    }
    cout << endl;
    system("pause");
}

void eliminarEstudiante (string archivoEstudiantes)
{
    system("cls");
    ifstream archivoLectura;
    ofstream archivoTemp;
    structEstudiante estudiante;
    char carnetBuscado[15];
    bool encontrado = false;

    cout << "--- ELIMINAR UN ESTUDIANTE ---" << endl;
    cout << "Ingrese el Carnet de Identidad del estudiante a eliminar: ";
    cin.getline(carnetBuscado, 15);

    archivoLectura.open(archivoEstudiantes, ios::in | ios::binary);
    archivoTemp.open("TEMP.BIN", ios::out | ios::binary);

    while (archivoLectura.read((char*)&estudiante, sizeof(structEstudiante)))
    {
        if (string(estudiante.carnet) == string(carnetBuscado))
        {
            encontrado = true;
        }
        else
        {
            archivoTemp.write((char*)&estudiante, sizeof(structEstudiante));
        }
    }

    archivoLectura.close();
    archivoTemp.close();

    if (encontrado)
    {
        ifstream leerTemp;
        ofstream escribirOriginal;
        leerTemp.open("TEMP.BIN", ios::in | ios::binary);
        escribirOriginal.open(archivoEstudiantes, ios::out | ios::binary);

        while (leerTemp.read((char*)&estudiante, sizeof(structEstudiante)))
        {
            escribirOriginal.write((char*)&estudiante, sizeof(structEstudiante));
        }

        leerTemp.close();
        escribirOriginal.close();
        cout << "Estudiante eliminado correctamente." << endl;
    }
    else
    {
        cout << "No se encontro ningun estudiante con ese carnet." << endl;
    }
    system("pause");
}

void adicionarNotas (string archivoEstudiantes, string archivoNotas)
{
    system("cls");
    ofstream archivoEscritura;
    string carnet, materia;
    int paralelo;
    double nota, porcentaje;

    cout << "--- ADICIONAR NOTAS HABILITACION ---" << endl;
    cout << "Ingrese el Carnet de Identidad: ";
    getline(cin, carnet);
    cout << "Ingrese la Materia: ";
    getline(cin, materia);
    cout << "Ingrese el Paralelo: ";
    cin >> paralelo;
    cin.ignore();

    if (!existeEstudiante(archivoEstudiantes, carnet, materia, paralelo))
    {
        cout << "No existe un estudiante registrado con esos datos." << endl;
    }
    else
    {
        cout << "Ingrese la nota (sobre 100): ";
        cin >> nota;
        cout << "Ingrese el porcentaje (ej: 33.33): ";
        cin >> porcentaje;
        cin.ignore();

        archivoEscritura.open(archivoNotas, ios::app);
        archivoEscritura << carnet << "; " << materia << "; " << paralelo << "; " << nota << "; " << porcentaje << endl;
        archivoEscritura.close();

        cout << "Nota registrada correctamente." << endl;
    }
    system("pause");
}

int main ()
{
    SetConsoleOutputCP(65001);
    string archivoEstudiantes = "ESTUDIANTES.BIN";
    string archivoNotas = "NOTAS.TXT";
    int opcion;

    do
    {
        system("cls");
        cout << "MENU NOTAS UCB" << endl;
        cout << "1. Adicionar Estudiante" << endl;
        cout << "2. Listado de Estudiantes Habilitados" << endl;
        cout << "3. Eliminar un Estudiante" << endl;
        cout << "4. Adicionar notas habilitacion" << endl;
        cout << "5. Salir" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;
        cin.ignore();

        switch (opcion)
        {
            case 1:
                adicionarEstudiante(archivoEstudiantes);
                break;
            case 2:
                listadoEstudiantes(archivoEstudiantes, archivoNotas);
                break;
            case 3:
                eliminarEstudiante(archivoEstudiantes);
                break;
            case 4:
                adicionarNotas(archivoEstudiantes, archivoNotas);
                break;
            case 5:
                cout << "Saliendo del programa..." << endl;
                break;
            default:
                cout << "Opcion no valida." << endl;
                system("pause");
                break;
        }
    }
    while (opcion != 5);

    return 0;
}
