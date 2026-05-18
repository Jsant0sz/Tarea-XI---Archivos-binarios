#include <iostream>
#include <fstream>

using namespace std;

struct Producto {
    int Codigo;
    char nombre[40];
    char categoria[30];
    int stock;
    float precio;
    bool activo;
};

void registrarProducto();
void Listarproducto();
void mostrarEncabezado();
void pausarSistema();
void menu();

int main() {
    menu();
    return 0;
}

void menu() {
    int opcion;
    do {
        cout << "" << endl;
        cout << "=================================" << endl;
        cout << " SISTEMA DE VENTAS E INVENTARIO"<< endl;
        cout << "================================="<< endl;

        cout << "1. Registrar Producto"<< endl;
        cout << "2. Listar Producto"<< endl;
        cout << "3. Salir"<< endl;
        cout << "Seleccione una opcion: "<< endl;
        cin >> opcion;

        switch(opcion) {
            case 1:
                registrarProducto();
                break;
            case 2:
                Listarproducto();
                break;
            case 3:
                cout << "Programa finalizado..."<< endl;
                cout << "Desarrollado por: Jose Andres Santos Mota" << endl;

                break;
            default:
                cout << "Opcion invalida."<< endl;
        }
    } while(opcion != 3);
}

void registrarProducto() {
    Producto Productos;
    ofstream archivo("productos.dat", ios::binary | ios::app);

    if(!archivo) {
        cout << "Eror al abrir el archivo."<< endl;
        return;
    }

    cout << "========== REGISTRO =========="<< endl;
    cout << "ID: "<< endl;
    cin >> Productos.Codigo;
    cin.ignore();
    cout << "Nombre: "<< endl;
    cin.getline(Productos.nombre, 40);
    cout << "Categoria: "<< endl;
    cin.getline(Productos.categoria, 30);
    cout << "Stock: "<< endl;
    cin >> Productos.stock;
    cout << "Precio: "<< endl;
    cin >> Productos.precio;

    archivo.write((char*)&Productos, sizeof(Productos));
    archivo.close();
    cout << "Producto registrado correctamente."<< endl;
}

void Listarproducto() {
    Producto m;
    ifstream archivo("productos.dat", ios::binary);
    if(!archivo) {
        cout << "No existe producto almacenado."<< endl;
        return;
    }

    cout << "" << endl;
    cout << "" << endl;
    cout << "========== LISTADO =========="<< endl;
    while(archivo.read((char*)&m, sizeof(m))) {

        cout << "-------------------------"<< endl;
        cout << "ID: " << m.Codigo<< endl;
        cout << "Nombre: " << m.nombre<< endl;
        cout << "Cateogria: " << m.categoria<< endl;
        cout << "Stock: " << m.stock<< endl;
        cout << "Precio: " << m.precio << " Quetzales"<< endl;
        cout << "-------------------------"<< endl;
    }
    archivo.close();
}
