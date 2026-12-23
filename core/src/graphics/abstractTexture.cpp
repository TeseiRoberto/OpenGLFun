
#include "abstractTexture.hpp"
#include "stb_image.h"

namespace oglfun {


        /**
         * @class AbstractTexture::AbstractTexture
         * Creates an invalid (uninitialized) texture instance
        */
        AbstractTexture::AbstractTexture()
                : m_textureType(GL_TEXTURE_2D)
                , m_textureFormat(GL_RGBA)
                , m_textureHandle(INVALID_TEXTURE_HANDLE)
        {
                // Nothing to do here...
        }


        /**
         * @brief AbstractTexture::~AbstractTexture
         * Unloads the texture, if not done yet
        */
        AbstractTexture::~AbstractTexture()
        {
                unload();
        }


        /**
         * @brief AbstractTexture::AbstractTexture
         * Move constructor
        */
        AbstractTexture::AbstractTexture(AbstractTexture&& other) noexcept
                : m_textureType(GL_TEXTURE_2D)
                , m_textureFormat(GL_RGBA)
                , m_textureHandle(INVALID_TEXTURE_HANDLE)
        {
                *this = std::move(other);
        }


        /**
         * @brief AbstractTexture::operator =
         * Move assignment operator.
         * Moves the ownerwhip of the texture stored by @p other to this instance.
         * If this instance has already loaded a texture, then it gets unloaded first.
        */
        AbstractTexture& AbstractTexture::operator =(AbstractTexture&& other) noexcept
        {
                if(this == &other)
                        return *this;

                this->unload();

                this->m_textureHandle = other.m_textureHandle;
                this->m_textureFormat = other.m_textureFormat;
                this->m_textureType = other.m_textureType;

                other.m_textureHandle = INVALID_TEXTURE_HANDLE;
                return *this;
        }


        /**
         * @brief AbstractTexture::bind
         * Binds this texture to the last texture unit activated by glActivateTexture.
         * Next draw calls will use such texture, until Texture::unbind is not called
        */
        void AbstractTexture::bind()
        {
                if( !isValid() )
                        return;

                glBindTexture(m_textureType, m_textureHandle);
        }


        /**
         * @brief AbstractTexture::unload
         * Deletes the currently loaded texture, if any
        */
        void AbstractTexture::unload()
        {
                if( !isValid() )
                        return;

                glDeleteTextures(1, &m_textureHandle);
                m_textureHandle = INVALID_TEXTURE_HANDLE;
        }


        /**
         * @brief AbstractTexture::translate
         * Converts the TextureType enum @p from to the native GLenum value @p to
         * @return True on success, false otherwise
        */
        bool AbstractTexture::translate(const TextureType& from, GLenum& to)
        {
                bool success = false;
                switch(from)
                {
                        case TextureType::TEXTURE_1D:
                                to = GL_TEXTURE_1D;
                                success = true;
                                break;

                        case TextureType::TEXTURE_2D:
                                to = GL_TEXTURE_2D;
                                success = true;
                                break;

                        case TextureType::TEXTURE_3D:
                                to = GL_TEXTURE_3D;
                                success = true;
                                break;

                        default:
                                break;
                }

                return success;
        }


        /**
         * @brief AbstractTexture::translate
         * Converts the TextureFormat enum @p from to the native GLenum value @p to
         * @return True on success, false otherwise
        */
        bool AbstractTexture::translate(const TextureFormat& from, GLenum& to)
        {
                bool success = false;
                switch(from)
                {
                        case TextureFormat::R32:
                                success = true;
                                to = GL_RED;
                                break;

                        case TextureFormat::R32_G32:
                                success = true;
                                to = GL_RG;
                                break;

                        case TextureFormat::R32_G32_B32:
                                success = true;
                                to = GL_RGB;
                                break;

                        case TextureFormat::R32_G32_B32_A32:
                                success = true;
                                to = GL_RGBA;
                                break;

                        case TextureFormat::D32:
                                success = true;
                                to = GL_DEPTH_COMPONENT;
                                break;

                        case TextureFormat::D32_S32:
                                success = true;
                                to = GL_DEPTH_STENCIL;
                                break;

                        default:
                                break;
                }

                return success;
        }


        /**
         * @ AbstractTexture::translate
         * Converts the TextureWrapMode enum @p from to the native GLenum value @p to
         * @return True on success, false otherwise
        */
        bool AbstractTexture::translate(const TextureWrapMode& from, GLenum& to)
        {
                bool success = false;

                switch(from)
                {
                        case TextureWrapMode::CLAMP:
                                to = GL_CLAMP_TO_EDGE;
                                success = true;
                                break;

                        case TextureWrapMode::REPEAT:
                                to = GL_REPEAT;
                                success = true;
                                break;

                        case TextureWrapMode::MIRROR_REPEAT:
                                to = GL_MIRRORED_REPEAT;
                                success = true;
                                break;

                        default:
                                break;
                }

                return success;
        }


        /**
         * @brief AbstractTexture::translate
         * Converts the TextureFilteringMode enum @p from to the native GLenum value @p to
         * @return True on success, false otherwise
        */
        bool AbstractTexture::translate(const TextureFilteringMode& from, GLenum& to)
        {
                bool success = false;

                switch(from)
                {
                        case TextureFilteringMode::NEAREST:
                                to = GL_NEAREST;
                                success = true;
                                break;

                        case TextureFilteringMode::LINEAR:
                                to = GL_LINEAR;
                                success = true;
                                break;

                        default:
                                break;
                }

                return success;
        }


} // namespace oglfun
