#include "ItemsMundo.h"
#include "Personaje.h"
#include "Input.h"
#include <iostream>

ItemsMundo::~ItemsMundo() {
    limpiarMundo();
}

// Borramos la RAM de cada item que quedo tirado en el piso del nivel anterior
void ItemsMundo::limpiarMundo() {
    _itemsEnMundo.clear();
}

void ItemsMundo::agregarItemAlMundo(std::unique_ptr<Item> nuevoItem, float x, float y, sf::FloatRect hitboxCustom) {
	if (nuevoItem != nullptr) {
        nuevoItem->colocarEnMundo(x, y, hitboxCustom); // Le decimos al item que actualice sus coordenadas espaciales
		_itemsEnMundo.push_back(std::move(nuevoItem)); // std::move mueve la propiedad del item a otra entidad
	}
}

void ItemsMundo::dibujarItems(sf::RenderWindow& ventana) const {
    for (const auto& item : _itemsEnMundo) {
        if(item != nullptr) {
           item->dibujar(ventana);
        }
    }
}

void ItemsMundo::chequearInteracciones(Personaje& jugador, const Input& input) {
    if (input.quiereInteractuar()) {

        int totalItems = static_cast<int>(_itemsEnMundo.size());

        for (int i = totalItems - 1; i >= 0; i--) {
            if (_itemsEnMundo[i] != nullptr && jugador.getBounds().intersects(_itemsEnMundo[i]->getBounds())) {

                // CASO A: Es un ítem agarrable que el jugador puede llevar en su inventario
                if (_itemsEnMundo[i]->esAgarrable()) {

                    // 🌟 TRUCO DE SEGURIDAD: Extraemos el ítem temporalmente del suelo.
                    std::unique_ptr<Item> itemAAGarrar = std::move(_itemsEnMundo[i]);

                    // Intentamos meterlo en las bolsas pasando la propiedad
                    if (jugador.getInventario().agarrarItem(std::move(itemAAGarrar))) {
                        std::cout << "🎒 Guardaste en la mochila" << std::endl;
                        // Si entró con éxito, removemos el casillero ahora vacío del mapa
                        _itemsEnMundo.erase(_itemsEnMundo.begin() + i);
                    }
                    else {
                        // 🛡️ ESCUDO ANTI-BUGS: Si el inventario rebotó el ítem (porque estaba lleno),
                        // devolvemos el ítem al suelo de inmediato para que no se desvanezca en la nada.
                        _itemsEnMundo[i] = std::move(itemAAGarrar);
                    }
                }
                // CASO B: Es una estructura fija (Forja, cofre, etc.)
                else {
                    _itemsEnMundo[i]->usar(jugador);
                }

                break;
            }
        }
    }
}

// Funcion para recibir un ítem que el jugador soltó del inventario al piso
void ItemsMundo::recibirItemSoltado(std::unique_ptr<Item> itemSoltado) {
    if (itemSoltado != nullptr) {
        _itemsEnMundo.push_back(std::move(itemSoltado)); // El ítem vuelve a ser parte del piso
    }
}

