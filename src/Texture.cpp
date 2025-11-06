#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include "Texture.h"
#include <iostream>

Texture2D::Texture2D() : ID(0), Width(0), Height(0), Channels(0) {}

Texture2D Texture2D::loadFromFile(const std::string &path, bool alpha) {
    Texture2D tex;
    stbi_set_flip_vertically_on_load(true);
    unsigned char* data = stbi_load(path.c_str(), &tex.Width, &tex.Height, &tex.Channels, 0);
    if (!data) {
        std::cerr << "Falha ao carregar textura: " << path << std::endl;
        return tex;
    }

    glGenTextures(1, &tex.ID);
    glBindTexture(GL_TEXTURE_2D, tex.ID);

    GLint internalFormat = (tex.Channels == 4) ? GL_RGBA : GL_RGB;
    GLenum dataFormat = (tex.Channels == 4) ? GL_RGBA : GL_RGB;

    glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, tex.Width, tex.Height, 0, dataFormat, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    stbi_image_free(data);
    glBindTexture(GL_TEXTURE_2D, 0);
    return tex;
}

void Texture2D::Bind() const {
    glBindTexture(GL_TEXTURE_2D, ID);
}
