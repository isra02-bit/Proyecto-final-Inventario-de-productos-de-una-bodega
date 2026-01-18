#include <stdio.h>
#include "producto.h"
#include <string.h>


void menu() {
    printf("-------------------------\n");
    printf("\n   SISTEMA DE INVENTARIO\n");
    printf("-------------------------\n");
    printf("1. Registrar producto\n");
    printf("2. Listar productos\n");
    printf("3. Buscar producto\n");
    printf("4. Actualizar producto\n");
    printf("5. Eliminar producto\n");
    printf("6. Utilidad total\n");
    printf("7. Utilidad por producto\n");
    printf("8. Guardar cambios\n");
    printf("0. Salir del sistema\n");
    printf("Opcion: ");
 

}

int main() {
    Producto productos[1000];
    int n = 0, opcion;

    cargarArchivo(productos, &n);

    do {
        menu();
        scanf("%d", &opcion);

        switch (opcion) {
            case 1: registrarProducto(productos, &n); break;
            case 2: listarProductos(productos, n); break;
            case 3: buscarProducto(productos, n); break;
            case 4: actualizarProducto(productos, n); break;
            case 5: eliminarProducto(productos, &n); break;
            case 6:
                printf("Utilidad total: %.2f\n",
                       utilidadTotalInventario(productos, n));
                break;
                case 7:
        utilidadPorProducto(productos, n);
        break;

    case 8:
        guardarArchivo(productos, n);
        break;
  
            case 0: guardarArchivo(productos, n); break;
        }
    } while (opcion != 0);

    return 0;
}

// FUNCIONES 

void cargarArchivo(Producto productos[], int *n) {
    FILE *f = fopen("inventario.csv", "r");
    if (!f) return;

    char linea[256];
    fgets(linea, sizeof(linea), f); 

    while (fgets(linea, sizeof(linea), f)) {
        Producto p;
        sscanf(linea, "%15[^,],%49[^,],%49[^,],%f,%f,%d",
               p.codigo, p.nombre, p.categoria,
               &p.precio_compra, &p.precio_venta, &p.cantidad);
        productos[(*n)++] = p;
    }
    fclose(f);
}

void guardarArchivo(Producto productos[], int n) {
    FILE *f = fopen("inventario.csv", "w");
    fprintf(f, "codigo,nombre,categoria,precio_compra,precio_venta,cantidad\n");

    for (int i = 0; i < n; i++) {
        fprintf(f, "%s,%s,%s,%.2f,%.2f,%d\n",
                productos[i].codigo,
                productos[i].nombre,
                productos[i].categoria,
                productos[i].precio_compra,
                productos[i].precio_venta,
                productos[i].cantidad);
    }
    fclose(f);
}

float calcularUtilidadProducto(Producto p) {
    return (p.precio_venta - p.precio_compra) * p.cantidad;
}

int buscarPorCodigo(Producto productos[], int n, const char *codigo) {
    for (int i = 0; i < n; i++)
        if (strcmp(productos[i].codigo, codigo) == 0)
            return i;
    return -1;
}

void registrarProducto(Producto productos[], int *n) {
    Producto p;
    printf("Codigo: ");
    scanf("%15s", p.codigo);

    if (buscarPorCodigo(productos, *n, p.codigo) != -1) {
        printf("Error Codigo duplicado\n");
        return;
    }

    printf("Ingrese el Nombre del producto: ");
    scanf(" %49[^\n]", p.nombre);
    printf("Ingrese la Categoria: ");
    scanf(" %49[^\n]", p.categoria);

    do {
        printf("Ingrese elPrecio compra: ");
        scanf("%f", &p.precio_compra);
    } while (p.precio_compra <= 0);

    do {
        printf("Ingrese el Precio venta: ");
        scanf("%f", &p.precio_venta);
    } while (p.precio_venta <= p.precio_compra);

    do {
        printf("Ingrese la Cantidad: ");
        scanf("%d", &p.cantidad);
    } while (p.cantidad < 0);

    productos[*n] = p;
    (*n)++;
    printf(" Producto registrado\n");
}


void listarProductos(Producto productos[], int n) {
    printf("\n");
    printf("-------------------------------------------------------------------------------\n");
    printf("| %-6s | %-15s | %-15s | %-10s | %-10s | %-6s | %-10s |\n",
           "COD", "NOMBRE", "CATEGORIA", "P.COMP", "P.VENT", "CANT", "UTILIDAD");
    printf("-------------------------------------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        printf("| %-6s | %-15s | %-15s | %10.2f | %10.2f | %6d | %10.2f |\n",
               productos[i].codigo,
               productos[i].nombre,
               productos[i].categoria,
               productos[i].precio_compra,
               productos[i].precio_venta,
               productos[i].cantidad,
               calcularUtilidadProducto(productos[i]));
    }

    printf("-------------------------------------------------------------------------------\n");
}
void buscarProducto(Producto productos[], int n) {
    char busqueda[50];
    printf("Ingrese el  codigo o nombre del producto: ");
    scanf(" %49[^\n]", busqueda);

    for (int i = 0; i < n; i++) {
        if (strcmp(productos[i].codigo, busqueda) == 0 ||
            strstr(productos[i].nombre, busqueda)) {
            printf("Encontrado: %s - %s\n",
                   productos[i].codigo,
                   productos[i].nombre);
        }
    }
}

void actualizarProducto(Producto productos[], int n) {
    char codigo[16];
    printf("Ingrese el Codigo a actualizar: ");
    scanf("%15s", codigo);

    int i = buscarPorCodigo(productos, n, codigo);
    if (i == -1) {
        printf(" No existe el producto \n");
        return;
    }

    printf("Nuevo nombre de producto: ");
    scanf(" %49[^\n]", productos[i].nombre);
    printf("Nueva categoria: ");
    scanf(" %49[^\n]", productos[i].categoria);

    do {
        printf("Nuevo precio compra: ");
        scanf("%f", &productos[i].precio_compra);
    } while (productos[i].precio_compra <= 0);

    do {
        printf("Nuevo precio venta: ");
        scanf("%f", &productos[i].precio_venta);
    } while (productos[i].precio_venta <= productos[i].precio_compra);

    printf("Nueva cantidad: ");
    scanf("%d", &productos[i].cantidad);

    printf(" Producto actualizado\n");
}

void eliminarProducto(Producto productos[], int *n) {
    char codigo[16];
    printf("Ingrese elCodigo a eliminar: ");
    scanf("%15s", codigo);

    int i = buscarPorCodigo(productos, *n, codigo);
    if (i == -1) {
        printf(" El codigoNo existe\n");
        return;
    }

    for (int j = i; j < *n - 1; j++)
        productos[j] = productos[j + 1];

    (*n)--;
    printf(" Producto eliminado\n");
}

float utilidadTotalInventario(Producto productos[], int n) {
    float total = 0;
    for (int i = 0; i < n; i++)
        total += calcularUtilidadProducto(productos[i]);
    return total;
}

void utilidadPorProducto(Producto productos[], int n) {
    char codigo[16];
    printf("Ingrese el codigo del producto: ");
    scanf("%15s", codigo);

    int i = buscarPorCodigo(productos, n, codigo);
    if (i == -1) {
        printf(" Producto no encontrado\n");
        return;
    }

    float utilidad = calcularUtilidadProducto(productos[i]);

    printf("-------------------------------\n");
    printf("\n--- UTILIDAD DEL PRODUCTO ---\n");
    printf("-------------------------------\n");
    printf("Codigo: %s\n", productos[i].codigo);
    printf("Nombre: %s\n", productos[i].nombre);
    printf("Precio compra: %.2f\n", productos[i].precio_compra);
    printf("Precio venta: %.2f\n", productos[i].precio_venta);
    printf("Cantidad: %d\n", productos[i].cantidad);
    printf("Utilidad: %.2f\n", utilidad);
}