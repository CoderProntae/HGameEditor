#include "Texture.h"

#include <glad/gl.h>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include <cstdio>

namespace GameEditor {

std::unordered_map<std::string, unsigned int> TextureManager::s_Cache;
unsigned int TextureManager::s_WhiteTexture = 0;

unsigned int TextureManager::GetWhiteTexture() {
    if (s_WhiteTexture == 0) {
        unsigned char whitePixel[4] = {255, 255, 255, 255};
        glGenTextures(1, &s_WhiteTexture);
        glBindTexture(GL_TEXTURE_2D, s_WhiteTexture);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, whitePixel);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glBindTexture(GL_TEXTURE_2D, 0);
    }
    return s_WhiteTexture;
}

unsigned int TextureManager::GetOrLoad(const std::string& path) {
    if (path.empty()) {
        return GetWhiteTexture();
    }

    auto it = s_Cache.find(path);
    if (it != s_Cache.end()) {
        return it->second;
    }

    int width = 0;
    int height = 0;
    int channels = 0;
    stbi_set_flip_vertically_on_load(1);
    unsigned char* data = stbi_load(path.c_str(), &width, &height, &channels, 0);

    if (data == nullptr) {
        std::fprintf(stderr, "Tekstur yuklenemedi: %s\n", path.c_str());
        s_Cache[path] = GetWhiteTexture();
        return GetWhiteTexture();
    }

    unsigned int format = GL_RGB;
    if (channels == 1) {
        format = GL_RED;
    } else if (channels == 3) {
        format = GL_RGB;
    } else if (channels == 4) {
        format = GL_RGBA;
    }

    unsigned int textureId = 0;
    glGenTextures(1, &textureId);
    glBindTexture(GL_TEXTURE_2D, textureId);
    glTexImage2D(GL_TEXTURE_2D, 0, static_cast<int>(format), width, height, 0, format, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);

    stbi_image_free(data);

    s_Cache[path] = textureId;
    return textureId;
}

void TextureManager::ClearCache() {
    for (auto& pair : s_Cache) {
        unsigned int id = pair.second;
        if (id != s_WhiteTexture) {
            glDeleteTextures(1, &id);
        }
    }
    s_Cache.clear();
}

}
