
#ifndef OGLFUN_ABSTRACT_TEXTURE_H
#define OGLFUN_ABSTRACT_TEXTURE_H

#include <cstdint>
#include <filesystem>
#include "glad/glad.h"

namespace oglfun {


        /**
         * @enum TextureType
         * Enumerates the types of texture supported by oglfun
        */
        enum class TextureType : uint8_t {
                TEXTURE_1D = 0,
                TEXTURE_2D,
                TEXTURE_3D,
        };


        /**
         * @enum TextureFormat
         * Enumerates formats of data that can be stored in a texture
        */
        enum class TextureFormat : uint8_t {
                R32 = 0,                ///< Single, 32 bit float, color value
                R32_G32,                ///< Two, 32 bit float, color values
                R32_G32_B32,            ///< Three, 32 bit float, color values
                R32_G32_B32_A32,        ///< Four, 32 bit float, color values
                D32,                    ///< Single, 32 bit float, depth value
                D32_S32,                ///< Two 32 bit float values, one for depth and one for stencil
        };


        /**
         * @enum TextureWrapMode
         * Enumerates the wrapping modes that can be used when a texture is sampled
         * with a coordinate outside of the range [0, 1]
         */
        enum class TextureWrapMode : uint8_t {
                CLAMP = 0,              ///< Clamp the coordinate in the range [0, 1]
                REPEAT,                 ///< Discards the sign and the integral part of the coordinate, if it is outside [0, 1]
                MIRROR_REPEAT,          ///< As REPEAT, but mirrors the texture after each change of the coordinate's integral part
        };



        /**
         * @enum TextureFilteringMode
         * Enumerates the modes that can be used to filter a texture during sampling
         */
        enum class TextureFilteringMode : uint8_t {
                NEAREST = 0,            ///< Use the color of the nearest texel
                LINEAR,                 ///< Use a weighted average of the 4 texels that are closest to the point being sampled
        };


        /**
         * @class AbstractTexture
         * Models a generic OpenGL texture.
         * Common base class for oglfun::Texture, oglfun::Texture3D and oglfun::TextureArray
         */
        class AbstractTexture {
        public:
                                        ~AbstractTexture();

                explicit                AbstractTexture(AbstractTexture&& other) noexcept;
                AbstractTexture&        operator =(AbstractTexture&& other) noexcept;

                // Disable copies
                explicit                AbstractTexture(const AbstractTexture& other) = delete;
                AbstractTexture&        operator =(const AbstractTexture& other) = delete;

                inline bool             isValid() const         { return (m_textureHandle != INVALID_TEXTURE_HANDLE); }

                void                    bind();
                inline void             unbind() const          { glBindTexture(m_textureType, 0); }

                void                    unload();

        protected:

                /**
                 * @struct Pixmap
                 * Models an image stored in local RAM memory
                 * TODO: Create a class and expose it outside of Texture
                 */
                struct Pixmap {
                        unsigned char*  data = nullptr;         ///< Raw data of the pixmap (ordered by rows)
                        int             width = 0;              ///< Width of the image
                        int             height = 0;             ///< Height of the image
                        int             channelsNum = 0;        ///< Number of channels for the image

                        inline bool     isValid() const         { return (data != nullptr && width > 0 && height > 0 && channelsNum > 0); }
                };

                explicit                AbstractTexture();

                static bool             translate(const TextureType& from, GLenum& to);
                static bool             translate(const TextureWrapMode& from, GLenum& to);
                static bool             translate(const TextureFilteringMode& from, GLenum& to);
                static bool             translate(const TextureFormat& from, GLenum& to);


                GLenum                  m_textureType = GL_TEXTURE_2D;                  ///< Target to which the texture will be bound
                GLenum                  m_textureFormat = GL_RGBA;                      ///< Format of the texture data
                GLuint                  m_textureHandle = INVALID_TEXTURE_HANDLE;       ///< Handle to the the texture object

                static constexpr GLuint INVALID_TEXTURE_HANDLE = 0;                     ///< Value used to signal that a texture handle is invalid
        };

} // namespace oglfun

#endif // OGLFUN_ABSTRACT_TEXTURE_H

