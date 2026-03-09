#include "CSVReader.h"

using namespace System;
using namespace System::IO;
using namespace System::Collections::Generic;

List<Estudiante^>^ CSVReader::leerCSV(String^ ruta)
{
    List<Estudiante^>^ lista = gcnew List<Estudiante^>();

    if (!File::Exists(ruta))
    {
        return lista;
    }

    array<String^>^ lineas = File::ReadAllLines(ruta);

    for (int i = 1; i < lineas->Length; i++) // saltar encabezado
    {
        array<String^>^ datos = lineas[i]->Split(',');

        if (datos->Length >= 5)
        {
            Estudiante^ e = gcnew Estudiante();

            e->nombre = datos[0];
            e->apellidoPaterno = datos[1];
            e->apellidoMaterno = datos[2];
            e->matricula = datos[3];
            e->curp = datos[4];

            lista->Add(e);
        }
    }

    return lista;
}