
#ifndef OGLFUN_SHADER_H
#define OGLFUN_SHADER_H

#include <cstdint>
#include <string>
#include <filesystem>
#include <unordered_map>

#include "core/logging.hpp"
#include "glad/glad.h"

#include "glm/vec3.hpp"
#include "glm/mat4x4.hpp"
#include "glm/mat4x4.hpp"
#include "glm/gtc/type_ptr.hpp"

namespace oglfun {


        /**
         * @class Shader
         * Models an OpenGL shader program
        */
        class Shader {
        public:
                static constexpr GLuint INVALID_PROGRAM_HANDLE = 0;   ///< Value used to signal that a shader program handle is invalid
                static constexpr GLuint INVALID_MODULE_HANDLE = 0;    ///< Value used to signal that a shader module handle is invalid

                explicit                Shader();
                explicit                Shader(const std::filesystem::path& vrtxShader, const std::filesystem::path& fragShader);
                explicit                Shader(const std::string& vrtxShaderSrcCode, const std::string& fragShaderSrcCode);

                explicit                Shader(Shader&& other) noexcept;
                Shader&                 operator =(Shader&& other) noexcept;

                // Disable copies
                explicit                Shader(const Shader& other) = delete;
                Shader&                 operator =(const Shader& other) = delete;

                                        ~Shader();

                bool                    load(const std::filesystem::path& vrtxShader, const std::filesystem::path& fragShader);
                bool                    load(const std::string& vrtxShaderSrcCode, const std::string& fragShaderSrcCode);
                void                    unload();

                inline bool             isValid() const                 { return (m_programHandle != INVALID_PROGRAM_HANDLE); }

                void                    bind();
                inline static void      unbind()                        { glUseProgram(INVALID_PROGRAM_HANDLE); }

                bool                    setUniform(const std::string& name, const glm::vec2& value);
                bool                    setUniform(const std::string& name, const glm::vec3& value);
                bool                    setUniform(const std::string& name, const glm::vec4& value);

                bool                    setUniform(const std::string& name, const glm::mat2x2& value);
                bool                    setUniform(const std::string& name, const glm::mat3x3& value);
                bool                    setUniform(const std::string& name, const glm::mat4x4& value);

        private:
                std::string             loadFileContent(const std::filesystem::path& path) const;
                GLuint                  createShaderModule(const std::string& code, const GLenum shaderType) const;
                GLuint                  createShaderProgram(const GLuint vrtxShaderModule, const GLuint fragShaderModule);

                static const char*      shaderTypeToStr(const GLenum shaderType);


                GLuint                                          m_programHandle = INVALID_PROGRAM_HANDLE;       ///< Handle to the compiled and linked shader program
                std::unordered_map< std::string, GLuint>        m_uniformsMap;                                  ///< Associates names of uniform variables to handles
        };


} // namespace oglfun

#endif // OGLFUN_SHADER_H
