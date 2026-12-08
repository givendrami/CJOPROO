#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"

//Controla a direção para a qual o jogador está olhando
enum class PlayerFacing{
    UP,
    DOWN,
    LEFT,
    RIGHT
};

//Classe que representa o personagem controlado pelo jogador - Encapsulamento
class Player{
private:
    Vector2 position;    //Posição atual (x, y) do jogador no mapa
    float radius;       //Raio de colisão circular do jogador
    float speed;         //Velocidade de deslocamento
    int lives;           //Quantidade de vidas restantes
    PlayerFacing facing;//Direção atual do sprite
    //Texturas para cada direção e estado de dano
    Texture2D texUp;
    Texture2D texDown;
    Texture2D texLeft;
    Texture2D texRight;
    Texture2D texHit;
    //Flags que indicam se cada textura foi carregada com sucesso
    bool hasUp;
    bool hasDown;
    bool hasLeft;
    bool hasRight;
    bool hasHit;
    //Método auxiliar privado para carregar texturas
    Texture2D LoadOptionalTexture(const char* relPath, const char* absPath, bool& loadedFlag);

public:
    //Construtor e Destrutor - Recursos gráficos
    Player(Vector2 startPos);
    ~Player();
    //Carrega os sprites do jogador
    void LoadSprites();
    //Métodos de movimentação e posicionamento
    void SetPosition(Vector2 pos);
    void UpdateMovement(float dx, float dy, int screenWidth, int screenHeight);
    //Renderiza o jogador na tela
    void Draw(bool isHit) const;
    //Métodos getters - acesso controlado aos atributos privados
    Vector2 GetPosition() const;
    float GetRadius() const;
    int GetLives() const;
    //Métodos de controle de estado - dano e reinício
    void LoseLife(int amount = 1);
    void Reset(Vector2 startPos, bool resetLives = false);
};

#endif