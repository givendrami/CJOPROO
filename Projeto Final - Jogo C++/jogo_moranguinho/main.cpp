#include "raylib.h"
#include "Game.h"

int main() {
    //Define as dimensões da janela do jogo
    const int screenWidth = 1200;
    const int screenHeight = 860;

    //Inicializa a janela gráfica da biblioteca Raylib
    InitWindow(screenWidth, screenHeight, "Moranguinho - Colheita");

    //Instancia o objeto principal que controla o ciclo de vida do jogo
    Game game(screenWidth, screenHeight);

    //Fixa a taxa de atualização em 60 quadros por segundo (FPS)
    SetTargetFPS(60);
    
    //Loop principal do jogo (Game Loop): executa até que a janela seja fechada
    while (!WindowShouldClose()) {
        game.Update(); //Atualiza a lógica, física, entradas e colisões
        game.Draw();  //Renderiza o estado atual do jogo na tela
    }
    //Encerra a janela e libera o contexto gráfico
    CloseWindow();
    return 0;
}