#pragma once

#include "CSVReader.h"

namespace ProyectoCSV {

    using namespace System;
    using namespace System::Windows::Forms;
    using namespace System::Collections::Generic;

    public ref class Form1 : public Form
    {
    private:

        DataGridView^ tabla;
        Button^ btnCargar;
        Button^ btnOrdenarNombre;
        Button^ btnOrdenarMatricula;

        List<Estudiante^>^ estudiantes;

    public:

        Form1()
        {
            InitializeComponent();
            estudiantes = gcnew List<Estudiante^>();
        }

    private:

        void InitializeComponent()
        {
            this->Text = "Lectura CSV";
            this->Width = 800;
            this->Height = 500;

            tabla = gcnew DataGridView();
            tabla->Location = Drawing::Point(20, 20);
            tabla->Width = 740;
            tabla->Height = 300;
            tabla->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;

            tabla->Columns->Add("Nombre", "Nombre");
            tabla->Columns->Add("ApellidoP", "Apellido Paterno");
            tabla->Columns->Add("ApellidoM", "Apellido Materno");
            tabla->Columns->Add("Matricula", "Matricula");
            tabla->Columns->Add("CURP", "CURP");

            btnCargar = gcnew Button();
            btnCargar->Text = "Cargar CSV";
            btnCargar->Location = Drawing::Point(20, 350);
            btnCargar->Size = Drawing::Size(150, 40);
            btnCargar->Click += gcnew EventHandler(this, &Form1::cargarCSV);

            btnOrdenarNombre = gcnew Button();
            btnOrdenarNombre->Text = "Ordenar por Nombre";
            btnOrdenarNombre->Location = Drawing::Point(150, 350);
            btnOrdenarNombre->Size = Drawing::Size(180, 40);
            btnOrdenarNombre->Click += gcnew EventHandler(this, &Form1::ordenarNombre);

            btnOrdenarMatricula = gcnew Button();
            btnOrdenarMatricula->Text = "Ordenar por Matricula";
            btnOrdenarMatricula->Location = Drawing::Point(320, 350);
            btnOrdenarMatricula->Size = Drawing::Size(190, 40);
            btnOrdenarMatricula->Click += gcnew EventHandler(this, &Form1::ordenarMatricula);

            this->Controls->Add(tabla);
            this->Controls->Add(btnCargar);
            this->Controls->Add(btnOrdenarNombre);
            this->Controls->Add(btnOrdenarMatricula);
        }

        void mostrarDatos()
        {
            tabla->Rows->Clear();

            for each (Estudiante ^ e in estudiantes)
            {
                tabla->Rows->Add(
                    e->nombre,
                    e->apellidoPaterno,
                    e->apellidoMaterno,
                    e->matricula,
                    e->curp
                );
            }
        }

        void cargarCSV(Object^ sender, EventArgs^ e)
        {
            estudiantes = CSVReader::leerCSV("estudiantes.csv");
            mostrarDatos();
        }

        void ordenarNombre(Object^ sender, EventArgs^ e)
        {
            estudiantes->Sort(gcnew Comparison<Estudiante^>(this, &Form1::compararNombre));
            mostrarDatos();
        }

        void ordenarMatricula(Object^ sender, EventArgs^ e)
        {
            estudiantes->Sort(gcnew Comparison<Estudiante^>(this, &Form1::compararMatricula));
            mostrarDatos();
        }

        int compararNombre(Estudiante^ a, Estudiante^ b)
        {
            return String::Compare(a->nombre, b->nombre);
        }

        int compararMatricula(Estudiante^ a, Estudiante^ b)
        {
            return String::Compare(a->matricula, b->matricula);
        }

    };
}