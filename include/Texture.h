#pragma once
#include <GL/glew.h>
#include <string>

class Texture2D {
public:
    GLuint ID;
    int Width, Height, Channels;
    Texture2D();
    void Bind() const;
    static Texture2D loadFromFile(const std::string &path, bool alpha = true);
};
