#include "FabricaItems.h"
#include <fstream> // Para manejo de archivos en los métodos de ABML
#include <iostream> // Para imprimir errores de carga de texturas

FabricaItems::FabricaItems() {
    // Cargamos todas las texturas cuando el juego arranca
    if (!_texturaMaestraItems.loadFromFile("assets/items_spritesheet.png")) {
        std::cout << "⚠️ Error al cargar el spritesheet de items." << std::endl;
    }
}

// ============================================================================
// 📁 MÉTODOS ABML (PERSISTENCIA EN DISCO)
// ============================================================================

bool FabricaItems::guardarRegistro(const ItemReg registro) const {
    std::ofstream archivo(_rutaArchivoItems, std::ios::binary | std::ios::app);
    if (!archivo.is_open()) return false;
    archivo.write(reinterpret_cast<const char*>(&registro), sizeof(ItemReg));
    archivo.close();
    return true;
}

bool FabricaItems::modificarRegistro(const ItemReg registro) const {
    int pos = buscarPorId(registro.id);
    if (pos == -1) return false;

    std::ofstream archivo(_rutaArchivoItems, std::ios::binary | std::ios::in | std::ios::out);
    if (!archivo.is_open()) return false;
    archivo.seekp(pos * sizeof(ItemReg));
    archivo.write(reinterpret_cast<const char*>(&registro), sizeof(ItemReg));
    archivo.close();
    return true;
}

ItemReg FabricaItems::leerRegistro(int posicion) const {
    // 🌟 ORDEN CORRECTO: Nombre(""), ID(-1), Texture(0), Tipo(0), Efecto(0), Precio(0), Rareza(0), Activo(false)
    ItemReg reg{ "", -1, 0, 0, 0, 0, 0, false };

    std::ifstream archivo(_rutaArchivoItems, std::ios::binary);
    if (!archivo.is_open()) return reg;
    archivo.seekg(posicion * sizeof(ItemReg));
    archivo.read(reinterpret_cast<char*>(&reg), sizeof(ItemReg));
    archivo.close();
    return reg;
}

std::vector<ItemReg> FabricaItems::leerTodos() const {
    std::vector<ItemReg> lista;
    std::ifstream archivo(_rutaArchivoItems, std::ios::binary);
    if (!archivo.is_open()) return lista;

    ItemReg reg{};
    while (archivo.read(reinterpret_cast<char*>(&reg), sizeof(ItemReg))) {
        if (reg.activo) lista.push_back(reg);
    }
    archivo.close();
    return lista;
}

int FabricaItems::contarRegistros() const {
    std::ifstream archivo(_rutaArchivoItems, std::ios::binary | std::ios::ate);
    if (!archivo.is_open()) return 0;
    std::streampos tamano = archivo.tellg();
    archivo.close();
    return static_cast<int>(tamano / sizeof(ItemReg));
}

int FabricaItems::buscarPorId(int id) const {
    std::ifstream archivo(_rutaArchivoItems, std::ios::binary);
    if (!archivo.is_open()) return -1;

    ItemReg reg{};
    int posicion = 0;
    while (archivo.read(reinterpret_cast<char*>(&reg), sizeof(ItemReg))) {
        if (reg.id == id && reg.activo) {
            archivo.close();
            return posicion;
        }
        posicion++;
    }
    archivo.close();
    return -1;
}

// ============================================================================
// 🏭 LA FÁBRICA MAESTRA: Del .dat al objeto del juego (100% Inteligente)
// ============================================================================
std::unique_ptr<Item> FabricaItems::crearItemPorId(int id) const {
    int pos = buscarPorId(id);
    if (pos == -1) {
        std::cout << "❌ Error: El item con ID " << id << " no existe en la BD." << std::endl;
        return nullptr;
    }

    ItemReg datos = leerRegistro(pos);
    std::unique_ptr<Item> nuevoItem = nullptr;
    TipoItem tipo = static_cast<TipoItem>(datos.tipoItem);

    // 1. Instanciamos el hijo correcto usando std::make_unique (C++ Moderno)
    switch (tipo) {
    case TipoItem::Consumible:
        // 🌟 Cambiado: std::make_unique en lugar de 'new'
        nuevoItem = std::make_unique<Consumible>(datos.id, datos.nombre, static_cast<float>(datos.valorEfecto), 1);
        break;

    case TipoItem::Equipamiento:
        nuevoItem = std::make_unique<Equipamiento>(datos.id, datos.nombre, 0, datos.valorEfecto, datos.precio);
        break;

    case TipoItem::Recurso:
        nuevoItem = std::make_unique<Recurso>(datos.id, datos.nombre, datos.valorEfecto, 1);
        break;

    case TipoItem::Mueble:
        nuevoItem = std::make_unique<Mueble>(datos.id, datos.nombre, datos.valorEfecto);
        break;

    default:
        return nullptr;
    }

    // 2. Configuración gráfica automática (Cortamos el icono del spritesheet)
    if (nuevoItem != nullptr) {
        const int TILE_SIZE = 32;
        int columnasGrilla = _texturaMaestraItems.getSize().x / TILE_SIZE;

        int col = datos.idTextura % columnasGrilla;
        int fila = datos.idTextura / columnasGrilla;

        sf::Sprite& spriteItem = nuevoItem->getSprite();
        spriteItem.setTexture(_texturaMaestraItems);
        spriteItem.setTextureRect(sf::IntRect(col * TILE_SIZE, fila * TILE_SIZE, TILE_SIZE, TILE_SIZE));
    }

    return nuevoItem; // 🌟 Retorna transfiriendo la propiedad de forma segura
}