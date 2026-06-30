#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include "Colisionable.h"
#include "map.h"
#include "menu.h"
#include "Personaje.h"
#include "Mascota.h"
#include "Camara.h"
#include "Niebla.h"
#include "Boss.h"
#include "EntidadViva.h"
#include "ItemManager.h"
#include "ObjectsManager.h"
#include "UI_Inventario.h"
#include "DebugManager.h"
#include "BolaDeFuego.h"
#include "InputManager.h"
#include "Cursor_Visual.h"
#include "UI_CreadorItems.h"
#include "VisualFX.h"
#include "Tienda.h"

// Le avisamos al compilador que Estado existe sin incluir todo su archivo
// Esto evita la dependencia circular entre GameManager y Estado
class Estado;
class EstadoMenu;
class EstadoJugando;
class EstadoLogros;
class EstadoCreadorItems;
class EstadoCreditos;

class GameManager {
    friend class EstadoMenu;
    friend class EstadoJugando;
    friend class EstadoLogros;
    friend class EstadoCreadorItems;
    friend class EstadoCreditos;

private:
    UI_CreadorItems _uiCreadorItems;
    InputManager _input;
    DebugManager _debug;
    sf::RenderWindow _ventana;
    Camara _camara;
    Estado* _estadoActual;
    Niebla _niebla;
    sf::Clock _reloj;
    UI_Inventario _hudInventario;
    Menu _menu;
    Map _mapa;
    Personaje _personaje;
    Mascota _mascota;
    Boss* _golem;
    Cursor_Visual _cursor;

    ///=========================
    ///          TIENDA
    ///=========================
    Tienda* _tienda = nullptr;

    ItemManager _itemManager;
    ObjectsManager _objectsManager;
    VisualFX _VisualFX;
    sf::Font _fontCreditos;
    sf::Text _textoCreditos;
    //sf::Font _fontLogros;
    //sf::Text _textoLogros;

    void procesarEventos();
    void actualizar();
    void renderizar();
    void spawnearDropSeguro(Item* item, float startX, float startY);
    void cambiarMusica(int musicaID);
    sf::Music _musicaAmbiente;
    void colisionEntreEntidades(EntidadViva& jugador, EntidadViva& enemigo);



    ///=========================
    // ESTADISTICAS DE LA PARTIDA
    ///=========================
    sf::Clock _tiempoPartida;
    int _nivelActual = 1;
    int _oroObtenido = 0;
    int _enemigosEliminados = 0;

    //int _oro = 100;

    sf::Font _fontLogros;
    sf::Text _textoLogros;

    //int _nivelActual = 1;


public:
    ~GameManager();
    GameManager();
    void run();
    void cambiarEstado(Estado* nuevoEstado);


    // Desde aca para abajo lo implemente yo (Migue)

    int getNivelActual() const;
    int getOroObtenido() const;
	int getEnemigosEliminados() const;
    sf::Time getTiempoJugado() const;

    void incrementarEnemigosEliminados();
    void sumarOroObtenido(int cantidad); 
};