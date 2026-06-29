#include "EstadoCreditos.h"
#include "EstadoMenu.h"
#include "GameManager.h"
#include <iostream>


// ============================================================================
// ESTADO: CRÉDITOS
// ============================================================================
void EstadoCreditos::entrar(GameManager& gm) {
    auto& creditos = _textoCreditos;

    creditos.setFont(gm.getFuente("assets/NorthEternal.otf"));
    creditos.setCharacterSize(12);
    creditos.setFillColor(sf::Color::White);
    creditos.setString(
        "CREDITOS\n\n"
        "Desarrollado por:\n"
        "Grupo 18 - Programacion 2\n"
        "Turno noche | Comision 102 (Virtual)\n\n"
        "Integrantes:\n"
        "- Federico Wachenschwan\n"
        "- Juan Corbacho\n"
        "- Andres Ignacio Fernandez Escudero\n"
        "- Miguel Salazar\n\n"
        "Tipo de proyecto:\n"
        "Juego\n\n"
        "Descripcion:\n"
        "Juego de supervivencia contra\n"
        "oleadas de mobs con mejoras y logros.\n"
        "Presiona ESC para volver"
    );
    creditos.setPosition(120, 100);
}

void EstadoCreditos::procesarEventos(sf::Event& evento, GameManager& gm) {
    if (evento.type == sf::Event::KeyPressed && evento.key.code == sf::Keyboard::Escape) {
        gm.cambiarEstado(std::make_unique <EstadoMenu>());
    }
}

void EstadoCreditos::actualizar(float dt, GameManager& gm) {   }

void EstadoCreditos::renderizar(GameManager& gm) {
    auto& ventana = gm._ventana;
    auto& creditos = _textoCreditos;

    ventana.setView(ventana.getDefaultView());
    ventana.draw(creditos);
}