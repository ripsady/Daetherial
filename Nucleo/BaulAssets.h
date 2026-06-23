#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <unordered_map>
#include <string>

class Map; // Forward declaration

class BaulAssets {
private:
    std::unordered_map<std::string, sf::Texture>     _textura;
    std::unordered_map<std::string, sf::Font>        _fuente;
    std::unordered_map<std::string, sf::SoundBuffer> _sonido;

public:
    BaulAssets() = default;

    // Los 3 métodos públicos, directos y amigables para el equipo
    const sf::Texture& getTextura(const std::string& ruta);
    const sf::Font& getFuente(const std::string& ruta);
    const sf::SoundBuffer& getSonido(const std::string& ruta);
    // const sf::Music& getMusic(const std::string& ruta);
    bool getMapa(Map& mapa, int numeroNivel);
};