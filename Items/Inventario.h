#pragma once
#include <vector>
#include <memory>
#include "Item.h"

class Personaje; // Forward declaration para evitar dependencias circulares

class Inventario {
private:
	std::vector<std::unique_ptr<Item>> _itemsGuardados; // Si un slot tiene un ítem, el unique_ptr lo protege. Si está vacío, guardará nullptr.
    int _capacidadMaxima;     // Cuántos espacios independientes tiene la mochila (Ej: 20)
	int _casilleroSeleccionado; // Índice del slot actualmente seleccionado por el jugador (para usar o tirar el ítem)

public:
    // Constructor: por defecto le damos 20 espacios, pero puede cambiar
    Inventario(int capacidad = 20);
    ~Inventario() = default;

    // 🎒 Métodos principales para interactuar con el juego
    // 
    // 1. Recibe el unique_ptr por VALOR. Significa: "Quien me pase este ítem me está regalando su propiedad"
    bool agarrarItem(std::unique_ptr<Item> nuevoItem);
    bool tirarItem(int idItem, int cantidad);

    // 2. Devuelve un unique_ptr. Significa: "Saco el ítem de las bolsas y te transfiero el título de propiedad a vos"
    std::unique_ptr<Item> extraerItemPorIndice();

    // Le pasamos el índice del vector y el jugador que va a usar o consumir el item
    void usarItem(int indice, Personaje& jugador);

    // 🔍 Métodos auxiliares (Claves para el farmeo y la interfaz)
    int getCantidadTotal(int idItem) const;
    void vaciar();
	
    TipoItem getItemTipo(int indice) const; // Devuelve el tipo del ítem en ese slot (para mostrar el tooltip correcto en la UI)

	void setCasilleroSeleccionado(int indice) { _casilleroSeleccionado = indice; } // Permite que la UI o el GameManager le digan al inventario qué slot está seleccionado
	int getCasilleroSeleccionado() const { return _casilleroSeleccionado; } // Permite que la UI o el GameManager sepan qué slot está seleccionado

    // Getter constante para que el GameManager o la UI puedan chusmear qué hay dentro sin modificarlo
    const std::vector<std::unique_ptr<Item>>& getSlots() const { return _itemsGuardados; }
};