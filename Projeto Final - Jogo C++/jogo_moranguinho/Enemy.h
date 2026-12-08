#ifndef ENEMY_H
#define ENEMY_H
#include "raylib.h"

//Classe base que representa um inimigo basico no jogo
class Enemy{
protected:
    //Atributos protegidos para permitir acesso direto pelas classes filhas - Herança
    Vector2 position; //Posicao atual (x, y)
    float size;       //Tamanho de renderização e base para colisão
    Vector2 velocity; //Vetor de velocidade (direção e módulo)
    bool isBoss;      //indica se o inimigo é um chefe
    Texture2D sprite; //Textura visual do inimigo
    bool hasSprite; //Flag indicando se o sprite foi atribuído

public:
    //Construtor padrão com parâmetro opcional para definir se é chefe
    Enemy(Vector2 startPos, Vector2 startVel, bool boss = false);
    //Destrutor virtual 
    virtual ~Enemy() = default;
    //Métodos modificadores - setters e inversão de direção
    void SetPosition(Vector2 pos);
    void SetVelocity(Vector2 vel);
    void ReverseX();
    void ReverseY();
    void SetSprite(Texture2D tex);
    //Métodos virtuais - permitem sobrescrita nas classes derivadas - Polimorfismo
    virtual int GetDamage() const;
    virtual void Draw() const;
    //Métodos de consulta - getters
    Vector2 GetPosition() const;
    Vector2 GetVelocity() const;
    float GetSize() const;
    bool IsBoss() const;
};

#endif