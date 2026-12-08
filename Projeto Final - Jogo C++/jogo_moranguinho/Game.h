#ifndef GAME_H
#define GAME_H

#include "raylib.h"
#include "Player.h"
#include "Enemy.h"
#include "Boss.h"
#include <vector>
#include <memory>

//Máquina de estados que controla o fluxo de telas do jogo
enum class GameState {
    MENU,
    PLAYING,
    GAME_OVER,
    VICTORY
};

//Estrutura que representa cada fruta coletável no mapa
struct Fruit {
    Vector2 position; //Posição no cenário
    bool collected;   //Indica se já foi coletada
    bool isDropped;   //Indica se foi derrubada após o jogador sofrer dano
    float dropTimer;  //Tempo restante para recuperar uma fruta derrubada
};

//Classe gerenciadora principal - coordena entidades, fases, áudio, colisões e renderização
class Game {
private:
    int screenWidth;      //Largura da janela
    int screenHeight;     //Altura da janela
    GameState state;      //Estado atual do jogo
    int currentLevel;     //Fase atual 
    int score;            //Pontuação acumulada
    int collectedInLevel; //Quantidade de frutas coletadas na fase atual
    float hitCooldown;    //Tempo de invencibilidade após sofrer dano

    Player player; //Instância do jogador

    //Vetor polimórfico de inimigos - armazena Enemy e Boss usando ponteiros 
    std::vector<std::unique_ptr<Enemy>> enemies;
    std::vector<float> enemyDrawSizes;   //Tamanhos visuais por inimigo
    std::vector<Vector2> enemyLastPos;   //Última posição registrada 
    std::vector<int> enemyStuckFrames;   //Contador de quadros parado 
    std::vector<Fruit> fruits;           //Lista de frutas da fase atual

    //Pré-carregamento dos recursos das 2 fases para evitar travamentos na transição e na música
    Texture2D preloadedBgVisual[2];
    bool hasPreloadedBgVisual[2];

    Image preloadedCollisionImg[2];
    Color* preloadedCollisionPixels[2];
    bool hasPreloadedCollision[2];

    Texture2D preloadedFruitTex[2];
    bool hasPreloadedFruitTex[2];

    Texture2D preloadedAnimals[2][3];
    bool hasPreloadedAnimals[2][3];

    Texture2D preloadedBossTex[2];
    bool hasPreloadedBossTex[2];

    //Texturas das telas de interface
    Texture2D menuBgTex;
    bool hasMenuBgTex;
    Texture2D victoryBgTex;
    bool hasVictoryBgTex;
    Texture2D gameOverBgTex;
    bool hasGameOverBgTex;

    //Referências aos assets ativos da fase atual
    Texture2D bgVisualTex;
    bool hasBgVisual;

    Image collisionImg;
    Color* collisionPixels;
    bool hasCollisionMask;

    Texture2D fruitTex;
    bool hasFruitTex;

    std::vector<Texture2D> levelAnimalTexs;
    Texture2D bossTex;
    bool hasBossTex;

    //Música de fundo
    Music bgMusic;
    bool hasBgMusic;

    //Métodos auxiliares privados de gerenciamento de assets, navegação e mecânicas
    const char* ResolveAssetPath(const char* relPath, const char* absPath) const;
    void PreloadAllAssets();
    void UnloadAllPreloadedAssets();
    void LoadLevelAssets(int level);
    bool IsWalkableCircle(Vector2 center, float radius) const;
    bool IsWalkableBox(Vector2 center, float size, float navRadius = 11.0f) const;
    Vector2 MoveWithSlide(Vector2 currentPos, Vector2 delta, float navRadius) const;
    Vector2 ComputeBossMove(Vector2 bossPos, Vector2 currentVel, float speed, float chaseRange) const;
    Vector2 FindFirstWalkableSpot(Vector2 preferred, float radius) const;
    bool IsSpotValidForFruit(Vector2 spot, float fruitRadius) const;
    Vector2 FindValidDropSpot(float fruitRadius) const;
    void SpawnFruitsRandomly(int count);
    void HandlePlayerHit(int damage);

public:
    Game(int width, int height);
    ~Game();
    void LoadLevel(int level); //Configura inimigos, frutas e posição inicial da fase
    void RestartGame();        //Reinicia a pontuação, vidas e retorna à Fase 1
    void Update();             //Atualiza a lógica do jogo a cada quadro
    void Draw();               //Desenha todos os elementos visuais na tela
};

#endif