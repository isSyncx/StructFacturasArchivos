#include <stdio.h>
#include <string.h>
#include "funciones.h"

void leerCadena(char *cadena, int n){
    fflush(stdin);
    fgets(cadena,n,stdin);
    int len = strlen(cadena) - 1;
    cadena[len]='\0';
}

int leerEnteroConRango(int min, int max){
    int num;
    int val;
    do{
        val = scanf("%d",&num);
        if (val != 1 || num < min || num > max)
        {
            printf("El dato ingresado no es valido\n");
        }
    }while(val != 1 || num < min || num > max);
    return num;
}

int leerFlotanteConRango(float min, float max){
    float num;
    int val;
    do{
        val = scanf("%f",&num);
        if (val != 1 || num < min || num > max)
        {
            printf("El dato ingresado no es valido\n");
        }
    }while(val != 1 || num < min || num > max);
    return num;
}

int menu(){
    printf("Seleccione una opcion:\n");
    printf("1.Registrar Cliente\n");
    printf("2.Mostrar Clientes\n");
    printf("3.Registrar Producto\n");
    printf("4.Mostrar Productos\n");
    printf("5.Editar Producto\n");
    printf("6.Crear Factura\n");
    printf("7.Mostrar Facturas\n");
    printf("8.Salir\n");
    printf(">> ");
    int opc = leerEnteroConRango(1,8);
    return opc;
}

void registrarCliente(){
    Cliente cliente;
    printf("Ingrese el ID del cliente (1-10): ");
    cliente.id=leerEnteroConRango(1,10);
    printf("Ingrese el nombre del cliente: ");
    leerCadena(cliente.nombre,20);
    printf("Ingrese la direccion del cliente: ");
    leerCadena(cliente.direccion,50);
    guardarCliente(&cliente);
}

void registrarProducto(){
    Producto producto;
    printf("Ingrese el nombre del producto: ");
    leerCadena(producto.nombre,50);
    printf("Ingrese el stock del producto: ");
    producto.stock=leerEnteroConRango(1,1000);
    printf("Ingrese el precio del producto: ");
    producto.precio = leerFlotanteConRango(1,1000);
    producto.activo=1;
    guardarProducto(&producto);

}

void listarClientes(Cliente *clientes){
    int c = obtenerClientes(clientes);
    printf("#\tID\t\tNombre\t\tDireccion\n");
    for (int i = 0; i < c; i++)
    {
        printf("%d\t%d\t\t%s\t\t%s\n",i,
                                    clientes[i].id,
                                    clientes[i].nombre,
                                    clientes[i].direccion);
    }
}

void listarProductos(Producto *productos){
    int c = obtenerProductos(productos);
    printf("#\t\tNombre\t\tStock\t\tPrecio\n");
    for (int i = 0; i < c; i++)
    {
        printf("%d\t%s\t\t%d\t\t%.2f\n",i,
                                        productos[i].nombre,
                                        productos[i].stock,
                                        productos[i].precio);
    }
}



void guardarCliente(Cliente *cliente){
    FILE *f;
    f = fopen("clientes.dat","ab+");
    if (f==NULL)
    {
        printf("No se pudo abrir el archivo\n");
        return;
    }
    fwrite(cliente,sizeof(Cliente),1,f);
    fclose(f);
}

void guardarProducto(Producto *producto){
    FILE *f;
    f = fopen("productos.dat","ab+");
    if (f==NULL)
    {
        printf("No se pudo abrir el archivo\n");
        return;
    }
    fwrite(producto,sizeof(Producto),1,f);
    fclose(f);
}

int obtenerClientes(Cliente *clientes){
    FILE *f;
    f = fopen("clientes.dat","rb");
    if (f==NULL)
    {
        printf("No se pudo abrir el archivo\n");
        return 0;
    }
    int count = fread(clientes,sizeof(Cliente),5,f);
    fclose(f);
    return count;
}

int obtenerProductos(Producto *productos){
    FILE *f;
    f = fopen("productos.dat","rb");
    if (f==NULL)
    {
        printf("No se pudo abrir el archivo\n");
        return 0;
    }
    int count = fread(productos,sizeof(Producto),5,f);
    fclose(f);
    return count;
}
/* ===== funciones que faltaban ===== */

void listarProducto(Producto *productos){
    listarProductos(productos);
}
static int actualizarProductoPorIndice(int index, Producto *p){
    FILE *f = fopen("productos.dat","rb+");
    if (f == NULL){
        printf("No se pudo abrir el archivo\n");
        return 0;
    }
    fseek(f, index * (long)sizeof(Producto), SEEK_SET);
    int ok = fwrite(p, sizeof(Producto), 1, f);
    fclose(f);
    return ok;
}

/* Editar Producto */
void editarProducto(){
    Producto productos[5];
    int c = obtenerProductos(productos);
    if (c <= 0){
        printf("No hay productos registrados\n");
        return;
    }

    listarProductos(productos);
    printf("Seleccione el # del producto a editar (0-%d): ", c-1);
    int idx = leerEnteroConRango(0, c-1);

    printf("Que desea editar?\n");
    printf("1.Nombre\n2.Stock\n3.Precio\n4.Activo\n>> ");
    int opc = leerEnteroConRango(1,4);

    if (opc == 1){
        printf("Nuevo nombre: ");
        leerCadena(productos[idx].nombre, 50);
    } else if (opc == 2){
        printf("Nuevo stock: ");
        productos[idx].stock = leerEnteroConRango(0,1000);
    } else if (opc == 3){
        printf("Nuevo precio: ");
        productos[idx].precio = leerFlotanteConRango(1,1000);
    } else {
        printf("Activo (1=si, 0=no): ");
        productos[idx].activo = leerEnteroConRango(0,1);
    }

    if (actualizarProductoPorIndice(idx, &productos[idx]) == 1)
        printf("Producto actualizado\n");
    else
        printf("No se pudo actualizar el producto\n");
}

/* Guardar Factura */
void guardarFactura(Factura *factura){
    FILE *f = fopen("facturas.dat","ab+");
    if (f == NULL){
        printf("No se pudo abrir el archivo\n");
        return;
    }
    fwrite(factura, sizeof(Factura), 1, f);
    fclose(f);
}

/* Obtener Facturas */
int obtenerFacturas(Factura *facturas){
    FILE *f = fopen("facturas.dat","rb");
    if (f == NULL){
        printf("No se pudo abrir el archivo\n");
        return 0;
    }
    int count = fread(facturas, sizeof(Factura), 5, f);
    fclose(f);
    return count;
}

/* Crear Factura */
void crearFactura(){
    Cliente clientes[5];
    Producto productos[5];

    int cc = obtenerClientes(clientes);
    int cp = obtenerProductos(productos);

    if (cc <= 0){
        printf("No hay clientes registrados\n");
        return;
    }
    if (cp <= 0){
        printf("No hay productos registrados\n");
        return;
    }

    Factura factura;
    factura.total = 0;
    factura.numProd = 0;

    printf("Seleccione el cliente:\n");
    listarClientes(clientes);
    printf(">> ");
    int idxC = leerEnteroConRango(0, cc-1);
    factura.cliente = clientes[idxC];

    printf("Ingrese ID de factura: ");
    factura.id = leerEnteroConRango(1, 100000);

    int seguir = 1;
    while(seguir == 1 && factura.numProd < 5){
        printf("Seleccione producto:\n");
        listarProductos(productos);
        printf(">> ");
        int idxP = leerEnteroConRango(0, cp-1);

        if (productos[idxP].activo == 0){
            printf("Producto inactivo\n");
        } else if (productos[idxP].stock <= 0){
            printf("No hay stock\n");
        } else {
            printf("Cantidad (1-%d): ", productos[idxP].stock);
            int cant = leerEnteroConRango(1, productos[idxP].stock);

            factura.items[factura.numProd].producto = productos[idxP];
            factura.items[factura.numProd].cantidad = cant;
            factura.items[factura.numProd].precio = productos[idxP].precio * cant;

            factura.total += factura.items[factura.numProd].precio;
            factura.numProd++;

            productos[idxP].stock -= cant;
            actualizarProductoPorIndice(idxP, &productos[idxP]);
        }

        if (factura.numProd < 5){
            printf("Agregar otro producto? 1.Si/2.No: ");
            int op = leerEnteroConRango(1,2);
            seguir = (op == 1);
        }
    }

    guardarFactura(&factura);
    printf("Factura guardada. Total: %.2f\n", factura.total);
}

/* Mostrar Facturas */
void mostrarFacturas(){
    Factura facturas[5];
    int c = obtenerFacturas(facturas);
    if (c <= 0){
        printf("No hay facturas registradas\n");
        return;
    }

    for (int i = 0; i < c; i++){
        printf("\nFactura #%d\n", i);
        printf("ID: %d\n", facturas[i].id);
        printf("Cliente: %s (ID %d)\n", facturas[i].cliente.nombre, facturas[i].cliente.id);
        printf("Direccion: %s\n", facturas[i].cliente.direccion);
        printf("Items: %d\n", facturas[i].numProd);

        for (int j = 0; j < facturas[i].numProd; j++){
            printf("- %s | Cant: %d | Subtotal: %.2f\n",
                   facturas[i].items[j].producto.nombre,
                   facturas[i].items[j].cantidad,
                   facturas[i].items[j].precio);
        }
        printf("TOTAL: %.2f\n", facturas[i].total);
    }
}
