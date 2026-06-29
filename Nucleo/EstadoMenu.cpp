#include "EstadoMenu.h"
#include "EstadoJugando.h"
#include "EstadoCreadorItems.h"
#include "EstadoCreditos.h"
#include "GameManager.h"
#include "Enemy.h"
#include <iostream>
#include <memory> 

// ============================================================================
// ESTADO: MENÚ
// ============================================================================
void EstadoMenu::procesarEventos(sf::Event& evento, GameManager& gm) {
    auto& menu =    gm._menu;
    auto& reloj =   gm._reloj;
    auto& mapa =    gm._mapa;
    auto& ventana = gm._ventana;



    if (evento.type == sf::Event::KeyPressed) {
        if (evento.key.code == sf::Keyboard::Up) menu.moveUp();
        if (evento.key.code == sf::Keyboard::Down) menu.moveDown();

        if (evento.key.code == sf::Keyboard::Enter) {
            int selected = menu.getSelectedIndex();

            if (selected == 0) {
                gm.cambiarEstado(std::make_unique <EstadoJugando>());
                gm.cambiarMusica(1);
                reloj.restart();
            }
            else if (selected == 1) {
                gm.cambiarEstado(std::make_unique <EstadoCreadorItems>());
                gm._uiCreadorItems.actualizarSprite(gm._itemManager.getTexturaMaestra());
            }
            else if (selected == 2) {
                std::cout << "🏆 Pantalla de Logros en construccion..." << std::endl;
            }
            else if (selected == 3) {
                gm.cambiarEstado(std::make_unique <EstadoCreditos>());
            }
            else if (selected == 4) {
                ventana.close();
            }
        }
    }
}

void EstadoMenu::actualizar(float dt, GameManager& gm) {
    // El menú es estático, no necesita actualizar físicas por ahora.
}

void EstadoMenu::renderizar(GameManager& gm) {
    auto& ventana = gm._ventana;
    auto& menu = gm._menu;
     ventana.setView(ventana.getDefaultView());
     menu.draw(ventana);
}

