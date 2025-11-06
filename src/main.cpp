#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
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
    WIN
};

GameState gameState = PLAYING;

// estrutura das balas
struct Bullet : public GameObject {
    glm::vec2 Velocity;
    bool FromPlayer;
};

// colisao AABB simples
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

    // configuracao do player
    GameObject player;
    player.Position = glm::vec2(SCR_WIDTH / 2.0f - 40.0f, SCR_HEIGHT - 80.0f);
    player.Size = glm::vec2(80.0f, 60.0f);
    player.Texture = playerTex;
    player.lives = 3;

    // configuracao dos aliens
    std::vector<GameObject> invaders;
    int rows = 3, cols = 6;
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++) {
            GameObject inv;
            inv.Position = glm::vec2(100 + c * 90.0f, 80 + r * 70.0f);
            inv.Size = glm::vec2(60.0f, 50.0f);
            inv.Texture = invaderTex;
            inv.lives = 3;
            invaders.push_back(inv);
        }

    // lista das balas
    std::vector<Bullet> bullets;

    float playerSpeed = 400.0f;
    float invaderSpeed = 50.0f;
    float invaderDir = 1.0f;
    float lastShot = 0.0f;
    float invaderShotTimer = 0.0f;

    while (!glfwWindowShouldClose(window)) {
        float currentFrame = (float)glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        glfwPollEvents();

        // input player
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

        // mantem o player dentro da janela
        if (player.Position.x < 0) player.Position.x = 0;
        if (player.Position.x + player.Size.x > SCR_WIDTH)
            player.Position.x = SCR_WIDTH - player.Size.x;
        if (player.Position.y < 0) player.Position.y = 0;
        if (player.Position.y + player.Size.y > SCR_HEIGHT)
            player.Position.y = SCR_HEIGHT - player.Size.y;

        // tiro do player
        if (gameState == PLAYING && glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS && currentFrame - lastShot > 0.4f) {
            Bullet b;
            b.Position = glm::vec2(player.Position.x + player.Size.x / 2 - 10, player.Position.y - 30);
            b.Size = glm::vec2(20, 30);
            b.Texture = bulletTex;
            b.Velocity = glm::vec2(0, -500.0f);
            b.FromPlayer = true;
            bullets.push_back(b);
            lastShot = currentFrame;
        }

        // move as balas
        for (auto &b : bullets)
            b.Position += b.Velocity * deltaTime;

        // remove balas fora da tela
        bullets.erase(std::remove_if(bullets.begin(), bullets.end(),
            [](Bullet &b) { return b.Position.y < -50 || b.Position.y > SCR_HEIGHT || b.Destroyed; }), bullets.end());

        // move os aliens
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

        // colisoes
        for (auto &b : bullets) {
            if (b.FromPlayer) {
                for (auto &inv : invaders) {
                    if (checkCollision(b, inv) && !inv.Destroyed) {
                        inv.lives--;
                        b.Destroyed = true;
                        if (inv.lives <= 0) {
                            inv.Destroyed = true;
                        }
                    }
                }
            } else {
                if (checkCollision(b, player) && !player.Destroyed) {
                    player.lives--;
                    b.Destroyed = true;
                    if (player.lives <= 0) {
                        player.Destroyed = true;
                        gameState = GAME_OVER;
                    }
                }
            }
        }

        bullets.erase(std::remove_if(bullets.begin(), bullets.end(), [](Bullet &b) { return b.Destroyed; }), bullets.end());
        invaders.erase(std::remove_if(invaders.begin(), invaders.end(), [](GameObject &inv) { return inv.Destroyed; }), invaders.end());

        // render
        if (gameState == GAME_OVER) {
            glClearColor(0.5f, 0.0f, 0.0f, 1.0f); // vermelho para game over
        } else if (gameState == WIN) {
            glClearColor(0.0f, 0.5f, 0.0f, 1.0f); // verde para vitória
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

            for (auto &b : bullets)
                renderer.DrawSprite(b.Texture, b.Position, b.Size);

            // desenha as vidas na tela usando sprites da nave
            for (int i = 0; i < player.lives; i++) {
                renderer.DrawSprite(player.Texture, glm::vec2(10 + i * 50, SCR_HEIGHT - 50), glm::vec2(30, 30));
            }
        }

        //desenha a nave ou o alien na tela ao final do jogo 
        if (gameState == GAME_OVER) {
            renderer.DrawSprite(invaderTex, glm::vec2(SCR_WIDTH / 2 - 100, SCR_HEIGHT / 2 - 100), glm::vec2(200, 200));
        } else if (gameState == WIN) {
            renderer.DrawSprite(playerTex, glm::vec2(SCR_WIDTH / 2 - 100, SCR_HEIGHT / 2 - 100), glm::vec2(200, 200));
        }

        glfwSwapBuffers(window);

        // verifica vitoria
        if (invaders.empty()) {
            gameState = WIN;
        }

        // verifica se o jogador pressionou R para reiniciar
        if (gameState == GAME_OVER || gameState == WIN) {
            if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS) {
                // reinicia o jogo
                gameState = PLAYING;
                player.Destroyed = false;
                player.lives = 3;
                player.Position = glm::vec2(SCR_WIDTH / 2.0f - 40.0f, SCR_HEIGHT - 80.0f);

                invaders.clear();
                int rows = 3, cols = 6;
                for (int r = 0; r < rows; r++)
                    for (int c = 0; c < cols; c++) {
                        GameObject inv;
                        inv.Position = glm::vec2(100 + c * 90.0f, 80 + r * 70.0f);
                        inv.Size = glm::vec2(60.0f, 50.0f);
                        inv.Texture = invaderTex;
                        inv.lives = 3;
                        invaders.push_back(inv);
                    }

                bullets.clear();
                invaderDir = 1.0f;
                lastShot = 0.0f;
                invaderShotTimer = 0.0f;
            }
        }
    }

    glfwTerminate();
    return 0;
}
