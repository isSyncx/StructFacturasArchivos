typedef struct{
    char nombre[20];
    int id;
    char direccion[50];
}Cliente;

typedef struct{
    char nombre[50];
    int stock;
    float precio;
    int activo;
}Producto;

typedef struct{
    int cantidad;
    Producto producto;
    float precio;
}Item;

typedef struct{
    Cliente cliente;
    int numProd;
    Item items[5];
    int id;
    float total;
}Factura;

void leerCadena(char *cadena, int n);
int leerEnteroConRango(int min, int max);
int leerFlotanteConRango(float min, float max);
int menu();
void registrarCliente();
void listarClientes(Cliente *clientes);
void guardarCliente(Cliente *cliente);
int obtenerClientes(Cliente *clientes);
void guardarProducto(Producto *producto);
void registrarProducto();
void listarProductos(Producto *productos);
int obtenerProductos(Producto *productos);
/* ===== prototipos que faltaban ===== */
void listarProducto(Producto *productos);   
void editarProducto();                      
void crearFactura();                        
void mostrarFacturas();                    

void guardarFactura(Factura *factura);
int obtenerFacturas(Factura *facturas);