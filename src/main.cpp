#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <random>
#include "Shader.h"
#include "SpriteRenderer.h"
#include "Texture.h"
#include "GameObject.h"

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

float deltaTime = 0.0f;
float lastFrame = 0.0f;

enum GameState {
    PLAYING,
    GAME_OVER,
    WIN,
    LEVEL_UP,
    POWER_UP_SELECT
};

GameState gameState = PLAYING;

enum PowerUpType {
    HEALTH,
    SHIELD,
    DAMAGE,
    FIRERATE
};

struct PowerUp : public GameObject {
    PowerUpType type;
    float fallSpeed = 100.0f;
};

// estrutura das balas
struct Bullet : public GameObject {
    glm::vec2 Velocity;
    bool FromPlayer;
    int damage = 1;
};

// função para configurar nível
void setupLevel(int level, std::vector<GameObject> &invaders, GameObject &boss, bool &isBossLevel, Texture2D invaderTex, Texture2D earlyBossTex, Texture2D midBossTex, Texture2D finalBossTex, float &invaderSpeed, float &invaderShotTimer) {
    invaders.clear();
    isBossLevel = (level == 4 || level == 7 || level == 10);
    if (isBossLevel) {
        boss.Position = glm::vec2(SCR_WIDTH / 2 - 50, 100);
        boss.Size = glm::vec2(100, 80);
        if (level == 4) {
            boss.lives = 1;
            boss.Texture = earlyBossTex;
        } else if (level == 7) {
            boss.lives = 1;
            boss.Texture = midBossTex;
        } else {
            boss.lives = 1;
            boss.Texture = finalBossTex;
        }
        boss.Destroyed = false;
    } else {
        int numAliens = 5 + (level - 1) * 2; // nível 1: 5, nível 2: 7, ..., nível 9: 23
        if (level == 9) numAliens = 24; // nível 9: 24
        int rows = (numAliens + 5) / 6; // calcula número de linhas
        int cols = 6;
        for (int r = 0; r < rows; r++)
            for (int c = 0; c < cols && (r * cols + c) < numAliens; c++) {
                GameObject inv;
                inv.Position = glm::vec2(100 + c * 90.0f, 80 + r * 70.0f);
                inv.Size = glm::vec2(60.0f, 50.0f);
                inv.Texture = invaderTex;
                inv.lives = 3 + (level - 1) / 2; // aumenta a vida conforme o nível
                invaders.push_back(inv);
            }
    }
    invaderSpeed = 50.0f + (level - 1) * 10.0f; // aumenta velocidade conforme nível
    invaderShotTimer = 1.0f - (level - 1) * 0.05f; // diminui intervalo entre tiros conforme nível
    if (invaderShotTimer < 0.5f) invaderShotTimer = 0.5f;
}

// colisão AABB simples
bool checkCollision(const GameObject &a, const GameObject &b) {
    bool collisionX = a.Position.x + a.Size.x >= b.Position.x &&
                      b.Position.x + b.Size.x >= a.Position.x;
    bool collisionY = a.Position.y + a.Size.y >= b.Position.y &&
                      b.Position.y + b.Size.y >= a.Position.y;
    return collisionX && collisionY;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

int main() {
    srand((unsigned)time(0));

    if (!glfwInit()) {
        std::cerr << "Falha ao iniciar GLFW\n";
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Space Invaders - OpenGL", NULL, NULL);
    if (!window) {
        std::cerr << "Falha ao criar janela\n";
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    glewExperimental = GL_TRUE;
    GLenum glewStatus = glewInit();
    if (glewStatus != GLEW_OK) {
        std::cerr << "Erro ao iniciar GLEW: " << glewGetErrorString(glewStatus) << std::endl;
        return -1;
    }

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    Shader shader("shaders/sprite.vs", "shaders/sprite.fs");
    glm::mat4 projection = glm::ortho(0.0f, static_cast<float>(SCR_WIDTH),
                                      static_cast<float>(SCR_HEIGHT), 0.0f, -1.0f, 1.0f);
    shader.use();
    shader.setMat4("projection", projection);

    SpriteRenderer renderer(shader);

    // carrega texturas
    Texture2D bgTex = Texture2D::loadFromFile("img/background.png");
    Texture2D playerTex = Texture2D::loadFromFile("img/player.png");
    Texture2D invaderTex = Texture2D::loadFromFile("img/invader.png");
    Texture2D bulletTex = Texture2D::loadFromFile("img/bullet.png");

    // carrega texturas adicionais (power ups e chefes)
    Texture2D vidaTex = Texture2D::loadFromFile("img/vida.png");
    Texture2D escudoTex = Texture2D::loadFromFile("img/escudo.png");
    Texture2D espadaTex = Texture2D::loadFromFile("img/espada.png");
    Texture2D raioTex = Texture2D::loadFromFile("img/raio.png");
    Texture2D earlyBossTex = Texture2D::loadFromFile("img/early_boss.png");
    Texture2D midBossTex = Texture2D::loadFromFile("img/mid_boss.png");
    Texture2D finalBossTex = Texture2D::loadFromFile("img/final_boss.png");

    // configuração do player
    GameObject player;
    player.Position = glm::vec2(SCR_WIDTH / 2.0f - 40.0f, SCR_HEIGHT - 80.0f);
    player.Size = glm::vec2(80.0f, 60.0f);
    player.Texture = playerTex;
    player.lives = 3;

    // variáveis de nível
    int currentLevel = 1;
    int maxLevel = 10;
    bool isBossLevel = false;
    GameObject boss;

    // configuração dos inimigos
    std::vector<GameObject> invaders;
    std::vector<GameObject> smallInvaders; // inimigos menores do primeiro chefe

    // lista de balas
    std::vector<Bullet> bullets;

    // lista de power ups
    std::vector<PowerUp> powerUps;

    float playerSpeed = 400.0f;
    float bulletSpeed = 500.0f;
    float invaderSpeed = 50.0f;
    float invaderDir = 1.0f;
    float bossDir = 1.0f;
    float bossShotTimer = 0.0f;
    float lastShot = 0.0f;
    float invaderShotTimer = 0.0f;

    setupLevel(currentLevel, invaders, boss, isBossLevel, invaderTex, earlyBossTex, midBossTex, finalBossTex, invaderSpeed, invaderShotTimer);
    float shotCooldown = 0.4f; // tempo entre tiros do jogador
    int playerDamage = 1; // dano base do jogador
    bool hasShield = false;
    float shieldTimer = 0.0f;
    float damageBoostTimer = 0.0f;
    float speedBoostTimer = 0.0f;

    // efeitos permanentes escolhidos na tela de seleção de power up
    bool permanentHealth = false;
    bool permanentShield = false;
    bool permanentDamage = false;
    bool permanentSpeed = false;
    bool permanentFireRate = false;

    // efeitos temporários (coletáveis por power up durante a fase)
    bool temporaryDamage = false;
    bool temporarySpeed = false;

    // estoque de escudos
    int shieldInventory = 0;

    // seleção de power ups após certos níveis
    std::vector<PowerUpType> selectedPowerUps;

    while (!glfwWindowShouldClose(window)) {
        float currentFrame = (float)glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        glfwPollEvents();

        // entrada do jogador
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, true);

        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
            player.Position.x -= playerSpeed * deltaTime;
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
            player.Position.x += playerSpeed * deltaTime;
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
            player.Position.y -= playerSpeed * deltaTime;
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
            player.Position.y += playerSpeed * deltaTime;

        // usar escudo (se o jogador tiver)
        if (gameState == PLAYING && glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS && shieldInventory > 0) {
            hasShield = true;
            shieldTimer = 10.0f;
            shieldInventory--;
        }

        // manter jogador dentro da tela
        if (player.Position.x < 0) player.Position.x = 0;
        if (player.Position.x + player.Size.x > SCR_WIDTH)
            player.Position.x = SCR_WIDTH - player.Size.x;
        if (player.Position.y < 0) player.Position.y = 0;
        if (player.Position.y + player.Size.y > SCR_HEIGHT)
            player.Position.y = SCR_HEIGHT - player.Size.y;

        // tiro do jogador
        float currentCooldown = shotCooldown;
        if (speedBoostTimer > 0) currentCooldown *= 0.5f; // boost de cadência de tiro temporário
        if (gameState == PLAYING && glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS && currentFrame - lastShot > currentCooldown) {
            Bullet b;
            b.Position = glm::vec2(player.Position.x + player.Size.x / 2 - 10, player.Position.y - 30);
            b.Size = glm::vec2(20, 30);
            b.Texture = bulletTex;
            b.Velocity = glm::vec2(0, -bulletSpeed);
            b.FromPlayer = true;
            b.damage = playerDamage + (damageBoostTimer > 0 ? 1 : 0); // bônus temporário de dano
            bullets.push_back(b);
            lastShot = currentFrame;
        }

        // mover balas
        for (auto &b : bullets)
            b.Position += b.Velocity * deltaTime;

        // remover balas fora da tela
        bullets.erase(std::remove_if(bullets.begin(), bullets.end(),
            [](Bullet &b) { return b.Position.y < -50 || b.Position.y > SCR_HEIGHT || b.Destroyed; }), bullets.end());

        // mover aliens
        bool changeDir = false;
        for (auto &inv : invaders) {
            inv.Position.x += invaderDir * invaderSpeed * deltaTime;
            if (inv.Position.x <= 0 || inv.Position.x + inv.Size.x >= SCR_WIDTH)
                changeDir = true;
        }
        if (changeDir) {
            invaderDir *= -1;
            for (auto &inv : invaders)
                inv.Position.y += 20;
        }

        // tiro dos aliens
        invaderShotTimer += deltaTime;
        if (invaderShotTimer > 1.0f && !invaders.empty()) {
            int shooter = rand() % invaders.size();
            Bullet b;
            b.Position = glm::vec2(invaders[shooter].Position.x + invaders[shooter].Size.x / 2 - 10,
                                   invaders[shooter].Position.y + invaders[shooter].Size.y);
            b.Size = glm::vec2(20, 30);
            b.Texture = bulletTex;
            b.Velocity = glm::vec2(0, 200.0f);
            b.FromPlayer = false;
            bullets.push_back(b);
            invaderShotTimer = 0.0f;
        }

        // colisão balas → inimigos / boss / jogador
        for (auto &b : bullets) {
            if (b.FromPlayer) {
                for (auto &inv : invaders) {
                    if (checkCollision(b, inv) && !inv.Destroyed) {
                        inv.lives -= b.damage;
                        b.Destroyed = true;
                        if (inv.lives <= 0) {
                            inv.Destroyed = true;
                            // chance de gerar power up
                            if (rand() % 3 == 0) { 
                                PowerUp pu;
                                pu.Position = inv.Position;
                                pu.Size = glm::vec2(40, 40);
                                pu.type = static_cast<PowerUpType>(rand() % 4);
                                if (pu.type == HEALTH) pu.Texture = vidaTex;
                                else if (pu.type == SHIELD) pu.Texture = escudoTex;
                                else if (pu.type == DAMAGE) pu.Texture = espadaTex;
                                else pu.Texture = raioTex;
                                powerUps.push_back(pu);
                            }
                        }
                    }
                }
                // colisão com boss
                if (isBossLevel && checkCollision(b, boss) && !boss.Destroyed) {
                    boss.lives -= b.damage;
                    b.Destroyed = true;
                    if (boss.lives <= 0) {
                        boss.Destroyed = true;
                        player.lives = 3; // recupera vida ao derrotar chefe
                    }
                }
            } else {
                if (checkCollision(b, player) && !player.Destroyed) {
                    if (!hasShield) {
                        player.lives--;
                        if (player.lives <= 0) {
                            player.Destroyed = true;
                            gameState = GAME_OVER;
                        }
                    } else {
                        hasShield = false; // escudo absorve o dano
                    }
                    b.Destroyed = true;
                }
            }
        }

        // colisão jogador → inimigos
        for (auto &inv : invaders) {
            if (checkCollision(player, inv) && !inv.Destroyed && !player.Destroyed) {
                player.lives--;
                if (player.lives <= 0) {
                    player.Destroyed = true;
                    gameState = GAME_OVER;
                }
            }
        }

        // colisão jogador → boss
        if (isBossLevel && checkCollision(player, boss) && !boss.Destroyed && !player.Destroyed) {
            player.lives--;
            if (player.lives <= 0) {
                player.Destroyed = true;
                gameState = GAME_OVER;
            }
        }

        // mover power ups
        for (auto &pu : powerUps) {
            pu.Position.y += pu.fallSpeed * deltaTime;
        }

        // colisão jogador → power ups
        for (auto &pu : powerUps) {
            if (checkCollision(player, pu) && !pu.Destroyed) {
                pu.Destroyed = true;
                if (pu.type == HEALTH) {
                    if (player.lives < 7) player.lives++;
                } else if (pu.type == SHIELD) {
                    hasShield = true;
                } else if (pu.type == DAMAGE) {
                    temporaryDamage = true;
                    playerDamage = 2;
                } else if (pu.type == FIRERATE) {
                    speedBoostTimer = 10.0f;
                }
            }
        }

        // remover power ups fora da tela ou já coletados
        powerUps.erase(std::remove_if(powerUps.begin(), powerUps.end(),
            [](PowerUp &pu) { return pu.Position.y > SCR_HEIGHT || pu.Destroyed; }), powerUps.end());

        // atualizar timers
        if (shieldTimer > 0) {
            shieldTimer -= deltaTime;
            if (shieldTimer <= 0) {
                hasShield = false;
            }
        }
        if (damageBoostTimer > 0) {
            damageBoostTimer -= deltaTime;
        }
        if (speedBoostTimer > 0) {
            speedBoostTimer -= deltaTime;
        }

        bullets.erase(std::remove_if(bullets.begin(), bullets.end(), [](Bullet &b) { return b.Destroyed; }), bullets.end());
        invaders.erase(std::remove_if(invaders.begin(), invaders.end(), [](GameObject &inv) { return inv.Destroyed; }), invaders.end());

        // renderização
        if (gameState == GAME_OVER) {
            glClearColor(0.5f, 0.0f, 0.0f, 1.0f); // vermelho = derrota
        } else if (gameState == WIN) {
            glClearColor(0.0f, 0.5f, 0.0f, 1.0f); // verde = vitória
        } else if (gameState == POWER_UP_SELECT) {
            glClearColor(0.1f, 0.1f, 0.2f, 1.0f); // azul escuro = seleção de poder
        } else {
            glClearColor(0.05f, 0.05f, 0.1f, 1.0f);
        }
        glClear(GL_COLOR_BUFFER_BIT);

        if (gameState == PLAYING) {
            renderer.DrawSprite(bgTex, glm::vec2(0,0), glm::vec2(SCR_WIDTH, SCR_HEIGHT));
            if (!player.Destroyed) {
                renderer.DrawSprite(player.Texture, player.Position, player.Size);
            }

            for (auto &inv : invaders)
                if (!inv.Destroyed)
                    renderer.DrawSprite(inv.Texture, inv.Position, inv.Size);

            // desenha boss se for nível de chefe
            if (isBossLevel && !boss.Destroyed) {
                renderer.DrawSprite(boss.Texture, boss.Position, boss.Size);
            }

            for (auto &b : bullets)
                renderer.DrawSprite(b.Texture, b.Position, b.Size);

            // desenha power ups na tela
            for (auto &pu : powerUps)
                if (!pu.Destroyed)
                    renderer.DrawSprite(pu.Texture, pu.Position, pu.Size);

            // desenha vidas do jogador na HUD
            for (int i = 0; i < player.lives; i++) {
                renderer.DrawSprite(player.Texture, glm::vec2(10 + i * 50, SCR_HEIGHT - 50), glm::vec2(30, 30));
            }

            // desenha escudo ativo
            if (hasShield) {
                renderer.DrawSprite(escudoTex, player.Position, player.Size);
            }
        } else if (gameState == POWER_UP_SELECT) {
            renderer.DrawSprite(bgTex, glm::vec2(0,0), glm::vec2(SCR_WIDTH, SCR_HEIGHT));
            // desenha opções de power up
            for (size_t i = 0; i < selectedPowerUps.size(); i++) {
                Texture2D tex;
                if (selectedPowerUps[i] == HEALTH) tex = vidaTex;
                else if (selectedPowerUps[i] == SHIELD) tex = escudoTex;
                else if (selectedPowerUps[i] == DAMAGE) tex = espadaTex;
                else tex = raioTex;
                renderer.DrawSprite(tex, glm::vec2(200 + i * 200, 300), glm::vec2(80, 80));
            }
        }

        // tela final derrota
        if (gameState == GAME_OVER) {
            renderer.DrawSprite(invaderTex, glm::vec2(SCR_WIDTH / 2 - 100, SCR_HEIGHT / 2 - 100), glm::vec2(200, 200));
        } 
        // tela final vitória
        else if (gameState == WIN) {
            renderer.DrawSprite(playerTex, glm::vec2(SCR_WIDTH / 2 - 100, SCR_HEIGHT / 2 - 100), glm::vec2(200, 200));
        }

        glfwSwapBuffers(window);

        // verifica se o jogador venceu o nível
        if (invaders.empty() && (!isBossLevel || boss.Destroyed)) {
            if (currentLevel < maxLevel) {
                currentLevel++;
                // vai para a tela de seleção de power up após nível 3, 6 e 9
                if (currentLevel - 1 == 3 || currentLevel - 1 == 6 || currentLevel - 1 == 9) {
                    gameState = POWER_UP_SELECT;
                } else {
                    gameState = PLAYING;
                }
                // configura próximo nível
                setupLevel(currentLevel, invaders, boss, isBossLevel, invaderTex, earlyBossTex, midBossTex, finalBossTex, invaderSpeed, invaderShotTimer);
                player.Position = glm::vec2(SCR_WIDTH / 2.0f - 40.0f, SCR_HEIGHT - 80.0f);
                bullets.clear();
                powerUps.clear();
                smallInvaders.clear();
                invaderDir = 1.0f;
                lastShot = 0.0f;
                invaderShotTimer = 0.0f;
                bossShotTimer = 0.0f;
                hasShield = false;
                shieldTimer = 0.0f;
                damageBoostTimer = 0.0f;
                speedBoostTimer = 0.0f;
                // remove efeitos temporários
                temporaryDamage = false;
                temporarySpeed = false;
                playerDamage = permanentDamage ? 2 : 1;
                playerSpeed = permanentSpeed ? 500.0f : 400.0f;
                bulletSpeed = permanentSpeed ? 700.0f : 500.0f;
                shotCooldown = permanentFireRate ? 0.2f : 0.4f;
            } else {
                gameState = WIN;
            }
        }

        // reiniciar jogo após vitória ou derrota
        if (gameState == GAME_OVER || gameState == WIN) {
            if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS) {
                gameState = PLAYING;
                player.Destroyed = false;
                player.lives = 3;
                player.Position = glm::vec2(SCR_WIDTH / 2.0f - 40.0f, SCR_HEIGHT - 80.0f);

                currentLevel = 1;
                isBossLevel = false;
                boss.Destroyed = true;

                invaders.clear();
                setupLevel(currentLevel, invaders, boss, isBossLevel, invaderTex, earlyBossTex, midBossTex, finalBossTex, invaderSpeed, invaderShotTimer);

                bullets.clear();
                powerUps.clear();
                invaderDir = 1.0f;
                lastShot = 0.0f;
                invaderShotTimer = 0.0f;
                hasShield = false;
                shieldTimer = 0.0f;
                damageBoostTimer = 0.0f;
                speedBoostTimer = 0.0f;

                // resetar power ups permanentes
                permanentHealth = false;
                permanentShield = false;
                permanentDamage = false;
                permanentSpeed = false;
                permanentFireRate = false;
                playerDamage = 1;
                playerSpeed = 400.0f;
                bulletSpeed = 500.0f;
                shotCooldown = 0.4f;
            }
        }

        // transição de nível
        if (gameState == LEVEL_UP) {
            if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
                gameState = PLAYING;
            }
        }

        // tela de seleção de power up
        if (gameState == POWER_UP_SELECT) {
            // gerar 2 opções aleatórias se ainda não geradas
            if (selectedPowerUps.empty()) {
                std::vector<PowerUpType> allTypes = {HEALTH, SHIELD, DAMAGE, FIRERATE};
                std::shuffle(allTypes.begin(), allTypes.end(), std::mt19937{std::random_device{}()});
                selectedPowerUps.push_back(allTypes[0]);
                selectedPowerUps.push_back(allTypes[1]);
            }
            // escolher opção 1
            if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS && !selectedPowerUps.empty()) {
                PowerUpType selected = selectedPowerUps[0];
                if (selected == HEALTH) {
                    permanentHealth = true;
                    player.lives += 1;
                } else if (selected == SHIELD) {
                    shieldInventory++;
                } else if (selected == DAMAGE) {
                    permanentDamage = true;
                    playerDamage = 2;
                } else if (selected == FIRERATE) {
                    permanentFireRate = true;
                    shotCooldown = 0.2f;
                }
                selectedPowerUps.clear();
                gameState = PLAYING;
            } 
            // escolher opção 2
            else if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS && selectedPowerUps.size() > 1) {
                PowerUpType selected = selectedPowerUps[1];
                if (selected == HEALTH) {
                    permanentHealth = true;
                    player.lives += 1;
                } else if (selected == SHIELD) {
                    shieldInventory++;
                } else if (selected == DAMAGE) {
                    permanentDamage = true;
                    playerDamage = 2;
                } else if (selected == FIRERATE) {
                    permanentFireRate = true;
                    shotCooldown = 0.2f;
                }
                selectedPowerUps.clear();
                gameState = PLAYING;
            }
        }
    }

    glfwTerminate();
    return 0;
}
