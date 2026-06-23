#include "GameManager.h"
#include <cstdlib>


//OBJETIVO PRINCIPAL: Arquitectura del programa ::
// 
//  SE HIZO UNA LIMPIEZA DE ABAJO A ARRIBA. SE ACOMODO CADA COSA EN SU LUGAR. 
//  SE RENOMBRO CADA FUNCION PARA QUE SEA UTILIZABLE PARA LOS INTEGRANTES.
// 
// QUEDA CHEQUEAR ITEMS, INTERFAZ, HABILIDADES, ENTIDADES
// LUEGO APLICAR PUNTEROS INTELIGENTES.
//-------------------------------------------------------------------------------------------------------------------


int main() {
	system("chcp 65001 > nul");
    GameManager game; // GameManager es nuestro Motor del juego;
    game.run();       // encendemos el motor

    return 0;
}