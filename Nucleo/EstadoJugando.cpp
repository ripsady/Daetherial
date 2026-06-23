#include "EstadoJugando.h"
#include "GameManager.h"
#include "VisualFX.h"
#include "Enemy.h"
#include "Tienda.h"
#include <iostream>
#include <memory> 
#include <cmath> // Para std::hypot

// ============================================================================
// CONSTRUCTOR Y DESTRUCTOR
// ============================================================================
// Al usar unique_ptr, el destructor por defecto limpia el vector automáticamente.
// Ya no hace falta el bucle for con delete manual.


// ============================================================================
// MÉTODOS OBLIGATORIOS DE LA INTERFAZ
// ============================================================================
void EstadoJugando::entrar(GameManager& gm) {


    //--- PARA FACILITAR LA SEMÁNTICA ---
        auto& mapa = gm._mapa;
        auto& ventana = gm._ventana;
        auto& personaje = gm._personaje;
        auto& golem = gm._golem;
        auto& vfx = gm._VisualFX;


    gm.cargarNivel(1);
    if (!ventana.isOpen()) return;
    golem = std::make_unique<Boss>(sf::Vector2f(1696.f, 640.f), &mapa);
    golem->setObjetivoJugador(&personaje);
    mapa.generarClima(vfx);
    vfx.agregarPortal(sf::Vector2f(1632.f, 960.f), 6, true, false);
    vfx.agregarPortal(sf::Vector2f(1376.f, 1408.f), 6, true, true);
    std::cout << "⚔️ ¡EstadoJugando iniciado! El Gólem ha despertado en el mapa." << std::endl;
}

void EstadoJugando::procesarEventos(sf::Event& evento, GameManager& gm) {
    auto& input = gm._input;
    auto& camara = gm._camara;
    auto& personaje = gm._personaje;
    auto& debug = gm._debug;
    auto& ventana = gm._ventana;
    auto& hudInventario = gm._hudInventario;
    auto& golem = gm._golem;
    auto& vfx = gm._VisualFX;
    auto& mapa = gm._mapa;

    input.procesarEvento(evento);
    camara.procesarZoom(evento);
    debug.procesarEventos(evento, ventana, hudInventario, personaje, { golem.get()}, camara.getVista());
}

void EstadoJugando::actualizar(float dt, GameManager& gm) {
    auto& input = gm._input;
    auto& camara = gm._camara;
    auto& personaje = gm._personaje;
    auto& debug = gm._debug;
    auto& ventana = gm._ventana;
    auto& hudInventario = gm._hudInventario;
    auto& golem = gm._golem;
    auto& objectsManager = gm._objectsManager;
    auto& tienda = gm._tienda;
    auto& mapa = gm._mapa;
    auto& vfx = gm._VisualFX;
    auto& niebla = gm._niebla;
    auto& mascota = gm._mascota;

    // 1. SISTEMAS CORE
    input.actualizarEstadoTiempoReal(ventana);
    camara.seguir(personaje.getPosicion(), dt);
    ventana.setView(camara.getVista());
    // 2. SISTEMAS DE INTERFAZ E INVENTARIO
    if (input.quiereAbrirInventario()) hudInventario.toggle();
    if (input.quiereAtacar()) {
        hudInventario.detectarClicCasillero(input.getPosicionMouse(), personaje.getInventario(), ventana);
    }
    if (input.quiereTirarItem()) {
        std::unique_ptr<Item> itemATirar = personaje.getInventario().extraerItemPorIndice();
    }
    // 3. ACTUALIZACIÓN DE ENTIDADES (Personaje y Boss)
    personaje.manejarInput(input, mapa, ventana, hudInventario.isOpen(), dt);
    personaje.actualizar(dt, vfx);
    vfx.actualizar(dt);
    if (golem != nullptr) {
        golem->setPosicionObjetivo(personaje.getCentroFisico());
        golem->actualizar(dt);
        gm.colisionEntreEntidades(personaje, *golem);
    }

    // 4. LOGICA MODULAR DE ENEMIGOS EN COMBATE
    actualizarHordaYSpawns(dt, gm);
    resolverCombateMagia(gm);

    // 5. INTERACCIONES FÍSICAS MUNDO-PERSONAJE
    mascota.setPosicionObjetivo(personaje.getCentroFisico());
    mascota.actualizar(dt);
    niebla.actualizar(dt);
    objectsManager.chequearInteracciones(personaje, gm._input);
    debug.actualizar(gm._hudInventario, personaje, {golem.get()});

    ///============================================================///
    ///    LÓGICA DEL PORTAL DE SALIDA (NIVEL COMPLETADO)
    ///============================================================///
    sf::Vector2f coordenadaSalida(1632.f, 960.f);
    sf::FloatRect hitboxPortal(coordenadaSalida.x, coordenadaSalida.y, 64.f, 64.f);
    // 2. ¿El Golem acaba de morir? ¡ENCENDEMOS LA ANIMACIÓN!
    if (golem == nullptr && _bossMuerto == false) {
        vfx.activarPortales(); // ◄── Corregido con punto
        _bossMuerto = true;
    }
    // 3. ¿El personaje pisa la hitbox del portal?
    if (personaje.getColision().intersects(hitboxPortal)) {
        if (golem == nullptr) {
            std::cout << "¡Nivel completado! Cruzando el portal..." << std::endl;
        }
        else {
            personaje.setPosicion(personaje.getPosicion() + sf::Vector2f(0.f, 30.f));
        }
    }

    ///============================================================///
    ///     TIENDA
    ///============================================================///
    if (tienda != nullptr) {
        tienda->actualizar_tienda(personaje.getPosicion());
        bool jugador_quiere_comprar = sf::Keyboard::isKeyPressed(sf::Keyboard::E);
        bool jugador_esta_cerca = tienda->getJugadorEstaCercaDeLaTienda();
        if (jugador_esta_cerca == true && jugador_quiere_comprar == true) {
            tienda->intentar_comprar_item(personaje);
        }
    }
}

void EstadoJugando::renderizar(GameManager& gm) {
    auto& input = gm._input;
    auto& camara = gm._camara;
    auto& personaje = gm._personaje;
    auto& debug = gm._debug;
    auto& ventana = gm._ventana;
    auto& hudInventario = gm._hudInventario;
    auto& golem = gm._golem;
    auto& objectsManager = gm._objectsManager;
    auto& mapa = gm._mapa;
    auto& tienda = gm._tienda;
    auto& mascota = gm._mascota;
    auto& itemManager = gm._itemManager;
    auto& niebla = gm._niebla;
    auto& vfx = gm._VisualFX; 

    // --- CAPA 1: MUNDO Y ENTIDADES ---
    ventana.setView(camara.getVista());
    mapa.dibujarMapa(ventana);
    vfx.dibujar(ventana);
    objectsManager.dibujarItems(ventana);

    ///============================================================///
    ///     TIENDA
    ///============================================================///
    if (tienda != nullptr) {
        tienda->dibujar_tienda(ventana, debug.estaActivo());
    }
    for (int i = 0; i < (int)_enemigos.size(); i++) {
        _enemigos[i]->dibujar(ventana);
    }
    personaje.dibujar(ventana);
    mascota.dibujar(ventana);
    if (golem != nullptr) {
        golem->dibujar(ventana);
    }
    niebla.dibujar(ventana, camara.getVista());
    // --- CAPA 2: MODO DEBUG ---
    if (debug.estaActivo()) {
        mapa.dibujarDebug(ventana);
        debug.dibujarCajaColision(ventana, personaje, sf::Color::Green);
        debug.dibujarGrillaMapa(ventana);
        for (int i = 0; i < (int)_enemigos.size(); i++) {
            debug.dibujarCajaColision(ventana, *_enemigos[i], sf::Color::Red);
        }
        if (golem != nullptr) {
            golem->dibujarPathFinder(ventana);
            debug.dibujarCajaColision(ventana, *golem, sf::Color::Magenta);
        }
    }
    // --- CAPA 3: INTERFAZ Y HUD ---
    ventana.setView(ventana.getDefaultView());
    hudInventario.dibujar(ventana, personaje.getInventario());

    // --- CAPA 4: EXTRACTOR DEBUG ---
    if (debug.estaActivo() && debug.getObjetivoActual() == ObjetivoDebug::EXTRACTOR) {
        debug.dibujarExtractor(ventana, itemManager.getTexturaMaestra());
    }
}

// ====================================================================================
// LOGICA MODULAR DE ENEMIGOS EN COMBATE
// ====================================================================================
void EstadoJugando::actualizarHordaYSpawns(float dt, GameManager& gm) {
    auto& input = gm._input;
    auto& camara = gm._camara;
    auto& personaje = gm._personaje;
    auto& debug = gm._debug;
    auto& ventana = gm._ventana;
    auto& hudInventario = gm._hudInventario;
    auto& golem = gm._golem;
    auto& objectsManager = gm._objectsManager;
    auto& vfx = gm._VisualFX; // 🌟 ARREGLADO: gm._vfx por gm._VisualFX
    auto& mapa = gm._mapa;
    auto& tienda = gm._tienda;
    auto& mascota = gm._mascota;
    auto& itemManager = gm._itemManager;
    auto& niebla = gm._niebla;

    sf::Vector2f centroJugador = personaje.getCentroFisico();
    if (personaje.estaVivo() && golem != nullptr && golem->estaVivo()) {
        _relojSpawn += dt;
        if (_relojSpawn >= _intervaloSpawn) {
            sf::Vector2f posVFX(1376.f, 1408.f);
            _enemigos.push_back(std::make_unique<Enemy>(posVFX, &mapa, "assets/duendeHielo.png"));
            _relojSpawn = 0.f;
        }
    }
    for (int i = 0; i < (int)_enemigos.size(); i++) {
        _enemigos[i]->setPosicionObjetivo(centroJugador);
        _enemigos[i]->actualizar(dt);
        if (_enemigos[i]->getBounds().intersects(personaje.getBounds())) {
            if (_enemigos[i]->puedeAtacar()) {
                personaje.recibirDanio(_enemigos[i]->getDanio());
                sf::Vector2f dirEmpuje = personaje.getPosicion() - _enemigos[i]->getPosicion();
                float len = std::hypot(dirEmpuje.x, dirEmpuje.y);
                if (len != 0) dirEmpuje /= len;
                sf::Vector2f fuerzaEmpuje = dirEmpuje * 25.f;
                personaje.aplicarMovimientoConColisiones(fuerzaEmpuje, mapa);

                std::cout << "💥 ¡GOLPE Y EMPUJE!" << std::endl;
            }
        }
    }
}

void EstadoJugando::resolverCombateMagia(GameManager& gm) {
    auto& personaje = gm._personaje;
    auto& golem = gm._golem;
    BolaDeFuego& magia = personaje.getBolaDeFuego();
    if (!magia.estaActiva()) return;
    bool impacto = false;
    for (size_t i = 0; i < _enemigos.size(); i++) {
        if (magia.getBounds().intersects(_enemigos[i]->getBounds())) {
            _enemigos[i]->recibirDanio(personaje.getDanio());
            impacto = true;
            std::cout << "🔥 ¡IMPACTO! duende herido." << std::endl;

            if (_enemigos[i]->estaMuerto()) {
                std::cout << "💀 ¡Duende fulminado!" << std::endl;
                _enemigos.erase(_enemigos.begin() + i);
                i--;
            }
            break;
        }
    }
    if (!impacto && golem != nullptr) {
        if (magia.getBounds().intersects(golem->getBounds())) {
            golem->recibirDanio(personaje.getDanio());
            impacto = true;
            std::cout << "🔥 ¡IMPACTO! El Gólem recibió daño." << std::endl;

            if (golem->estaMuerto()) {
                std::cout << "💀 ¡EL GÓLEM HA SIDO DERROTADO!" << std::endl;
                golem = nullptr;
            }
        }
    }
    if (impacto) magia.desactivar();
}