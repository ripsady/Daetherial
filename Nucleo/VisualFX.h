#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <math.h>
#include <algorithm>

class BaulAssets; //Forward Declaration - Avisamos a VisualFX que la clase BaulAssets existe

struct Particula {
	sf::Sprite sprite;
	sf::Vector2f velocidad;			
	float opacidad = 0.f;			// Entre 255 a 0
	float velocidadFade = 0.f;		// Que tan rapido desaparece
	float fase = 0.f;				// Controla el pulso de la luz
	bool usarGlow = false;			// BlendAdd o Mezcla Normal
};
struct PortalSpawn {
	sf::Sprite sprite;              // sprite con spritesheet del portal
	int frames = 6;                 // cantidad de frames en el spritesheet
	int frameActual = 0;           // frame actual
	float frameTiempo = 0.1f;         // tiempo que dura cada frame en pantalla
	float timer = 0.f;              // ACUMULADOR DE TIEMPO para saber cuándo cambiar de frame
	bool usarGlow = true;           // efecto glow
	bool estaActivado = true;       // nuestro booleano de estado
};

class VisualFX {
	private:
		BaulAssets& _baul;

		std::vector<Particula> _particulas; // guarda en su vector la lista de particulas en el mundo
		std::vector<PortalSpawn> _portales;	// guarda en su vector la lista de portales en el mundo
		void actualizarParticula(Particula& particula);
		void actualizarAmbiente(Particula& particula, float dt, float tiempoTotal);
		void actualizarPortal(float dt);
	
	public:
		VisualFX(BaulAssets& baul);

		// Para el Dash y la Bola de Fiegp (se quedan quietas donde naces y se desvancen)
		void agregarEstela(sf::Sprite spriteBase, sf::Color, float velocidadFade = 500.f, bool glow = true);
		// Para chispas, sangre, etc (tienen movimiento propio y nacen de una textura chiquita)
		void agregarParticulaDinamica(const sf::Texture& textura, sf::Vector2f posicion, sf::Vector2f velocidadMovimiento, sf::Color color, float velocidadFade, bool glow);
		// Para efectos como luciérnagas, polvo o partículas de ambientación
		void agregarParticulasAmbiente(sf::Vector2f areaSpawn, int cantidad, sf::Color color);
		// Para agregar portales en el mundo (tanto como spawns como para portales dimensionales)
		void agregarPortal(const sf::Vector2f& posicion, int frames = 6, bool glow = true, bool arrancaPrendido = true);

		// --- METODOS PRINCIPALES ---
		void actualizar(float dt);
		void dibujar(sf::RenderWindow& ventana);
		void activarPortales();
};