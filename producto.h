#ifndef PRODUCTO_H
#define PRODUCTO_H

typedef struct {
    char codigo[16];
    char nombre[50];
    char categoria[50];
    float precio_compra;
    float precio_venta;
    int cantidad;
} Producto;

/* DECLARACION DE FUNCIONES */

float calcularUtilidadProducto(Producto p);
int buscarPorCodigo(Producto productos[], int n, const char *codigo);
void listarProductos(Producto productos[], int n);
void registrarProducto(Producto productos[], int *n);
void buscarProducto(Producto productos[], int n);
void actualizarProducto(Producto productos[], int n);
void eliminarProducto(Producto productos[], int *n);
float utilidadTotalInventario(Producto productos[], int n);
void utilidadPorProducto(Producto productos[], int n);

void cargarArchivo(Producto productos[], int *n);
void guardarArchivo(Producto productos[], int n);

#endif
