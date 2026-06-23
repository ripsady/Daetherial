#pragma once
#include <vector>
#include <memory>
#include <SFML/Graphics.hpp>
#include "Item.h"

// Declaraciones anticipadas para romper dependencias circulares
class Personaje;
class Input; // 🌟 Avisamos que vamos a usar el Input

class ItemsMundo {
private:
    std::vector<std::unique_ptr<Item>> _itemsEnMundo;

public:
    ~ItemsMundo();

    void agregarItemAlMundo(std::unique_ptr<Item> nuevoItem, float x, float y, sf::FloatRect hitboxCustom = sf::FloatRect());
    void dibujarItems(sf::RenderWindow& ventana) const;
    void chequearInteracciones(Personaje& jugador, const Input& input);
    void recibirItemSoltado(std::unique_ptr<Item> itemSoltado);
    void limpiarMundo(); // Limpia los items del mundo

    const std::vector<std::unique_ptr<Item>>& getItemsEnMundo() const { return _itemsEnMundo; }
};