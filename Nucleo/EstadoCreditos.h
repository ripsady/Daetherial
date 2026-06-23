#pragma once
#include "Estado.h" // Su padre.
#include <memory> // por fin para los smart pointers

class EstadoCreditos : public Estado {
private:
    sf::Text _textoCreditos;

public:
    EstadoCreditos() = default;

    void entrar(GameManager& gm) override;
    void procesarEventos(sf::Event& evento, GameManager& gm) override;
    void actualizar(float dt, GameManager& gm) override;
    void renderizar(GameManager& gm) override;
};