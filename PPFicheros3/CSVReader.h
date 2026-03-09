#pragma once

#include "Estudiante.h"

using namespace System;
using namespace System::Collections::Generic;

public ref class CSVReader
{
public:
    static List<Estudiante^>^ leerCSV(String^ ruta);
};