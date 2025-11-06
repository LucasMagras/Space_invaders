#pragma once
#include <glm/glm.hpp>
#include "Shader.h"
#include "Texture.h"

class SpriteRenderer {
public:
    Shader shader;
    GLuint quadVAO;
    SpriteRenderer(const Shader &shaderProgram);
    ~SpriteRenderer();
    void DrawSprite(const Texture2D &texture, glm::vec2 position, glm::vec2 size, float rotate = 0.0f, glm::vec4 color = glm::vec4(1.0f));
private:
    void initRenderData();
};
