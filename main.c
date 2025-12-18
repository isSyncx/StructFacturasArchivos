#include <stdio.h>
#include "funciones.h"

int main (int argc, char *argv[]) {

    int opc1, opc2;

    do{
        opc1 = menu();

        switch (opc1)
        {
        case 1:
            registrarCliente();
            break;

        case 2: {
            Cliente clientes[5];
            listarClientes(clientes);
            break;
        }

        case 3:
            registrarProducto();
            break;

        case 4: {
            Producto productos[5];
            listarProducto(productos);
            break;
        }

     /* ===== opciones faltantes del menu ===== */
        case 5:
            editarProducto();
            break;

        case 6:
            crearFactura();
            break;

        case 7:
            mostrarFacturas();
            break;

        case 8:
            printf("Saliendo...\n");
            break;

        default:
            break;
        }

        printf("Desea seleccionar otra opcion 1.Si/2.No: ");
        opc2 = leerEnteroConRango(1,2);

    }while(opc2==1 && opc1!=8);

    return 0;
}
