#include "Boss.h"
#include <cmath>

//Construtor - inicializa a classe base Enemy como chefe e configura alcance e dano
Boss::Boss(Vector2 startPos, Vector2 startVel, float range, int dmg)
    : Enemy(startPos, startVel, true), chaseRange(range), damage(dmg){
    size = 104.0f;
}

//Retorna o dano personalizado do chefe 
int Boss::GetDamage() const{
    return damage;
}

float Boss::GetChaseRange()const{
    return chaseRange;
}

//Calcula a direção normalizada em direção ao jogador se ele estiver dentro do raio de perseguição
void Boss::ComputeDesiredVelocity(Vector2 playerPos, float baseSpeed){
    float dx = playerPos.x - position.x;
    float dy = playerPos.y - position.y;
    float dist = sqrtf(dx * dx + dy * dy);

    if (dist > 1.0f && dist <= chaseRange){
        // Aumenta levemente a velocidade durante a perseguição
        float chaseSpeed = baseSpeed * 1.12f;
        velocity.x = (dx / dist) * chaseSpeed;
        velocity.y = (dy / dist) * chaseSpeed;
    } else{
        // Mantém a movimentação constante caso o jogador esteja fora do alcance
        float curSpeed = sqrtf(velocity.x * velocity.x + velocity.y * velocity.y);
        if (curSpeed < 0.1f){
            velocity = { -baseSpeed, 0.0f };
        } else{
            velocity.x = (velocity.x / curSpeed) * baseSpeed;
            velocity.y = (velocity.y / curSpeed) * baseSpeed;
        }}
}

//Reutiliza a renderização da classe base Enemy
void Boss::Draw() const {
    Enemy::Draw();
}