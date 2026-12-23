
#include "texture.hpp"
#include "logging.hpp"
#include "stb_image.h"

namespace oglfun {


        /**
         * @brief Texture::Texture
         * Creates an invalid (uninitialized) texture instance
        */
        Texture::Texture()
                : AbstractTexture()
        {
                // Nothing to do here...
        }


        /**
         * @brief Texture::Texture
         * Creates a 1D/2D texure instance by loading the specified image
         * @param imgFile Path to the image file to be loaded
         * @param info Describes the properties of the texture
        */
        Texture::Texture(const std::filesystem::path& imgFile, const TextureInfo& info)
                : AbstractTexture()
        {
                load(imgFile, info);
        }


        /**
         * @brief Texture::load
         * Tries to create a 1D/2D texture by loading the specified image
         * @param imgFile Path to the file that contains the image to be loaded
         * @param info Describes the properties of the texture
         * @return True on success, false otherwise
         * @note If a texture is already loaded by the instance, then it gets unloaded
        */
        bool Texture::load(const std::filesystem::path& imgFile, const TextureInfo& info)
        {
                // Load the image using stb image
                Pixmap pixmap;
                pixmap.data = stbi_load(imgFile.c_str(), &pixmap.width, &pixmap.height, &pixmap.channelsNum, 0);

                if( !pixmap.isValid() )
                {
                        LOG_ERROR("Texture::load() failed: failed to load image from file \"%s\"!", imgFile.string().c_str());
                        return false;
                }

                // Try to create the texture and upload pixmap into it
                load(pixmap.data, static_cast<uint32_t>(pixmap.width), static_cast<uint32_t>(pixmap.height), info);

                stbi_image_free(pixmap.data);
                return (m_textureHandle != INVALID_TEXTURE_HANDLE);
        }


        /**
         * @brief Texture::load
         * Tries to create a 1D/2D texture by loading the specified data
         * @param data Data to be transfered to the texture
         * @param width Width of the texture
         * @param height Height of the texture
         * @param info Describes the properties of the texture
         * @return True on success, false otherwise
         * @note If a texture is already loaded by the instance, then it gets unloaded first
         */
        bool Texture::load(const unsigned char* data, const uint32_t width, const uint32_t height, const TextureInfo& info)
        {
                if(data == nullptr)
                {
                        LOG_ERROR("Texture::load() failed, given data is nullptr!");
                        return false;
                }

                unload();
                const TextureType type = (height == 1 ? TextureType::TEXTURE_1D : TextureType::TEXTURE_2D);

                // Try to create the texture
                if( !createTexture(type, info) )
                        return false;

                bind();

                if(m_textureType == GL_TEXTURE_1D)
                {
                        glTexImage1D(GL_TEXTURE_1D, 0, m_textureFormat,
                                        static_cast<int>(width), 0,
                                        m_textureFormat, GL_UNSIGNED_BYTE, data);
                } else {
                        glTexImage2D(GL_TEXTURE_2D, 0, m_textureFormat,
                                        static_cast<int>(width), static_cast<int>(height), 0,
                                        m_textureFormat, GL_UNSIGNED_BYTE, data);
                }

                if(info.generateMipMaps)
                        glGenerateMipmap(m_textureHandle);

                unbind();
                return true;
        }


        /**
         * @brief Texture::createTexture
         * Tries to create a texture object with the specified properties
         * @param type Type of texture to be created
         * @param info Properties of the texture that must be created
         * @return True on success, false otherwise
        */
        bool Texture::createTexture(const TextureType type, const TextureInfo& info)
        {
                // Try to convert API agnostic enums to OpenGL ones
                GLenum uWrapMode = GL_CLAMP_TO_EDGE;
                GLenum vWrapMode = GL_CLAMP_TO_EDGE;
                GLenum minFilterMode = GL_NEAREST;
                GLenum magFilterMode = GL_NEAREST;

                if( !translate(type, m_textureType) )
                {
                        LOG_ERROR("Texture::createTexure() failed: failed to convert TextureType into a GLenum value!");
                        return false;
                }

                if( !translate(info.uWrapMode, uWrapMode) || !translate(info.vWrapMode, vWrapMode) )
                {
                        LOG_ERROR("Texture::createTexure() failed: failed to convert TextureWrapMode into a GLenum value!");
                        return false;
                }

                if( !translate(info.minFilteringMode, minFilterMode) || !translate(info.magFilteringMode, magFilterMode) )
                {
                        LOG_ERROR("Texture::createTexure() failed: failed to convert TextureFilteringMode into a GLenum value!");
                        return false;
                }

                if( !translate(info.format, m_textureFormat) )
                {
                        LOG_ERROR("Texture::createTexure() failed: failed to convert TextureFormat enum into a GLenum value!");
                        return false;
                }

                m_textureHandle = INVALID_TEXTURE_HANDLE;

                // Create the texture object
                glGenTextures(1, &m_textureHandle);
                glBindTexture(m_textureType, m_textureHandle);

                // Set texture properties
                glTexParameteri(m_textureType, GL_TEXTURE_WRAP_S, uWrapMode);
                glTexParameteri(m_textureType, GL_TEXTURE_WRAP_T, vWrapMode);
                glTexParameteri(m_textureType, GL_TEXTURE_MIN_FILTER, minFilterMode);
                glTexParameteri(m_textureType, GL_TEXTURE_MAG_FILTER, magFilterMode);

                return (m_textureHandle != INVALID_TEXTURE_HANDLE);
        }


} // namespace oglfun 
