
#ifndef OGLFUN_TEXTURE_H
#define OGLFUN_TEXTURE_H

#include "abstractTexture.hpp"

namespace oglfun {


        /**
         * @struct TextureInfo
         * Defines the properties of a 2D texture
        */
        struct TextureInfo {
                TextureFormat           format = TextureFormat::R32_G32_B32_A32;                ///< Format of the data stored in the texture
                TextureWrapMode         uWrapMode = TextureWrapMode::CLAMP;                     ///< Wrapping mode for when the U coordinate is outside range [0, 1]
                TextureWrapMode         vWrapMode = TextureWrapMode::CLAMP;                     ///< Wrapping mode for when the V coordinate is outside range [0, 1]
                TextureFilteringMode    minFilteringMode = TextureFilteringMode::NEAREST;       ///< Filtering mode to be used when the texture gets minified
                TextureFilteringMode    magFilteringMode = TextureFilteringMode::NEAREST;       ///< Filtering mode to be used when the texture gets magnified
                bool                    generateMipMaps = false;                                ///< Indicates if mipmaps must be generated for the texture
        };


        /**
         * @class Texture
         * Models a 1D/2D OpenGL texture
        */
        class Texture : public AbstractTexture {
        public:
                explicit        Texture();
                explicit        Texture(const std::filesystem::path& imgFile, const TextureInfo& info);

                bool            load(const std::filesystem::path& imgFile, const TextureInfo& info);
                bool            load(const unsigned char* data, const uint32_t width, const uint32_t height, const TextureInfo& info);

        private:
                bool            createTexture(const TextureType type, const TextureInfo& info);
        };


} // namespace oglfun 

#endif // OGLFUN_TEXTURE_H
