#include <iostream>
#include <fstream>
using namespace std;

double calcularSubtotal(int cantidad, double precio){
    return cantidad * precio;
}

double calcularDescuento(double subtotal, int tipoPago){
    double descuento = 0.0;
    //5% si el subtotal es >= Q500
    if(subtotal >= 500){
        descuento += subtotal * 0.05;
    }
    //2% adicional si paga en efectivo(1) y el subtotal es >= Q300
    if(tipoPago == 1 && subtotal >= 300){
        descuento += subtotal * 0.02;
    }
    return descuento;
}

double calcularTotal(double subtotal, double descuento){
    return subtotal - descuento;
}

void imprimirSeparador(){
    for(int i = 0; i < 50; i++){
        cout << " - ";
    }
    cout << "\n";
}

void mostrarMenu(){
    imprimirSeparador();
    cout << "Parcial II --- Sistema de Control de Ventas\n";
    imprimirSeparador();
    cout << "1. Registrar una venta\n" <<
    "2. Mostrar todas las ventas hechas\n" <<
    "3. Generar un reporte general\n" <<
    "4. Buscar ventas por monto realizado\n" <<
    "5. Salir del programa...\n" <<
    "Seleccione una opcion => ";
}

void registrarVenta(){
    string cliente, producto;
    int cantidad = 0, tipoPago = 0;
    double precio = 0.0;

    cin.ignore();

    cout << "\nNombre del cliente => ";
    getline(cin, cliente);
    cout << "\nNombre del producto => ";
    getline(cin, producto);

    while(true){
        cout << "Cantidad (ingrese -1 para cancelar) => ";
        cin >> cantidad;

        if(cantidad == -1){
            cout << "Registro de venta cancelado...\n";
            break;
        }
        if(cantidad <= 0){
            cout << "Error. La cantidad debe ser mayor a 0...\n";
            continue;
        }

        cout << "Precio Unitario => Q.";
        cin >> precio;
        if(precio <= 0){
            cout << "Error. El precio debe ser mayor a 0...\n";
            continue;
        }

        cout << "Tipo de Pago (1 = Efectivo, 2 = Tarjeta, 3 = Transferencia) => ";
        cin >> tipoPago;
        if(tipoPago < 1 || tipoPago > 3){
            cout << "Error. No existe ese tipo de pago...\n";
            continue;
        }
    break;
    }

    if(cantidad == -1) return;

    double subtotal = calcularSubtotal(cantidad, precio);
    double descuento = calcularDescuento(subtotal, tipoPago);
    double total = calcularTotal(subtotal, descuento);

    string nombrePago = (tipoPago == 1) ? "Efectivo" : (tipoPago == 2) ? "Tarjeta" : "Transferencia";

    ofstream archivo("ventas.txt", ios::app);
    archivo << cliente << "," << producto << "," << cantidad << "," <<
    precio << "," << subtotal << "," << descuento << "," << total <<
    "," << nombrePago << "\n";
    archivo.close();

    cout << "Venta registrada y guardada con exito...\n";
}

void mostrarVenta(){
    ifstream archivo("ventas.txt");
    string linea;

    cout << "\n";
    imprimirSeparador();
    cout << "Listado de Ventas Registradas\n";
    imprimirSeparador();

    while(getline(archivo, linea)){
        cout << linea << "\n";
    }

    archivo.close();
}

void generarReporte() {
    ifstream archivo("ventas.txt");

    int totalVentas = 0;
    double sumaTotal = 0.0;
    int contEfectivo = 0, contTarjeta = 0, contTransferencia = 0;
    int ventasConDescuento = 0;

    string cliente, producto, pago;
    int cantidad;
    double precio, subtotal, descuento, total;
    char coma;

    while (getline(archivo, cliente, ',')) {
        getline(archivo, producto, ',');
        
        archivo >> cantidad >> coma >> precio >> coma >> subtotal >> coma >> descuento >> coma >> total >> coma;
        
        getline(archivo, pago);

        totalVentas++;
        sumaTotal += total;

        if (descuento > 0) {
            ventasConDescuento++;
        }

        if (pago == "Efectivo") contEfectivo++;
        else if (pago == "Tarjeta") contTarjeta++;
        else if (pago == "Transferencia") contTransferencia++;
    }
    
    archivo.close();

    cout << "\n";
    imprimirSeparador();
    cout << "Reporte General de Ventas\n";
    imprimirSeparador();

    if(totalVentas > 0){
        cout << "1. Total de ventas registradas => " << totalVentas << "\n"
        << "2. Suma total vendida => Q." << sumaTotal << "\n"
        << "3. Promedio de venta => Q." << (sumaTotal / totalVentas) << "\n"
        << "4. Ventas por tipo de pago:\n" <<
        "=> Efectivo => " << contEfectivo << "\n" <<
        "=> Tarjeta => " << contTarjeta << "\n" <<
        "=> Transferencia => " << contTransferencia << "\n" <<
        "5. Ventas que recibieron un descuento => " << ventasConDescuento << "\n";
    } else {
        cout << "No se ha registrado ninguna venta";
    }
}

void buscarVenta(){
    double montoBuscado;
    cout << "\nIngrese el monto minimo para buscar => Q.";
    cin >> montoBuscado;

    ifstream archivo("ventas.txt");
    string cliente, producto, pago;
    int cantidad;
    double precio, subtotal, descuento, total;
    char coma;
    bool encontradas = false;

    cout << "\n";
    imprimirSeparador();
    cout << "Ventas mayores o iguales a Q." << montoBuscado << "\n";
    imprimirSeparador();

    while(getline(archivo, cliente, ',')){
        getline(archivo, producto, ',');

        archivo >> cantidad >> coma >> precio >> coma >> subtotal >> coma >> descuento >>
        coma >> total >> coma;

        getline(archivo, pago);

        if(total >= montoBuscado){
            cout << cliente << " , " << producto << " , " << cantidad << " , " <<
            precio << " , " << subtotal << " , " << descuento << " , " <<
            total << " , " << pago << "\n";
            encontradas = true;
        }
    }
    archivo.close();
    if(!encontradas){
        cout << "No se encontraron ventas que cumplan la condicion\n";
    }
}

int main(){
    int opcion;
    do{
        mostrarMenu();
        cin >> opcion;

        switch(opcion){
            case 1:
            registrarVenta();
            break;
            case 2:
            mostrarVenta();
            break;
            case 3:
            generarReporte();
            break;
            case 4:
            buscarVenta();
            break;
            case 5:
            cout << "Guardado con exito y saliendo del sistema...\n";
            break;
            default:
            cout << "Error. Opcion invalida, intente de nuevo...\n";
        }
    }while(opcion !=5);
    return 0;
}