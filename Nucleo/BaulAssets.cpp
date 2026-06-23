#include "BaulAssets.h"
#include "Map.h"
#include <iostream>

// --- SECCIÓN TEXTURAS ---
const sf::Texture& BaulAssets::getTextura(const std::string& ruta) {
    auto it = _textura.find(ruta);
    if (it != _textura.end()) return it->second; // ¡Ya existe en el baúl!

    sf::Texture tex;
    if (!tex.loadFromFile(ruta)) {
        std::cout << "❌ [BaulAssets] No se encontro la textura en: " << ruta << std::endl;
    }
    _textura[ruta] = tex; // Se guarda en el mapa singular
    std::cout << "💾 [BaulAssets] Textura cargada por primera vez: " << ruta << std::endl;
    return _textura[ruta];
}

// --- SECCIÓN FUENTES ---
const sf::Font& BaulAssets::getFuente(const std::string& ruta) {
    auto it = _fuente.find(ruta);
    if (it != _fuente.end()) return it->second;

    sf::Font font;
    if (!font.loadFromFile(ruta)) {
        std::cout << "❌ [BaulAssets] No se encontro la fuente en: " << ruta << std::endl;
    }
    _fuente[ruta] = font;
    std::cout << "💾 [BaulAssets] Fuente cargada por primera vez: " << ruta << std::endl;
    return _fuente[ruta];
}

// --- SECCIÓN SONIDOS ---
const sf::SoundBuffer& BaulAssets::getSonido(const std::string& ruta) {
    auto it = _sonido.find(ruta);
    if (it != _sonido.end()) return it->second;

    sf::SoundBuffer buffer;
    if (!buffer.loadFromFile(ruta)) {
        std::cout << "❌ [BaulAssets] No se encontro el sonido en: " << ruta << std::endl;
    }
    _sonido[ruta] = buffer;
    std::cout << "💾 [BaulAssets] Sonido cargado por primera vez: " << ruta << std::endl;
    return _sonido[ruta];
}

// --- SECCION DEL MAPA ---
bool BaulAssets::getMapa(Map& mapa, int numeroNivel) {
    return mapa.cargarMapa("assets/collisions_mapa_v1_background.csv", getTextura("assets/mapa_v1_background.png"));
}