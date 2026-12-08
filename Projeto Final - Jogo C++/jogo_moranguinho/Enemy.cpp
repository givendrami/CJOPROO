#include "Enemy.h"

//Construtor - define posição, velocidade inicial e tamanho conforme o tipo de inimigo
Enemy::Enemy(Vector2 startPos, Vector2 startVel, bool boss){
    position = startPos;
    velocity = startVel;
    isBoss = boss;
    size = boss ? 104.0f : 64.0f;
    sprite = {0};
    hasSprite = false;
}

void Enemy::SetPosition(Vector2 pos){
    position = pos;
}

void Enemy::SetVelocity(Vector2 vel){
    velocity = vel;
}

//Inverte a direção horizontal do movimento
void Enemy::ReverseX(){
    velocity.x *= -1.0f;
}

//Inverte a direção vertical do movimento
void Enemy::ReverseY(){
    velocity.y *= -1.0f;
}

//Associa uma textura pré-carregada ao inimigo
void Enemy::SetSprite(Texture2D tex){
    sprite = tex;
    hasSprite = (sprite.id > 0);
}

//Retorna o dano padrão causado por um inimigo comum
int Enemy::GetDamage()const{
    return 1;
}

// Renderiza o sprite do inimigo centralizado em sua posição 
void Enemy::Draw()const{
    if (hasSprite) {
        Rectangle src = { 0.0f, 0.0f, (float)sprite.width, (float)sprite.height };
        Rectangle dst = { position.x - size * 0.5f, position.y - size * 0.5f, size, size };
        DrawTexturePro(sprite, src, dst, { 0.0f, 0.0f }, 0.0f, WHITE);
    } else {
        Color c = isBoss ? MAROON : BLUE;
        DrawRectangle((int)(position.x - size * 0.5f), (int)(position.y - size * 0.5f), (int)size, (int)size, c);
    }
}

Vector2 Enemy::GetPosition()const{
    return position;
}
Vector2 Enemy::GetVelocity()const{
    return velocity;
}
float Enemy::GetSize()const{
    return size;
}
bool Enemy::IsBoss()const{
    return isBoss;
}