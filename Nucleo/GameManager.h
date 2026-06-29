#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <memory>
#include <vector>

// --- INCLUDES DE OBJETOS REALES (El compilador necesita saber cuánto miden) ---
#include "BaulAssets.h"
#include "map.h"
#include "menu.h"
#include "Personaje.h"
#include "Mascota.h"
#include "Camara.h"
#include "Niebla.h"
#include "FabricaItems.h"
#include "ItemsMundo.h"
#include "UI_Inventario.h"
#include "DebugManager.h"
#include "Input.h"
#include "Cursor_Visual.h"
#include "UI_CreadorItems.h"
#include "VisualFX.h"

// --- FORWARD DECLARATIONS ---
class Estado;
class Boss;        // Porque tenés un Boss* _golem (Puntero)
class Tienda;      // Porque tenés un Tienda* _tienda (Puntero)
class EntidadViva; // Porque solo se usa como referencia en los parámetros del método colisión
class Item;        // Porque solo se usa como puntero en spawnearDropSeguro

class GameManager {
    friend class EstadoMenu;
    friend class EstadoJugando;
    friend class EstadoCreadorItems;
    friend class EstadoCreditos;

private:
    sf::RenderWindow _ventana;
    sf::Clock _reloj;
    UI_CreadorItems _uiCreadorItems;
    Input _input;
    DebugManager _debug;
    Camara _camara;
    std::vector<std::unique_ptr<Estado>> _estados;
    Niebla _niebla;
    UI_Inventario _hudInventario;
    Menu _menu;
    Map _mapa;
    Personaje _personaje;
    Mascota _mascota;
    std::unique_ptr<Boss> _golem;
    Cursor_Visual _cursor;

    ///=========================
    ///          TIENDA
    ///=========================
    std::unique_ptr<Tienda> _tienda = nullptr;
    // --- Baul de Assets ---
    BaulAssets _baul;
    VisualFX _VisualFX;
    //-----------------------
    FabricaItems _itemManager;
    ItemsMundo _objectsManager;



    void procesarEventos();
    void actualizar();
    void renderizar();
    void spawnearDropSeguro(std::unique_ptr<Item> item, float startX, float startY);
    void cambiarMusica(int musicaID);
    void colisionEntreEntidades(EntidadViva& jugador, EntidadViva& enemigo);
    sf::Music _musicaAmbiente; 

public:
    ~GameManager();
    GameManager();
    BaulAssets& getBaul() { return _baul; }
    void run();
    void cambiarEstado(std::unique_ptr<Estado> nuevoEstado);
    void pushState(std::unique_ptr<Estado> nuevoEstado);
    void popState();
    void cargarNivel(int numeroNivel);
    const sf::Texture& getTextura(const std::string& ruta) { return _baul.getTextura(ruta); }
    const sf::Font& getFuente(const std::string& ruta) { return _baul.getFuente(ruta); }
    const sf::SoundBuffer& getSonido(const std::string& ruta) { return _baul.getSonido(ruta); }
};