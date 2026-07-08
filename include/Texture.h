#pragma once

#include <string>
#include <unordered_map>

namespace GameEditor {

class TextureManager {
public:
    static unsigned int GetOrLoad(const std::string& path);
    static unsigned int GetWhiteTexture();
    static void ClearCache();

private:
    static std::unordered_map<std::string, unsigned int> s_Cache;
    static unsigned int s_WhiteTexture;
};

}
