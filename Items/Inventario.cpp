#include "Inventario.h"
#include "Personaje.h"
#include <algorithm> // Para std::min
#include <iostream>

// ==========================================
// CONSTRUCTOR
// ==========================================
Inventario::Inventario(int capacidad) : 
    _capacidadMaxima(capacidad), _casilleroSeleccionado(0) {
    _itemsGuardados.resize(_capacidadMaxima);
}

// ============================================================================
// TIRAR ÍTEM
// ============================================================================
bool Inventario::tirarItem(int idItem, int cantidad) {
    if (getCantidadTotal(idItem) < cantidad) {
        std::cout << "⚠️ No tenés suficiente cantidad para tirar." << std::endl;
        return false;
    }

    // Recorremos de atrás hacia adelante (ideal para usar .erase() sin romper índices)
    for (int i = static_cast<int>(_itemsGuardados.size()) - 1; i >= 0; i--) {
        // Validación de seguridad: que el slot no sea nulo
        if (_itemsGuardados[i] && _itemsGuardados[i]->getId() == idItem) {

            if (_itemsGuardados[i]->getCantidad() > cantidad) {
                _itemsGuardados[i]->setCantidad(_itemsGuardados[i]->getCantidad() - cantidad);
                cantidad = 0;
            }
            else {
                cantidad -= _itemsGuardados[i]->getCantidad();

                // 🧹 CHAU DELETE: Al hacer erase del vector, el unique_ptr detecta 
                // que nadie más lo posee y libera la memoria física del tirón.
                _itemsGuardados.erase(_itemsGuardados.begin() + i);
            }

            if (cantidad <= 0) {
                return true;
            }
        }
    }
    return true;
}

// ============================================================================
// GET CANTIDAD TOTAL
// ============================================================================
int Inventario::getCantidadTotal(int idItem) const {
    int total = 0;
    for (const auto& item : _itemsGuardados) {
        // 🛡️ Filtramos slots vacíos antes de preguntar por el ID
        if (item && item->getId() == idItem) {
            total += item->getCantidad();
        }
    }
    return total;
}

// ============================================================================
// VACIAR MOCHILA
// ============================================================================
void Inventario::vaciar() {
    // 🧹 CHAU BUCLE MANUAL CON DELETE:
    // Al limpiar el vector, todos los unique_ptr que contenía se destruyen
    // automáticamente liberando la memoria en una sola línea limpia.
    _itemsGuardados.clear();
}

// ============================================================================
// USAR ÍTEM
// ============================================================================
void Inventario::usarItem(int indice, Personaje& jugador) {
    // 1. Validación de rango y de slot vacío
    if (indice < 0 || indice >= static_cast<int>(_itemsGuardados.size()) || _itemsGuardados[indice] == nullptr) {
        std::cout << "❌ Slot vacío o inválido." << std::endl;
        return;
    }

    // Ejecutamos el comportamiento polimórfico
    _itemsGuardados[indice]->usar(jugador);

    // 3. Regla de desgaste para consumibles
    if (_itemsGuardados[indice]->getTipo() == TipoItem::Consumible) {
        _itemsGuardados[indice]->setCantidad(_itemsGuardados[indice]->getCantidad() - 1);

        // 4. Limpieza automática
        if (_itemsGuardados[indice]->getCantidad() <= 0) {
            // Al borrarlo del vector, el unique_ptr limpia la memoria solo
            _itemsGuardados.erase(_itemsGuardados.begin() + indice);
            std::cout << "💧 Consumible agotado. Memoria liberada automáticamente." << std::endl;
        }
    }
}

// ============================================================================
// GET ITEM TIPO
// ============================================================================
TipoItem Inventario::getItemTipo(int indice) const {
    if (indice < 0 || indice >= static_cast<int>(_itemsGuardados.size()) || _itemsGuardados[indice] == nullptr) {
        return TipoItem::Desconocido;
    }
    return _itemsGuardados[indice]->getTipo();
}

// ============================================================================
// EXTRAER ÍTEM SELECCIONADO (Para tirar con la Q o mover con mouse)
// ============================================================================
std::unique_ptr<Item> Inventario::extraerItemPorIndice() {
    // 1. Validamos rango
    if (_casilleroSeleccionado >= 0 && _casilleroSeleccionado < static_cast<int>(_itemsGuardados.size())) {

        // 2. Si hay un ítem real en ese slot
        if (_itemsGuardados[_casilleroSeleccionado] != nullptr) {

            // 🌟 TRANSFERENCIA CON MOVE:
            // Sancochamos el ítem del vector de forma segura sin clonar memoria.
            std::unique_ptr<Item> itemATirar = std::move(_itemsGuardados[_casilleroSeleccionado]);

            // Removemos el casillero (ahora vacío) del vector
            _itemsGuardados.erase(_itemsGuardados.begin() + _casilleroSeleccionado);

            // Reseteamos el índice de selección de la UI
            _casilleroSeleccionado = -1;

            // Devolvemos el pointer inteligente VIVO hacia afuera (al ItemsMundo)
            return itemATirar;
        }
    }

    return nullptr;
}

// ============================================================================
// AGARRAR ITEM
// ============================================================================
bool Inventario::agarrarItem(std::unique_ptr<Item> nuevoItem) {
    if (!nuevoItem) return false;

    // 1. Intentar acumular en los stacks existentes
    for (auto& itemActual : _itemsGuardados) {
        // Verificamos que el slot no sea nulo y que coincida el ID y tenga espacio para stackear
        if (itemActual && itemActual->getId() == nuevoItem->getId() && itemActual->getCantidad() < itemActual->getMaxStack()) {
            int espacioLibre = itemActual->getMaxStack() - itemActual->getCantidad();
            int cantidadAAgregar = std::min(espacioLibre, nuevoItem->getCantidad());

            itemActual->setCantidad(itemActual->getCantidad() + cantidadAAgregar);
            nuevoItem->setCantidad(nuevoItem->getCantidad() - cantidadAAgregar);

            // Si el nuevoItem se vació por completo...
            if (nuevoItem->getCantidad() <= 0) {
                // El "envase" de nuevoItem sale de scope y se destruye automáticamente sin memory leaks
                return true;
            }
        }
    }

    // 2. Si sobró cantidad o es un ítem nuevo, buscamos slot libre en el vector dinámico
    if (static_cast<int>(_itemsGuardados.size()) < _capacidadMaxima) {
        // 🚨 Transferimos la propiedad definitiva del ítem al vector de la mochila
        _itemsGuardados.push_back(std::move(nuevoItem));
        return true;
    }

    std::cout << "🎒 ¡Inventario lleno! No se pudo agarrar: " << nuevoItem->getNombre() << std::endl;
    return false;
}