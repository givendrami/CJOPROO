#include "Game.h"
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <cmath>

//Constantes e funções auxiliares restritas a este arquivo
namespace{
    const float HUD_HEIGHT = 60.0f;           //Altura da barra superior de informações
    const int WALL_BRIGHTNESS_THRESHOLD = 105; //Limiar de brilho para identificar paredes na máscara de colisão

    //Calcula a distância euclidiana entre dois pontos 2D
    float DistanceBetween(Vector2 a, Vector2 b){
        float dx = a.x - b.x;
        float dy = a.y - b.y;
        return sqrtf(dx * dx + dy * dy);
    }
}

//Construtor - inicializa estados, áudio, pré-carrega assets e configura o menu inicial
Game::Game(int width, int height)
    : screenWidth(width), screenHeight(height), player({ 140.0f, 160.0f }) {
    srand((unsigned int)time(nullptr));
    state = GameState::MENU;
    currentLevel = 1;
    score = 0;
    collectedInLevel = 0;
    hitCooldown = 0.0f;
    //Inicializa todos os arrays de pré-carregamento com valores nulos
    for (int i = 0; i < 2; i++){
        preloadedBgVisual[i] = {0};
        hasPreloadedBgVisual[i] = false;
        preloadedCollisionImg[i] ={0};
        preloadedCollisionPixels[i] = nullptr;
        hasPreloadedCollision[i] = false;
        preloadedFruitTex[i] = {0 };
        hasPreloadedFruitTex[i] = false;
        preloadedBossTex[i] ={0 };
        hasPreloadedBossTex[i] = false;
        for (int j = 0; j < 3; j++) {
            preloadedAnimals[i][j] = {0};
            hasPreloadedAnimals[i][j] = false;
        }
    }

    menuBgTex = {0};
    hasMenuBgTex = false;
    victoryBgTex = {0};
    hasVictoryBgTex = false;
    gameOverBgTex = {0};
    hasGameOverBgTex = false;
    bgVisualTex = {0};
    hasBgVisual = false;
    collisionImg = {0};
    collisionPixels = nullptr;
    hasCollisionMask = false;
    fruitTex = {0};
    hasFruitTex = false;
    bossTex = {0};
    hasBossTex = false;
    bgMusic = {0};
    hasBgMusic = false;

    //Inicializa o sistema de áudio e carrega os sprites do jogador
    InitAudioDevice();
    player.LoadSprites();

    //Tenta carregar a música de fundo nos formatos MP3, OGG ou WAV
    const char* musicPath = ResolveAssetPath("assets/audio/music.mp3", "C:/jogo_moranguinho/assets/audio/music.mp3");
    if (musicPath == nullptr){
        musicPath = ResolveAssetPath("assets/audio/music.ogg", "C:/jogo_moranguinho/assets/audio/music.ogg");}
    if (musicPath == nullptr){
        musicPath = ResolveAssetPath("assets/audio/music.wav", "C:/jogo_moranguinho/assets/audio/music.wav");}
    if (musicPath != nullptr){
        bgMusic = LoadMusicStream(musicPath);
        if (bgMusic.stream.buffer != nullptr) {
            hasBgMusic = true;
            SetMusicVolume(bgMusic, 0.75f);
            PlayMusicStream(bgMusic);
        }}

    //Pré-carrega texturas e mapas de colisão de todas as fases
    PreloadAllAssets();
    LoadLevel(currentLevel);
    state = GameState::MENU;
}
//Destrutor - libera todas as texturas, imagens e streams de áudio da memória
Game::~Game(){
    UnloadAllPreloadedAssets();
    if (hasBgMusic){
        StopMusicStream(bgMusic);
        UnloadMusicStream(bgMusic);}
    CloseAudioDevice();
}
//Verifica se um arquivo existe no caminho relativo ou no caminho absoluto de fallback
const char* Game::ResolveAssetPath(const char* relPath, const char* absPath)const{
    if (FileExists(relPath)) return relPath;
    if (FileExists(absPath)) return absPath;
    return nullptr;
}

//Carrega antecipadamente todas as imagens, texturas e máscaras de colisão das duas fases
void Game::PreloadAllAssets() {
    const char* menuPath = ResolveAssetPath("assets/sprites/bg_menu.png", "C:/jogo_moranguinho/assets/sprites/bg_menu.png");
    if (menuPath != nullptr) {
        menuBgTex = LoadTexture(menuPath);
        hasMenuBgTex = (menuBgTex.id > 0);
    }

    const char* vicPath = ResolveAssetPath("assets/sprites/bg_vitoria.png", "C:/jogo_moranguinho/assets/sprites/bg_vitoria.png");
    if (vicPath != nullptr) {
        victoryBgTex = LoadTexture(vicPath);
        hasVictoryBgTex = (victoryBgTex.id > 0);
    }

    const char* overPath = ResolveAssetPath("assets/sprites/bg_gameover.png", "C:/jogo_moranguinho/assets/sprites/bg_gameover.png");
    if (overPath != nullptr) {
        gameOverBgTex = LoadTexture(overPath);
        hasGameOverBgTex = (gameOverBgTex.id > 0);
    }

    //Caminhos dos cenários visuais, máscaras de colisão, frutas, chefes e animais
    const char* visualRel[2] = {
        "assets/sprites/bg_fase1_visual.png",
        "assets/sprites/bg_fase2_visual.png"
    };
    const char* visualAbs[2] = {
        "C:/jogo_moranguinho/assets/sprites/bg_fase1_visual.png",
        "C:/jogo_moranguinho/assets/sprites/bg_fase2_visual.png"
    };

    const char* collisionRel[2] = {
        "assets/sprites/bg_fase1_colisao.png",
        "assets/sprites/bg_fase2_colisao.png"
    };
    const char* collisionAbs[2] = {
        "C:/jogo_moranguinho/assets/sprites/bg_fase1_colisao.png",
        "C:/jogo_moranguinho/assets/sprites/bg_fase2_colisao.png"
    };

    const char* fruitRel[2] = {
        "assets/sprites/fruit_level1.png",
        "assets/sprites/fruit_level2.png"
    };
    const char* fruitAbs[2] = {
        "C:/jogo_moranguinho/assets/sprites/fruit_level1.png",
        "C:/jogo_moranguinho/assets/sprites/fruit_level2.png"
    };

    const char* bossRel[2] = {
        "assets/sprites/chefe_fase1.png",
        "assets/sprites/chefe_fase2.png"
    };
    const char* bossAbs[2] = {
        "C:/jogo_moranguinho/assets/sprites/chefe_fase1.png",
        "C:/jogo_moranguinho/assets/sprites/chefe_fase2.png"
    };

    const char* animalRel[2][3] = {
        { "assets/sprites/animal1_fase1.png", "assets/sprites/animal2_fase1.png", "assets/sprites/animal3_fase1.png" },
        { "assets/sprites/animal1_fase2.png", "assets/sprites/animal2_fase2.png", "assets/sprites/animal3_fase2.png" }
    };
    const char* animalAbs[2][3] = {
        { "C:/jogo_moranguinho/assets/sprites/animal1_fase1.png", "C:/jogo_moranguinho/assets/sprites/animal2_fase1.png", "C:/jogo_moranguinho/assets/sprites/animal3_fase1.png" },
        { "C:/jogo_moranguinho/assets/sprites/animal1_fase2.png", "C:/jogo_moranguinho/assets/sprites/animal2_fase2.png", "C:/jogo_moranguinho/assets/sprites/animal3_fase2.png" }
    };

    //Carrega os recursos de cada fase
    for (int lvl = 0; lvl < 2; lvl++) {
        const char* vPath = ResolveAssetPath(visualRel[lvl], visualAbs[lvl]);
        if (vPath != nullptr) {
            preloadedBgVisual[lvl] = LoadTexture(vPath);
            hasPreloadedBgVisual[lvl] = (preloadedBgVisual[lvl].id > 0);
        }

        const char* cPath = ResolveAssetPath(collisionRel[lvl], collisionAbs[lvl]);
        if (cPath != nullptr) {
            preloadedCollisionImg[lvl] = LoadImage(cPath);
            if (preloadedCollisionImg[lvl].data != nullptr) {
                preloadedCollisionPixels[lvl] = LoadImageColors(preloadedCollisionImg[lvl]);
                hasPreloadedCollision[lvl] = (preloadedCollisionPixels[lvl] != nullptr &&
                                               preloadedCollisionImg[lvl].width > 0 &&
                                               preloadedCollisionImg[lvl].height > 0);
            }
        }

        const char* fPath = ResolveAssetPath(fruitRel[lvl], fruitAbs[lvl]);
        if (fPath != nullptr) {
            preloadedFruitTex[lvl] = LoadTexture(fPath);
            hasPreloadedFruitTex[lvl] = (preloadedFruitTex[lvl].id > 0);
        }

        const char* bPath = ResolveAssetPath(bossRel[lvl], bossAbs[lvl]);
        if (bPath != nullptr) {
            preloadedBossTex[lvl] = LoadTexture(bPath);
            hasPreloadedBossTex[lvl] = (preloadedBossTex[lvl].id > 0);
        }

        for (int a = 0; a < 3; a++) {
            const char* aPath = ResolveAssetPath(animalRel[lvl][a], animalAbs[lvl][a]);
            if (aPath != nullptr) {
                preloadedAnimals[lvl][a] = LoadTexture(aPath);
                hasPreloadedAnimals[lvl][a] = (preloadedAnimals[lvl][a].id > 0);
            }
        }
    }
}

//Libera da memória RAM e VRAM todos os recursos pré-carregados
void Game::UnloadAllPreloadedAssets() {
    if (hasMenuBgTex) {
        UnloadTexture(menuBgTex);
        menuBgTex = { 0 };
        hasMenuBgTex = false;
    }
    if (hasVictoryBgTex) {
        UnloadTexture(victoryBgTex);
        victoryBgTex = { 0 };
        hasVictoryBgTex = false;
    }
    if (hasGameOverBgTex) {
        UnloadTexture(gameOverBgTex);
        gameOverBgTex = { 0 };
        hasGameOverBgTex = false;
    }

    for (int lvl = 0; lvl < 2; lvl++) {
        if (hasPreloadedBgVisual[lvl]) {
            UnloadTexture(preloadedBgVisual[lvl]);
            preloadedBgVisual[lvl] = { 0 };
            hasPreloadedBgVisual[lvl] = false;
        }
        if (preloadedCollisionPixels[lvl] != nullptr) {
            UnloadImageColors(preloadedCollisionPixels[lvl]);
            preloadedCollisionPixels[lvl] = nullptr;
        }
        if (hasPreloadedCollision[lvl]) {
            UnloadImage(preloadedCollisionImg[lvl]);
            preloadedCollisionImg[lvl] = { 0 };
            hasPreloadedCollision[lvl] = false;
        }
        if (hasPreloadedFruitTex[lvl]) {
            UnloadTexture(preloadedFruitTex[lvl]);
            preloadedFruitTex[lvl] = { 0 };
            hasPreloadedFruitTex[lvl] = false;
        }
        if (hasPreloadedBossTex[lvl]) {
            UnloadTexture(preloadedBossTex[lvl]);
            preloadedBossTex[lvl] = { 0 };
            hasPreloadedBossTex[lvl] = false;
        }
        for (int a = 0; a < 3; a++) {
            if (hasPreloadedAnimals[lvl][a]) {
                UnloadTexture(preloadedAnimals[lvl][a]);
                preloadedAnimals[lvl][a] = { 0 };
                hasPreloadedAnimals[lvl][a] = false;
            }
        }
    }
    levelAnimalTexs.clear();
}

//Aponta as variáveis ativas do jogo para os assets pré-carregados da fase solicitada
void Game::LoadLevelAssets(int level) {
    int idx = (level <= 1) ? 0 : 1;

    bgVisualTex = preloadedBgVisual[idx];
    hasBgVisual = hasPreloadedBgVisual[idx];

    collisionImg = preloadedCollisionImg[idx];
    collisionPixels = preloadedCollisionPixels[idx];
    hasCollisionMask = hasPreloadedCollision[idx];

    fruitTex = preloadedFruitTex[idx];
    hasFruitTex = hasPreloadedFruitTex[idx];

    bossTex = preloadedBossTex[idx];
    hasBossTex = hasPreloadedBossTex[idx];

    levelAnimalTexs.clear();
    for (int a = 0; a < 3; a++) {
        if (hasPreloadedAnimals[idx][a]) {
            levelAnimalTexs.push_back(preloadedAnimals[idx][a]);
        }
    }
}

//Verifica se uma área circular está livre de paredes consultando o brilho dos pixels da máscara de colisão
bool Game::IsWalkableCircle(Vector2 center, float radius) const {
    //Checa limites externos da tela e da HUD
    if (center.x < radius + 4.0f || center.x > (float)screenWidth - radius - 4.0f) return false;
    if (center.y < HUD_HEIGHT + radius + 4.0f || center.y > (float)screenHeight - radius - 4.0f) return false;

    if (!hasCollisionMask) return true;

    float playHeight = (float)screenHeight - HUD_HEIGHT;

    //Verifica o pixel central
    {
        float normX = center.x / (float)screenWidth;
        float normY = (center.y - HUD_HEIGHT) / playHeight;
        int ix = (int)(normX * (float)collisionImg.width);
        int iy = (int)(normY * (float)collisionImg.height);
        Color c = collisionPixels[iy * collisionImg.width + ix];
        int brightness = ((int)c.r + (int)c.g + (int)c.b) / 3;
        if (brightness < WALL_BRIGHTNESS_THRESHOLD) return false;
    }

    //Verifica 8 pontos distribuídos ao redor da circunferência do objeto
    float checkR = radius * 0.50f;
    int steps = 8;
    for (int i = 0; i < steps; i++) {
        float angle = (2.0f * PI * (float)i) / (float)steps;
        float px = center.x + cosf(angle) * checkR;
        float py = center.y + sinf(angle) * checkR;

        float normX = px / (float)screenWidth;
        float normY = (py - HUD_HEIGHT) / playHeight;
        if (normX < 0.0f || normX >= 1.0f || normY < 0.0f || normY >= 1.0f) {
            return false;
        }

        int ix = (int)(normX * (float)collisionImg.width);
        int iy = (int)(normY * (float)collisionImg.height);

        Color c = collisionPixels[iy * collisionImg.width + ix];
        int brightness = ((int)c.r + (int)c.g + (int)c.b) / 3;
        if (brightness < WALL_BRIGHTNESS_THRESHOLD) {
            return false;
        }
    }

    return true;
}

//Adapta a checagem de colisão para entidades usando o raio de navegação
bool Game::IsWalkableBox(Vector2 center, float size, float navRadius) const {
    (void)size;
    return IsWalkableCircle(center, navRadius);
}

//Movimenta uma entidade separadamente nos eixos X e Y, aplicando deslizamento suave em quinas de paredes
Vector2 Game::MoveWithSlide(Vector2 currentPos, Vector2 delta, float navRadius) const {
    Vector2 result = currentPos;

    //Movimento no eixo X com tentativa de desvio vertical (corner sliding)
    if (delta.x != 0.0f) {
        Vector2 candX = { result.x + delta.x, result.y };
        if (IsWalkableCircle(candX, navRadius)) {
            result.x = candX.x;
        } else {
            bool slid = false;
            for (float offset = 2.0f; offset <= 12.0f; offset += 2.0f) {
                if (IsWalkableCircle({ candX.x, candX.y - offset }, navRadius)) {
                    result = { candX.x, candX.y - offset };
                    slid = true;
                    break;
                }
                if (IsWalkableCircle({ candX.x, candX.y + offset }, navRadius)) {
                    result = { candX.x, candX.y + offset };
                    slid = true;
                    break;
                }
            }
            if (!slid && !IsWalkableCircle(result, navRadius)) {
                if (IsWalkableCircle({ result.x, result.y - 2.0f }, navRadius)) result.y -= 2.0f;
                else if (IsWalkableCircle({ result.x, result.y + 2.0f }, navRadius)) result.y += 2.0f;
            }
        }
    }

    //Movimento no eixo Y com tentativa de desvio horizontal 
    if (delta.y != 0.0f) {
        Vector2 candY = { result.x, result.y + delta.y };
        if (IsWalkableCircle(candY, navRadius)) {
            result.y = candY.y;
        } else {
            bool slid = false;
            for (float offset = 2.0f; offset <= 12.0f; offset += 2.0f) {
                if (IsWalkableCircle({ candY.x - offset, candY.y }, navRadius)) {
                    result = { candY.x - offset, candY.y };
                    slid = true;
                    break;
                }
                if (IsWalkableCircle({ candY.x + offset, candY.y }, navRadius)) {
                    result = { candY.x + offset, candY.y };
                    slid = true;
                    break;
                }
            }
            if (!slid && !IsWalkableCircle(result, navRadius)) {
                if (IsWalkableCircle({ result.x - 2.0f, result.y }, navRadius)) result.x -= 2.0f;
                else if (IsWalkableCircle({ result.x + 2.0f, result.y }, navRadius)) result.x += 2.0f;
            }
        }
    }

    return result;
}

//Inteligência Artificial do Chefe: testa 24 direções ao redor para escolher a melhor rota de perseguição sem travar
Vector2 Game::ComputeBossMove(Vector2 bossPos, Vector2 currentVel, float speed, float chaseRange) const {
    float navR = 11.0f;
    float distToPlayer = DistanceBetween(bossPos, player.GetPosition());
    bool chasing = (distToPlayer <= chaseRange);

    float curLen = sqrtf(currentVel.x * currentVel.x + currentVel.y * currentVel.y);
    Vector2 curDir = (curLen > 0.001f) ? Vector2{ currentVel.x / curLen, currentVel.y / curLen } : Vector2{ -1.0f, 0.0f };

    bool foundOpen = false;
    float bestOpenScore = 999999.0f;
    Vector2 bestOpenVel = { curDir.x * speed, curDir.y * speed };

    bool foundAny = false;
    float bestAnyScore = 999999.0f;
    Vector2 bestAnyVel = { curDir.x * speed, curDir.y * speed };

    //Avalia 24 ângulos possíveis (de 15 em 15 graus)
    for (int i = 0; i < 24; i++) {
        float ang = (2.0f * PI * (float)i) / 24.0f;
        Vector2 dir = { cosf(ang), sinf(ang) };
        Vector2 vel = { dir.x * speed, dir.y * speed };

        Vector2 step1 = { bossPos.x + vel.x, bossPos.y + vel.y };
        if (!IsWalkableCircle(step1, navR)) continue;

        float distAfterStep = DistanceBetween(step1, player.GetPosition());
        float targetScore = chasing ? distAfterStep : -distAfterStep;

        //Penaliza reversão brusca de direção para evitar oscilação
        float dotWithCurrent = (dir.x * curDir.x) + (dir.y * curDir.y);
        if (dotWithCurrent < -0.85f) {
            targetScore += 20.0f;
        }

        if (!foundAny || targetScore < bestAnyScore) {
            foundAny = true;
            bestAnyScore = targetScore;
            bestAnyVel = vel;
        }

        //Prioriza direções que tenham espaço livre à frente
        Vector2 step2 = { bossPos.x + vel.x * 3.0f, bossPos.y + vel.y * 3.0f };
        Vector2 step3 = { bossPos.x + vel.x * 6.0f, bossPos.y + vel.y * 6.0f };
        if (IsWalkableCircle(step2, navR) && IsWalkableCircle(step3, navR)) {
            if (!foundOpen || targetScore < bestOpenScore) {
                foundOpen = true;
                bestOpenScore = targetScore;
                bestOpenVel = vel;
            }
        }
    }

    if (foundOpen) return bestOpenVel;
    if (foundAny) return bestAnyVel;

    //Caso esteja encurralado, escolhe a direção com maior alcance livre para escapar
    float bestReach = -1.0f;
    Vector2 escapeVel = { -curDir.x * speed, -curDir.y * speed };
    for (int i = 0; i < 24; i++) {
        float ang = (2.0f * PI * (float)i) / 24.0f;
        Vector2 dir = { cosf(ang), sinf(ang) };
        float reach = 0.0f;
        for (float d = 4.0f; d <= 48.0f; d += 4.0f) {
            if (IsWalkableCircle({ bossPos.x + dir.x * d, bossPos.y + dir.y * d }, navR)) {
                reach = d;
            } else {
                break;
            }
        }
        if (reach > bestReach) {
            bestReach = reach;
            escapeVel = { dir.x * speed, dir.y * speed };
        }
    }

    return escapeVel;
}

//Busca em espiral o ponto caminhável mais próximo que tenha espaço aberto para movimentação
Vector2 Game::FindFirstWalkableSpot(Vector2 preferred, float radius) const {
    auto HasRoomToMove = [&](Vector2 pt) -> bool {
        if (!IsWalkableCircle(pt, radius)) return false;
        int openDirs = 0;
        if (IsWalkableCircle({ pt.x + 28.0f, pt.y }, radius)) openDirs++;
        if (IsWalkableCircle({ pt.x - 28.0f, pt.y }, radius)) openDirs++;
        if (IsWalkableCircle({ pt.x, pt.y + 28.0f }, radius)) openDirs++;
        if (IsWalkableCircle({ pt.x, pt.y - 28.0f }, radius)) openDirs++;
        return openDirs >= 2;
    };

    if (HasRoomToMove(preferred)) return preferred;

    //Busca em anéis concêntricos ao redor do ponto preferido
    for (int r = 16; r <= 420; r += 16) {
        for (int a = 0; a < 24; a++) {
            float ang = (2.0f * PI * (float)a) / 24.0f;
            Vector2 pt = { preferred.x + cosf(ang) * (float)r, preferred.y + sinf(ang) * (float)r };
            if (HasRoomToMove(pt)) return pt;
        }
    }

    //Varredura em grade pelo mapa como último recurso
    for (int y = (int)HUD_HEIGHT + 36; y < screenHeight - 40; y += 20) {
        for (int x = 40; x < screenWidth - 40; x += 20) {
            Vector2 pt = { (float)x, (float)y };
            if (HasRoomToMove(pt)) return pt;
        }
    }
    return preferred;
}

//Verifica se uma posição é válida para posicionar uma fruta (sem colidir com paredes, jogador ou outras frutas)
bool Game::IsSpotValidForFruit(Vector2 spot, float fruitRadius) const {
    if (!IsWalkableCircle(spot, fruitRadius * 0.35f)) return false;

    if (CheckCollisionCircles(spot, fruitRadius + 20.0f, player.GetPosition(), player.GetRadius())) {
        return false;
    }

    for (const auto& existing : fruits) {
        if (!existing.collected && existing.dropTimer > 0.0f) {
            if (CheckCollisionCircles(spot, fruitRadius + 16.0f, existing.position, fruitRadius * 0.7f)) {
                return false;
            }
        }
    }
    return true;
}

//Encontra um ponto próximo ao jogador para derrubar frutas quando ele sofre dano
Vector2 Game::FindValidDropSpot(float fruitRadius) const {
    for (int i = 0; i < 160; i++) {
        Vector2 candidate = {
            player.GetPosition().x + (float)GetRandomValue(-140, 140),
            player.GetPosition().y + (float)GetRandomValue(-140, 140)
        };
        if (IsSpotValidForFruit(candidate, fruitRadius)) {
            return candidate;
        }
    }
    return FindFirstWalkableSpot(player.GetPosition(), fruitRadius);
}

//Gera aleatoriamente as frutas coletáveis em posições válidas do mapa
void Game::SpawnFruitsRandomly(int count){
    fruits.clear();
    float fruitRadius = (currentLevel == 1) ? 32.0f : 44.0f;

    int attempts = 0;
    while ((int)fruits.size() < count && attempts < 2500) {
        attempts++;
        Vector2 candidate = {
            (float)GetRandomValue(65, screenWidth - 65),
            (float)GetRandomValue((int)HUD_HEIGHT + 45, screenHeight - 65)
        };

        if (IsSpotValidForFruit(candidate, fruitRadius)) {
            fruits.push_back({ candidate, false, false, 999999.0f });
        }
    }
}

//Processa o dano recebido pelo jogador, ativa invencibilidade temporária e derruba até 2 frutas coletadas
void Game::HandlePlayerHit(int damage) {
    player.LoseLife(damage);
    hitCooldown = 1.0f;

    if (player.GetLives() <= 0) {
        state = GameState::GAME_OVER;
        return;
    }

    int toDrop = std::min(2, collectedInLevel);
    if (toDrop <= 0) return;

    int droppedCount = 0;
    for (auto& fruit : fruits) {
        if (fruit.collected && droppedCount < toDrop) {
            fruit.collected = false;
            fruit.isDropped = true;
            fruit.dropTimer = 7.0f; //O jogador tem 7 segundos para recuperar a fruta derrubada
            fruit.position = FindValidDropSpot(38.0f);
            collectedInLevel--;
            score = std::max(0, score - 10);
            droppedCount++;
        }
    }
}

//Inicializa uma fase - carrega assets, posiciona inimigos comuns, chefe, jogador e frutas
void Game::LoadLevel(int level) {
    fruits.clear();
    enemies.clear();
    enemyDrawSizes.clear();
    enemyLastPos.clear();
    enemyStuckFrames.clear();
    collectedInLevel = 0;

    LoadLevelAssets(level);

    //Posições iniciais sugeridas para os 3 animais inimigos
    Vector2 animalSeeds[3] = {
        { 240.0f, 220.0f },
        { 920.0f, 240.0f },
        { 360.0f, 700.0f }
    };

    float baseAnimalSpeed = (level == 1) ? 2.2f : 2.6f;
    Vector2 animalVels[3] = {
        { baseAnimalSpeed, 0.0f },
        { 0.0f, baseAnimalSpeed },
        { -baseAnimalSpeed, 0.0f }
    };

    float animalSize = (level == 1) ? 64.0f : 84.0f;

    //Instancia os 3 inimigos comuns usando ponteiros 
    for (int i = 0; i < 3; i++) {
        Vector2 spawnPos = FindFirstWalkableSpot(animalSeeds[i], 11.0f);
        for (const auto& prev : enemies) {
            if (DistanceBetween(spawnPos, prev->GetPosition()) < 160.0f) {
                spawnPos = FindFirstWalkableSpot({ spawnPos.x + 220.0f, spawnPos.y + 140.0f }, 11.0f);
            }
        }
        auto e = std::make_unique<Enemy>(spawnPos, animalVels[i], false);
        if (!levelAnimalTexs.empty()) {
            e->SetSprite(levelAnimalTexs[i % (int)levelAnimalTexs.size()]);
        }
        enemies.push_back(std::move(e));
        enemyDrawSizes.push_back(animalSize);
        enemyLastPos.push_back(spawnPos);
        enemyStuckFrames.push_back(0);
    }

    //Instancia o Chefe garantindo distância segura dos demais inimigos
    Vector2 bossSpawn = FindFirstWalkableSpot({ 940.0f, 700.0f }, 11.0f);
    for (const auto& prev : enemies) {
        if (DistanceBetween(bossSpawn, prev->GetPosition()) < 160.0f) {
            bossSpawn = FindFirstWalkableSpot({ 600.0f, 460.0f }, 11.0f);
        }
    }
    float bossSpeed = (level == 1) ? 1.55f : 1.85f;
    auto boss = std::make_unique<Boss>(bossSpawn, Vector2{ -bossSpeed, 0.0f }, 99999.0f, 2);
    if (hasBossTex) {
        boss->SetSprite(bossTex);
    }
    enemies.push_back(std::move(boss));
    enemyDrawSizes.push_back(104.0f);
    enemyLastPos.push_back(bossSpawn);
    enemyStuckFrames.push_back(0);

    //Encontra uma posição inicial segura para o jogador 
    Vector2 bestSpawn = FindFirstWalkableSpot({ 140.0f, 160.0f }, 12.0f);
    float bestMinDist = -1.0f;
    float safeMinDist = 210.0f;

    for (int y = (int)HUD_HEIGHT + 40; y < screenHeight - 50; y += 20) {
        for (int x = 50; x < screenWidth - 50; x += 20) {
            Vector2 cand = { (float)x, (float)y };
            if (!IsWalkableCircle(cand, 12.0f)) continue;

            float minEnemyDist = 999999.0f;
            for (const auto& en : enemies) {
                float d = DistanceBetween(cand, en->GetPosition());
                if (d < minEnemyDist) minEnemyDist = d;
            }

            if (minEnemyDist >= safeMinDist) {
                bestSpawn = cand;
                bestMinDist = minEnemyDist;
                break;
            }

            if (minEnemyDist > bestMinDist) {
                bestMinDist = minEnemyDist;
                bestSpawn = cand;
            }
        }
        if (bestMinDist >= safeMinDist) break;
    }

    player.Reset(bestSpawn, false);
    hitCooldown = 0.0f;

    int fruitCount = 8 + (level - 1) * 3;
    SpawnFruitsRandomly(fruitCount);
}

//Reinicia todos os contadores e começa uma nova partida na Fase 1
void Game::RestartGame() {
    currentLevel = 1;
    score = 0;
    collectedInLevel = 0;
    hitCooldown = 0.0f;
    player.Reset({ 140.0f, 160.0f }, true);
    LoadLevel(currentLevel);
    state = GameState::PLAYING;
}

//Atualiza toda a lógica do jogo a cada quadro (entradas, física, IA, colisões e progressão)
void Game::Update() {
    if (hasBgMusic) {
        UpdateMusicStream(bgMusic);
    }

    float dt = GetFrameTime();

    //Controle da tela de Menu
    if (state == GameState::MENU) {
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
            RestartGame();
        }
        return;
    }

    //Controle das telas de Game Over e Vitória
    if (state == GameState::GAME_OVER || state == GameState::VICTORY) {
        if (IsKeyPressed(KEY_R) || IsKeyPressed(KEY_ENTER)) {
            RestartGame();
        }
        return;
    }

    //Atualiza o temporizador de invencibilidade
    if (hitCooldown > 0.0f) hitCooldown -= dt;

    //Leitura do teclado (setas ou WASD) para movimentação do jogador
    float dx = 0.0f;
    float dy = 0.0f;
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) dx += 1.0f;
    if (IsKeyDown(KEY_LEFT)  || IsKeyDown(KEY_A)) dx -= 1.0f;
    if (IsKeyDown(KEY_DOWN)  || IsKeyDown(KEY_S)) dy += 1.0f;
    if (IsKeyDown(KEY_UP)    || IsKeyDown(KEY_W)) dy -= 1.0f;

    float navRadius = 12.0f;
    player.SetPosition(MoveWithSlide(player.GetPosition(), { dx * 4.5f, dy * 4.5f }, navRadius));

    //Atualiza o tempo limite das frutas derrubadas após dano
    for (auto& fruit : fruits) {
        if (!fruit.collected && fruit.isDropped && fruit.dropTimer > 0.0f) {
            fruit.dropTimer -= dt;
            if (fruit.dropTimer <= 0.0f) {
                fruit.dropTimer = 0.0f;
                fruit.collected = true;
            }
        }
    }

    //Atualização da movimentação e colisão de todos os inimigos (comuns e chefe)
    for (size_t idx = 0; idx < enemies.size(); idx++) {
        Enemy* enemy = enemies[idx].get();
        Vector2 ePos = enemy->GetPosition();
        Vector2 eVel = enemy->GetVelocity();
        float eSize = enemy->GetSize();
        float baseAnimalSpeed = (currentLevel == 1) ? 2.2f : 2.6f;

        //Verifica em tempo de execução se o inimigo é um Chefe (RTTI com dynamic_cast)
        Boss* bossPtr = dynamic_cast<Boss*>(enemy);
        if (bossPtr != nullptr) {
            float bossSpeed = (currentLevel == 1) ? 1.55f : 1.85f;
            float bossNavRadius = 11.0f;
            Vector2 chosenVel = ComputeBossMove(ePos, eVel, bossSpeed, bossPtr->GetChaseRange());
            enemy->SetVelocity(chosenVel);

            Vector2 nextPos = { ePos.x + chosenVel.x, ePos.y + chosenVel.y };
            if (IsWalkableCircle(nextPos, bossNavRadius)) {
                enemy->SetPosition(nextPos);
            } else {
                Vector2 slidPos = MoveWithSlide(ePos, chosenVel, bossNavRadius);
                if (IsWalkableCircle(slidPos, bossNavRadius) && DistanceBetween(slidPos, ePos) > 0.4f) {
                    enemy->SetPosition(slidPos);
                } else {
                    Vector2 altVel = ComputeBossMove(ePos, { -chosenVel.x, -chosenVel.y }, bossSpeed, bossPtr->GetChaseRange());
                    enemy->SetVelocity(altVel);
                    Vector2 altPos = { ePos.x + altVel.x, ePos.y + altVel.y };
                    if (IsWalkableCircle(altPos, bossNavRadius)) {
                        enemy->SetPosition(altPos);
                    }
                }
            }
        } else {
            //Movimentação de patrulha para os animais comuns
            float speed = sqrtf(eVel.x * eVel.x + eVel.y * eVel.y);
            if (speed < 0.5f) speed = baseAnimalSpeed;

            Vector2 nextPos = { ePos.x + eVel.x, ePos.y + eVel.y };
            if (IsWalkableBox(nextPos, eSize, 11.0f)) {
                enemy->SetPosition(MoveWithSlide(ePos, eVel, 11.0f));
            } else {
                Vector2 slidPos = MoveWithSlide(ePos, eVel, 11.0f);
                if (DistanceBetween(slidPos, ePos) > 0.2f) {
                    enemy->SetPosition(slidPos);
                } else {
                    //Sorteia uma nova direção livre ao encontrar um obstáculo
                    Vector2 dirs[4] = {
                        { speed, 0.0f },
                        { -speed, 0.0f },
                        { 0.0f, speed },
                        { 0.0f, -speed }
                    };
                    int startIdx = GetRandomValue(0, 3);
                    bool moved = false;
                    for (int k = 0; k < 4; k++) {
                        Vector2 candVel = dirs[(startIdx + k) % 4];
                        if (candVel.x == -eVel.x && candVel.y == -eVel.y && k < 3) continue;
                        Vector2 candPos = { ePos.x + candVel.x, ePos.y + candVel.y };
                        if (IsWalkableBox(candPos, eSize, 11.0f)) {
                            enemy->SetVelocity(candVel);
                            enemy->SetPosition(MoveWithSlide(ePos, candVel, 11.0f));
                            moved = true;
                            break;
                        }
                    }
                    if (!moved) {
                        Vector2 backVel = { -eVel.x, -eVel.y };
                        if (IsWalkableBox({ ePos.x + backVel.x, ePos.y + backVel.y }, eSize, 11.0f)) {
                            enemy->SetVelocity(backVel);
                            enemy->SetPosition(MoveWithSlide(ePos, backVel, 11.0f));
                        } else {
                            enemy->SetPosition(FindFirstWalkableSpot(ePos, 11.0f));
                        }
                    }
                }
            }
        }

        //Sistema anti-travamento: reposiciona o inimigo se ele ficar preso por mais de 6 quadros
        Vector2 curPos = enemy->GetPosition();
        if (DistanceBetween(curPos, enemyLastPos[idx]) < 0.6f) {
            enemyStuckFrames[idx]++;
            if (enemyStuckFrames[idx] > 6) {
                Vector2 rescued = FindFirstWalkableSpot(curPos, 11.0f);
                enemy->SetPosition(rescued);
                float spd = (bossPtr != nullptr) ? ((currentLevel == 1) ? 1.55f : 1.85f) : baseAnimalSpeed;
                if (bossPtr != nullptr) {
                    enemy->SetVelocity(ComputeBossMove(rescued, enemy->GetVelocity(), spd, bossPtr->GetChaseRange()));
                } else {
                    float ang = ((float)GetRandomValue(0, 15)) * (PI * 0.125f);
                    enemy->SetVelocity({ cosf(ang) * spd, sinf(ang) * spd });
                }
                enemyStuckFrames[idx] = 0;
            }
        } else {
            enemyStuckFrames[idx] = 0;
        }
        enemyLastPos[idx] = enemy->GetPosition();

        //Verifica colisão entre o jogador e o inimigo (usando chamada polimórfica GetDamage())
        if (hitCooldown <= 0.0f &&
            CheckCollisionCircles(player.GetPosition(), player.GetRadius() * 0.85f, enemy->GetPosition(), eSize * 0.36f)) {
            HandlePlayerHit(enemy->GetDamage());
            if (state == GameState::GAME_OVER) return;
        }
    }

    //Verifica colisão do jogador com as frutas para realizar a coleta
    float collectRadius = (currentLevel == 1) ? 34.0f : 44.0f;
    for (auto& fruit : fruits) {
        if (!fruit.collected && fruit.dropTimer > 0.0f) {
            if (CheckCollisionCircles(player.GetPosition(), player.GetRadius(), fruit.position, collectRadius)) {
                fruit.collected = true;
                fruit.isDropped = false;
                collectedInLevel++;
                score += 10;
            }
        }
    }

    //Verifica se todas as frutas da fase foram coletadas para avançar de nível ou vencer
    bool levelCleared = true;
    for (const auto& fruit : fruits) {
        if (!fruit.collected && fruit.dropTimer > 0.0f) {
            levelCleared = false;
            break;
        }
    }

    if (levelCleared) {
        if (currentLevel < 2) {
            currentLevel = 2;
            LoadLevel(currentLevel);
        } else {
            state = GameState::VICTORY;
        }
    }
}

//Renderiza o quadro atual na tela conforme o estado do jogo
void Game::Draw() {
    BeginDrawing();
    //Renderização da tela de Menu
    if (state == GameState::MENU) {
        if (hasMenuBgTex) {
            Rectangle src = { 0.0f, 0.0f, (float)menuBgTex.width, (float)menuBgTex.height };
            Rectangle dst = { 0.0f, 0.0f, (float)screenWidth, (float)screenHeight };
            DrawTexturePro(menuBgTex, src, dst, { 0.0f, 0.0f }, 0.0f, WHITE);
        } else {
            ClearBackground(Color{ 252, 232, 238, 255 });
        }
        EndDrawing();
        return;
    }

    //Desenha o fundo visual da fase abaixo da barra de HUD
    if (hasBgVisual) {
        Rectangle src = { 0.0f, 0.0f, (float)bgVisualTex.width, (float)bgVisualTex.height };
        Rectangle dst = { 0.0f, HUD_HEIGHT, (float)screenWidth, (float)screenHeight - HUD_HEIGHT };
        DrawTexturePro(bgVisualTex, src, dst, { 0.0f, 0.0f }, 0.0f, WHITE);
    } else {
        ClearBackground(currentLevel == 1 ? RAYWHITE : Color{ 235, 248, 225, 255 });
    }

    //Renderização das telas de Vitória, Game Over ou Gameplay
    if (state == GameState::VICTORY) {
        if (hasVictoryBgTex) {
            Rectangle src = { 0.0f, 0.0f, (float)victoryBgTex.width, (float)victoryBgTex.height };
            Rectangle dst = { 0.0f, 0.0f, (float)screenWidth, (float)screenHeight };
            DrawTexturePro(victoryBgTex, src, dst, { 0.0f, 0.0f }, 0.0f, WHITE);
        } else {
            ClearBackground(RAYWHITE);
        }
    } else if (state == GameState::GAME_OVER) {
        if (hasGameOverBgTex) {
            Rectangle src = { 0.0f, 0.0f, (float)gameOverBgTex.width, (float)gameOverBgTex.height };
            Rectangle dst = { 0.0f, 0.0f, (float)screenWidth, (float)screenHeight };
            DrawTexturePro(gameOverBgTex, src, dst, { 0.0f, 0.0f }, 0.0f, WHITE);
        } else {
            ClearBackground(RAYWHITE);
        }
    } else {
        //Barra superior (HUD) com nome da fase, pontuação, vidas e progresso
        DrawRectangle(0, 0, screenWidth, (int)HUD_HEIGHT, LIGHTGRAY);
        const char* title = (currentLevel == 1) ? "Fase 1: Morango" : "Fase 2: Uva";
        DrawText(title, 24, 18, 22, RED);
        DrawText(TextFormat("PONTOS: %d", score), 330, 18, 22, DARKGRAY);
        DrawText(TextFormat("VIDAS: %d", player.GetLives()), 560, 18, 22, DARKGRAY);
        DrawText(TextFormat("FASE %d/2", currentLevel), 1020, 18, 22, DARKBLUE);

        //Renderização das frutas (com efeito piscante se estiverem derrubadas)
        float fruitDrawSize = (currentLevel == 1) ? 76.0f : 116.0f;
        float fruitHalf = fruitDrawSize * 0.5f;

        for (const auto& fruit : fruits) {
            if (!fruit.collected && fruit.dropTimer > 0.0f) {
                if (fruit.isDropped && ((int)(fruit.dropTimer * 8) % 2 == 0)) {
                    continue;
                }
                if (hasFruitTex) {
                    Rectangle src = { 0.0f, 0.0f, (float)fruitTex.width, (float)fruitTex.height };
                    Rectangle dst = { fruit.position.x - fruitHalf, fruit.position.y - fruitHalf, fruitDrawSize, fruitDrawSize };
                    DrawTexturePro(fruitTex, src, dst, { 0.0f, 0.0f }, 0.0f, WHITE);
                } else {
                    float fallbackR = (currentLevel == 1) ? 28.0f : 44.0f;
                    DrawCircle((int)fruit.position.x, (int)fruit.position.y, fallbackR, currentLevel == 1 ? RED : PURPLE);
                }
            }
        }

        //Renderização dos inimigos (usando polimorfismo no método Draw())
        for (size_t i = 0; i < enemies.size(); i++) {
            Vector2 p = enemies[i]->GetPosition();
            float s = (i < enemyDrawSizes.size()) ? enemyDrawSizes[i] : enemies[i]->GetSize();
            if (dynamic_cast<Boss*>(enemies[i].get()) != nullptr) {
                enemies[i]->Draw();
            } else if (currentLevel == 2 && i < levelAnimalTexs.size()) {
                Texture2D tex = levelAnimalTexs[i];
                Rectangle sRec = { 0.0f, 0.0f, (float)tex.width, (float)tex.height };
                Rectangle dRec = { p.x - s * 0.5f, p.y - s * 0.5f, s, s };
                DrawTexturePro(tex, sRec, dRec, { 0.0f, 0.0f }, 0.0f, WHITE);
            } else {
                enemies[i]->Draw();
            }
        }

        //Renderização do jogador (com efeito piscante durante o tempo de invencibilidade)
        bool isHit = (hitCooldown > 0.0f);
        if (!isHit || ((int)(hitCooldown * 10) % 2 == 0)) {
            player.Draw(isHit);
        }
    }

    EndDrawing();
}