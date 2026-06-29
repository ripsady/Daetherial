#include "GameManager.h"

// --- Estados del Juego ---
#include "Estado.h"
#include "EstadoJugando.h"
#include "EstadoMenu.h"

// --- 🌟 LOS MUDADOS DESDE EL .H (Acá sí se necesitan los planos completos) ---
#include "Boss.h"
#include "Tienda.h"
#include "EntidadViva.h"
#include "Item.h"

// --- Librerías Estándar ---
#include <cmath>
#include <cstdlib>
#include <vector>


using namespace std;

// ============================================================================
// 0. CARGAMOS EL NIVEL
// ============================================================================
void GameManager::cargarNivel(int numeroNivel) {
    _objectsManager.limpiarMundo();
    _input.limpiarInputs();
    if (!_baul.getMapa(_mapa, numeroNivel)) {
        _ventana.close();
    }
}

// ============================================================================
// 1. INICIALIZACIÓN Y CONFIGURACIÓN
// ============================================================================
GameManager::GameManager() :
    _ventana(sf::VideoMode(1280, 720), "Daetherial - UTN"),
    _camara(1280.f, 720.f),
    _menu(1280.f, 720.f),
    _mapa(16, 1.0f),
    _VisualFX(_baul)
{
    _camara.setLimitesMundo(sf::FloatRect(0, 0, 2000, 2000));
    _ventana.setFramerateLimit(60);
    _ventana.setMouseCursorVisible(false);

    // 🚀 Arrancamos el juego metiendo el Menú en el vector inteligente
    cambiarEstado(std::make_unique<EstadoMenu>());

    cambiarMusica(0);

    if (_itemManager.contarRegistros() == 0) {
        cout << "💾 Base de datos vacia. Generando items de prueba..." << endl;

        // 🌟 ORDENADOS: Nombre, ID, Tex, Tipo, Efecto, Precio, Rareza, Activo
        ItemReg pocion = { "Pocion de Vida", 1, 0, static_cast<int>(TipoItem::Consumible), 20, 10, static_cast<int>(RarezaItem::Comun), true };
        ItemReg espada = { "Espada Corta", 2, 1, static_cast<int>(TipoItem::Equipamiento), 15, 0, static_cast<int>(RarezaItem::Raro), true };
        ItemReg horno = { "Horno de Fundicion", 3, 2, static_cast<int>(TipoItem::Mueble), 2, 50, static_cast<int>(RarezaItem::Comun), true };

        _itemManager.guardarRegistro(pocion);
        _itemManager.guardarRegistro(espada);
        _itemManager.guardarRegistro(horno);
    }

    auto pocionPrueba = _itemManager.crearItemPorId(1);
    auto espadaPrueba = _itemManager.crearItemPorId(2);
    auto hornoPrueba = _itemManager.crearItemPorId(3);

    // 🚨 IMPORTANTE: Usamos std::move porque le transferimos la propiedad al mapa
    spawnearDropSeguro(std::move(pocionPrueba), 300.f, 300.f);
    spawnearDropSeguro(std::move(espadaPrueba), 350.f, 300.f);
    spawnearDropSeguro(std::move(hornoPrueba), 400.f, 300.f);

    ///=====================================================================================///
    ///     TIENDA - Creamos la tienda cerca del inicio del jugador
    ///=====================================================================================///
    std::unique_ptr<Item> item_para_vender = _itemManager.crearItemPorId(1);

    if (item_para_vender == nullptr) {
        std::cout << "ERROR: NO SE PUDO CREAR EL ITEM PARA LA TIENDA" << std::endl;
    }
    else {
        _tienda = std::make_unique<Tienda>(sf::Vector2f(700.f, 600.f), std::move(item_para_vender), 10);
        _tienda->cargar_fuente_y_cartel();
    }


}

// ============================================================================
// 2. BUCLE PRINCIPAL DEL JUEGO
// ============================================================================
void GameManager::run() {
    while (_ventana.isOpen()) {
        procesarEventos();
        actualizar();
        renderizar();
    }
}

// ============================================================================
// 3. CAMBIAR ESTADO (Transición Destructiva: ej. de Menú a Juego)
// ============================================================================
void GameManager::cambiarEstado(std::unique_ptr<Estado> nuevoEstado) {
    // 1. Si hay un estado activo, le avisamos que sale y vaciamos la pila
    if (!_estados.empty()) {
        _estados.back()->salir(*this); // Ejecuta el hook de salida del estado viejo
        _estados.clear();              // El unique_ptr destruye la memoria automáticamente, sin delete manual!
    }

    // 2. Metemos el nuevo estado y le damos el "entrar"
    if (nuevoEstado != nullptr) {
        _estados.push_back(std::move(nuevoEstado)); // Transferimos la propiedad al vector
        _estados.back()->entrar(*this);            // Llama al entrar del estado nuevo
    }
}

// ============================================================================
// 4. PUSH ESTADO (Transición Conservativa: ej. Abrir Tienda / Pausa)
// ============================================================================
void GameManager::pushState(std::unique_ptr<Estado> nuevoEstado) {
    // NOTA: No llamamos a salir() del estado actual porque NO muere,
    // simplemente se queda congelado abajo en la pila esperando.

    if (nuevoEstado != nullptr) {
        _estados.push_back(std::move(nuevoEstado));
        _estados.back()->entrar(*this); // El nuevo estado (Tienda) ejecuta su inicialización
    }
}

// ============================================================================
// 5. POP ESTADO (Volver atrás: Cerrar Tienda / Pausa)
// ============================================================================
void GameManager::popState() {
    if (!_estados.empty()) {
        _estados.back()->salir(*this); // La Tienda limpia sus fuentes/sprites antes de morir
        _estados.pop_back();           // Se elimina del vector y el unique_ptr la borra de la RAM
    }

    // Al volver, el estado de abajo (EstadoJugando) se reanuda automáticamente
    // en el frame exacto donde se congeló.
}

// ============================================================================
// 4. CONTROLADOR DE EVENTOS
// ============================================================================
void GameManager::procesarEventos() {
    sf::Event evento;
    while (_ventana.pollEvent(evento)) {
        if (evento.type == sf::Event::Closed) {
            _ventana.close();
        }
        // 🎯 Ahora escucha el estado del tope del vector
        if (!_estados.empty()) {
            _estados.back()->procesarEventos(evento, *this);
        }
    }
}

// ============================================================================
// 5. ACTUALIZACIÓN LÓGICA
// ============================================================================
void GameManager::actualizar() {
    _cursor.actualizar(_ventana);

    float dt = _reloj.restart().asSeconds();

    // 🎯 Ahora se actualiza solo el estado del tope (congelamiento automático)
    if (!_estados.empty()) {
        _estados.back()->actualizar(dt, *this);
    }
}

// ============================================================================
// 6. RENDERIZADO
// ============================================================================
void GameManager::renderizar() {
    _ventana.clear(sf::Color(30, 30, 30));

    // 🎯 Dibuja el estado activo
    if (!_estados.empty()) {
        _estados.back()->renderizar(*this);
    }

    _cursor.dibujar(_ventana);
    _ventana.display();
}

// ============================================================================
// 7. COLISIONES ENTRE ENTIDADES
// ============================================================================
void GameManager::colisionEntreEntidades(EntidadViva& jugador, EntidadViva& enemigo) {
    sf::FloatRect boundsJugador = jugador.getBounds();
    sf::FloatRect boundsEnemigo = enemigo.getBounds();
    sf::FloatRect interseccion;

    if (boundsJugador.intersects(boundsEnemigo, interseccion)) {
        sf::Vector2f correccion(0.f, 0.f);

        if (interseccion.width < interseccion.height) {
            if (boundsJugador.left < boundsEnemigo.left) {
                correccion.x = -interseccion.width;
            }
            else {
                correccion.x = interseccion.width;
            }
        }
        else {
            if (boundsJugador.top < boundsEnemigo.top) {
                correccion.y = -interseccion.height;
            }
            else {
                correccion.y = interseccion.height;
            }
        }

        sf::Vector2f posActual = jugador.getPosicion();
        jugador.setPosicion(sf::Vector2f(posActual.x + correccion.x, posActual.y + correccion.y));
    }
}

// ============================================================================
// 8. FUNCIONES AUXILIARES
// ============================================================================
void GameManager::spawnearDropSeguro(std::unique_ptr<Item> item, float startX, float startY) {
    if (item == nullptr) return;

    sf::FloatRect hitbox = item->getBounds();
    hitbox.left = startX;
    hitbox.top = startY;

    // 1. Cambiamos '->' por '.' porque _mapa es un objeto, no un puntero
    // 2. Inicializamos la referencia inmediatamente (esto soluciona el C2530)
    const std::vector<BloqueMapa>& paredes = _mapa.getBloqueSolido();

    // 3. Definimos la lambda correctamente capturando 'paredes'
    auto estaBloqueado = [&](const sf::FloatRect& rect) -> bool {
        for (const auto& pared : paredes) {
            if (rect.intersects(pared.getColision())) return true;
        }
        return false;
        };

    int intentos = 0;
    const int MAX_INTENTOS = 100;

    // 4. Llamamos a la lambda pasando el hitbox
    while (estaBloqueado(hitbox) && intentos < MAX_INTENTOS) {
        startX += (rand() % 21 - 10);
        startY += (rand() % 21 - 10);
        hitbox.left = startX;
        hitbox.top = startY;
        intentos++;
    }

    _objectsManager.agregarItemAlMundo(std::move(item), startX, startY);
}

// ============================================================================
// 9. CAMBIO DE MÚSICA
// ============================================================================
void GameManager::cambiarMusica(int musicaID) {
    _musicaAmbiente.stop();

    if (musicaID == 0) {
        _musicaAmbiente.openFromFile("assets/menu_song.ogg");
    }
    else if (musicaID == 1) {
        _musicaAmbiente.openFromFile("assets/ambient.wav");
    }

    _musicaAmbiente.setLoop(true);
    _musicaAmbiente.play();
}

// ============================================================================
// DESTRUCTOR
// ============================================================================
GameManager::~GameManager() {}