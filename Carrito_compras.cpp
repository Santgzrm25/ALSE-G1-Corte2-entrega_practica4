#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Producto {
public:
    string nombre;
    double precio;
    int stock;
    Producto(string n, double p, int s) {
        nombre = n;
        precio = p;
        stock = s;
    }
};

class ItemCarrito {
public:
    Producto producto;
    int cantidad;
    ItemCarrito(Producto p, int c) : producto(p), cantidad(c) {}
};

class CarritoCompras {
private:
    vector<ItemCarrito> items;
    vector<Producto> inventario;
public:
    CarritoCompras() {
        inventario.push_back(Producto("Laptop", 2500.0, 5));
        inventario.push_back(Producto("Mouse", 50.0, 10));
        inventario.push_back(Producto("Teclado", 120.0, 4));
        inventario.push_back(Producto("Monitor", 800.0, 3));
    }

    void mostrarInventario() {
        cout << "\nInventario disponible:\n";
        for (size_t i = 0; i < inventario.size(); i++) {
            cout << i + 1 << ". " << inventario[i].nombre 
                 << " - $" << inventario[i].precio
                 << " (Stock: " << inventario[i].stock << ")\n";
        }
    }

    void agregarProducto() {
        mostrarInventario();
        int opcion, cantidad;
        cout << "\nIngrese el número del producto que desea agregar: ";
        cin >> opcion;
        if (opcion < 1 || opcion > (int)inventario.size()) {
            cout << "Opción no válida.\n";
            return;
        }
        cout << "Ingrese la cantidad: ";
        cin >> cantidad;
        Producto &prod = inventario[opcion - 1];

        if (cantidad <= prod.stock && cantidad > 0) {
            prod.stock -= cantidad;
            items.push_back(ItemCarrito(prod, cantidad));
            cout << "Producto agregado al carrito.\n";
        } else {
            cout << "Stock insuficiente o cantidad inválida.\n";
        }
    }

    void eliminarProducto() {
        if (items.empty()) {
            cout << "\nEl carrito está vacío.\n";
            return;
        }
        mostrarCarrito();
        string nombre;
        cout << "\nIngrese el nombre del producto a eliminar: ";
        cin.ignore();
        getline(cin, nombre);
        for (auto it = items.begin(); it != items.end(); ++it) {
            if (it->producto.nombre == nombre) {
                cout << "Producto eliminado: " << it->producto.nombre << endl;
                it->producto.stock += it->cantidad;
                items.erase(it);
                return;
            }
        }
        cout << "Producto no encontrado en el carrito.\n";
    }

    double calcularTotal() {
        double total = 0.0;
        for (auto &item : items) {
            total += item.producto.precio * item.cantidad;
        }
        return total;
    }

    void mostrarCarrito() {
        cout << "\nCarrito de Compras:\n";
        if (items.empty()) {
            cout << "(Vacío)\n";
            return;
        }
        for (auto &item : items) {
            cout << "- " << item.producto.nombre << " x" << item.cantidad 
                 << " = $" << item.producto.precio * item.cantidad << endl;
        }
        cout << "Total actual: $" << calcularTotal() << endl;
    }

    void menu() {
        int opcion;
        do {
            cout << "       MENÚ DEL CARRITO     \n";
            cout << "==============================\n";
            cout << "\n1. Ver inventario\n";
            cout << "2. Agregar producto\n";
            cout << "3. Eliminar producto\n";
            cout << "4. Mostrar carrito\n";
            cout << "5. Calcular total\n";
            cout << "6. Salir\n";
            cout << "Seleccione una opción: ";
            cin >> opcion;
            switch (opcion) {
                case 1:
                    mostrarInventario();
                    break;
                case 2:
                    agregarProducto();
                    break;
                case 3:
                    eliminarProducto();
                    break;
                case 4:
                    mostrarCarrito();
                    break;
                case 5:
                    cout << "\nTotal a pagar: $" << calcularTotal() << endl;
                    break;
                case 6:
                    cout << "\nGracias por usar el carrito de compras.\n";
                    break;
                default:
                    cout << "Opción no válida.\n";
            }
        } while (opcion != 6);
    }
};

int main() {
    CarritoCompras carrito;
    carrito.menu();
    return 0;
}