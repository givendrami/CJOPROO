#include "Player.h"

// Construtor - inicializa os atributos padrão do jogador e zera as texturas
Player::Player(Vector2 startPos) {
    position = startPos;
    radius = 24.0f;
    speed = 4.5f;
    lives = 5;
    facing = PlayerFacing::DOWN;
    texUp = {0};
    texDown = {0};
    texLeft = {0};
    texRight = {0};
    texHit = {0};
    hasUp = false;
    hasDown = false;
    hasLeft = false;
    hasRight = false;
    hasHit = false;
}

//Destrutor - libera da memória de vídeo todas as texturas carregadas
Player::~Player() {
    if (hasUp)UnloadTexture(texUp);
    if (hasDown)UnloadTexture(texDown);
    if (hasLeft)UnloadTexture(texLeft);
    if (hasRight)UnloadTexture(texRight);
    if (hasHit)UnloadTexture(texHit);
}

//Tenta carregar uma textura primeiro pelo caminho relativo
Texture2D Player::LoadOptionalTexture(const char* relPath, const char* absPath, bool& loadedFlag) {
    loadedFlag = false;
    Texture2D tex = {0};
    if (FileExists(relPath)){
        tex = LoadTexture(relPath);
        loadedFlag = (tex.id > 0);
    } else if (FileExists(absPath)){
        tex = LoadTexture(absPath);
        loadedFlag = (tex.id > 0);}
    return tex;
}

//Carrega todos os sprites direcionais e o sprite de dano do jogador
void Player::LoadSprites() {
    texUp = LoadOptionalTexture("assets/sprites/player_up.png", "C:/jogo_moranguinho/assets/sprites/player_up.png", hasUp);
    texDown = LoadOptionalTexture("assets/sprites/player_down.png", "C:/jogo_moranguinho/assets/sprites/player_down.png", hasDown);
    texLeft = LoadOptionalTexture("assets/sprites/player_left.png", "C:/jogo_moranguinho/assets/sprites/player_left.png", hasLeft);
    texRight = LoadOptionalTexture("assets/sprites/player_right.png", "C:/jogo_moranguinho/assets/sprites/player_right.png", hasRight);
    texHit = LoadOptionalTexture("assets/sprites/player_hit.png", "C:/jogo_moranguinho/assets/sprites/player_hit.png", hasHit);
}

//Define diretamente a posição do jogador - usado após o cálculo de colisão/deslizamento
void Player::SetPosition(Vector2 pos) {
    position = pos;
}

//Atualiza a direção e a posição do jogador respeitando os limites da tela e da HUD
void Player::UpdateMovement(float dx, float dy, int screenWidth, int screenHeight) {
    if (dx > 0.0f)facing = PlayerFacing::RIGHT;
    else if (dx < 0.0f)facing = PlayerFacing::LEFT;
    else if (dy > 0.0f)facing = PlayerFacing::DOWN;
    else if (dy < 0.0f)facing = PlayerFacing::UP;
    position.x += dx * speed;
    position.y += dy * speed;
    // Impede que o personagem saia das bordas da área jogável
    if (position.x < radius)position.x = radius;
    if (position.x > (float)screenWidth - radius)position.x = (float)screenWidth - radius;
    if (position.y < 60.0f + radius)position.y = 60.0f + radius;
    if (position.y > (float)screenHeight - radius)position.y = (float)screenHeight - radius;
}

// Desenha o jogador usando o sprite correspondente ao estado/direção
void Player::Draw(bool isHit) const {
    Texture2D currentTex = {0};
    bool useTex = false;
    // Seleciona a textura adequada com prioridade para o estado de dano
    if (isHit && hasHit){
        currentTex = texHit;
        useTex = true;
    } else if (facing == PlayerFacing::UP && hasUp){
        currentTex = texUp;
        useTex = true;
    } else if(facing == PlayerFacing::DOWN && hasDown){
        currentTex = texDown;
        useTex = true;
    } else if(facing == PlayerFacing::LEFT && hasLeft){
        currentTex = texLeft;
        useTex = true;
    } else if (facing == PlayerFacing::RIGHT && hasRight){
        currentTex = texRight;
        useTex = true;
    } else if (hasDown){
        currentTex = texDown;
        useTex = true;}

    if (useTex){
        float drawSize = 64.0f;
        Rectangle src = { 0.0f, 0.0f, (float)currentTex.width, (float)currentTex.height };
        Rectangle dst = { position.x - drawSize * 0.5f, position.y - drawSize * 0.5f, drawSize, drawSize };
        DrawTexturePro(currentTex, src, dst, { 0.0f, 0.0f }, 0.0f, WHITE);
    } else{
        // Fallback geométrico caso as imagens não sejam encontradas
        Color c = isHit ? RED : MAGENTA;
        DrawCircle((int)position.x, (int)position.y, radius, c);
        DrawCircleLines((int)position.x, (int)position.y, radius, DARKPURPLE);}
}

Vector2 Player::GetPosition() const {
    return position;
}
float Player::GetRadius() const {
    return radius;
}
int Player::GetLives() const {
    return lives;
}

//Subtrai vidas do jogador, garantindo que o valor nunca fique negativo
void Player::LoseLife(int amount) {
    if (amount < 1) amount = 1;
    lives -= amount;
    if (lives < 0) lives = 0;
}

// Reposiciona o jogador no início de uma fase e, opcionalmente, restaura suas vidas
void Player::Reset(Vector2 startPos, bool resetLives) {
    position = startPos;
    facing = PlayerFacing::DOWN;
    if (resetLives) lives = 5;
}