#ifndef BOSS_H
#define BOSS_H
#include "Enemy.h"

//Classe derivada que herda de Enemy, representando o Chefe de cada fase - Herança
class Boss : public Enemy {
private:
    float chaseRange; //Raio de detecção para perseguir o jogador
    int damage;       //Quantidade de dano diferenciada causada pelo chefe

public:
    //Construtor que repassa os dados básicos para a classe base Enemy
    Boss(Vector2 startPos, Vector2 startVel, float range = 340.0f, int dmg = 2);
    //Sobrescreve o método GetDamage() para retornar o dano específico do chefe - Polimorfismo
    int GetDamage() const override;
    //Retorna o alcance de perseguição do chefe
    float GetChaseRange() const;
    //Calcula o vetor de velocidade desejado para perseguir o jogador
    void ComputeDesiredVelocity(Vector2 playerPos, float baseSpeed);
    //Sobrescreve o método Draw() da classe base - Polimorfismo
    void Draw() const override;
};

#endif