
#include "shader.hpp"
#include <fstream>

namespace oglfun {


        /**
         * @brief Shader::Shader
         * Creates an invalid (uninitialized) shader instance
        */
        Shader::Shader() : m_programHandle(INVALID_PROGRAM_HANDLE)
        {
                // Nothing to do here...
        }


        /**
         * @brief Shader::Shader
         * Creates a shader instance by loading the specified shaders
         * @param vrtxShader Path to the file that contains the vertex shader source code to be loaded
         * @param fragShader Path to the file that contains the fragment shader source code to be loaded
        */
        Shader::Shader(const std::filesystem::path& vrtxShader, const std::filesystem::path& fragShader)
        {
                load(vrtxShader, fragShader);
        }


        /**
         * @brief Shader::Shader
         * Creates a shader instance by compiling the given source code
         * @param vrtxShaderSrcCode Source code to be compiled and used for the vertex shader
         * @param fragShaderSrcCode Source code to be compiled and used for the fragment shader
        */
        Shader::Shader(const std::string& vrtxShaderSrcCode, const std::string& fragShaderSrcCode)
        {
                load(vrtxShaderSrcCode, fragShaderSrcCode);
        }


        /**
         * @brief Shader::Shader
         * Move constructor
        */
        Shader::Shader(Shader&& other) noexcept
                : m_programHandle(INVALID_PROGRAM_HANDLE)
        {
                *this = std::move(other);
        }


        /**
         * @brief Shader::operator =
         * Move assignment operator.
         * Moves the ownerwhip of the shader program stored by @p other to this instance.
         * If this instance has already loaded a shader program, then it gets unloaded first.
        */
        Shader& Shader::operator =(Shader&& other) noexcept
        {
                if(this == &other)
                        return *this;

                this->unload();

                this->m_programHandle = other.m_programHandle;
                this->m_uniformsMap = std::move(other.m_uniformsMap);

                other.m_programHandle = INVALID_PROGRAM_HANDLE;
                return *this;
        }


        /**
         * @bried Shader::~Shader
         * Unloads the shader, if not done yet
        */
        Shader::~Shader()
        {
                unload();
        }


        /**
         * @brief Shader::load
         * Tries to create a shader program by loading and compiling the specified shaders
         * @param vrtxShader Path to the file that contains the vertex shader source code to be loaded
         * @param fragShader Path to the file that contains the fragment shader source code to be loaded
         * @return True on success, false otherwise
         * @note If a shader program is already loaded by the instance, then it gets unloaded first
        */
        bool Shader::load(const std::filesystem::path& vrtxShader, const std::filesystem::path& fragShader)
        {
                unload();

                // Load shaders source from files
                std::string vrtxShaderSrcCode = loadFileContent(vrtxShader);
                std::string fragShaderSrcCode = loadFileContent(fragShader);

                // Try to load the shaders
                return load(vrtxShaderSrcCode, fragShaderSrcCode);
        }


        /**
         * @brief Shader::load
         * Tries to create a shader program by compiling the specified shaders
         * @param vrtxShaderSrcCode Source code to be compiled and used for the vertex shader
         * @param fragShaderSrcCode Source code to be compiled and used for the fragment shader
         * @return True on success, false otherwise
        */
        bool Shader::load(const std::string& vrtxShaderSrcCode, const std::string& fragShaderSrcCode)
        {
                unload();

                // Try to compile the vertex shader
                int32_t vrtxShaderModule = createShaderModule(vrtxShaderSrcCode, GL_VERTEX_SHADER);
                if(vrtxShaderModule == INVALID_MODULE_HANDLE)
                {
                        // Leave instance in the uninitialized state
                        return false;
                }

                // Try to compile the fragment shader
                int32_t fragShaderModule = createShaderModule(fragShaderSrcCode, GL_FRAGMENT_SHADER);
                if(fragShaderModule == INVALID_MODULE_HANDLE)
                {
                        // Leave instance in the uninitialized state
                        glDeleteShader(vrtxShaderModule);
                        return false;
                }

                m_programHandle = createShaderProgram(vrtxShaderModule, fragShaderModule);

                // Delete shader modules (they're not necessary anymore)
                glDeleteShader(vrtxShaderModule);
                glDeleteShader(fragShaderModule);

                return (m_programHandle != INVALID_PROGRAM_HANDLE);
        }


        /**
         * @brief Shader::unload
         * Deletes the currently loaded shader program, if any
        */
        void Shader::unload()
        {
                if( !isValid() )
                        return;

                glDeleteProgram(m_programHandle);
                m_programHandle = INVALID_PROGRAM_HANDLE;
                m_uniformsMap.clear();
        }


        /**
         * @brief Shader::bind
         * Sets this shader as the current one.
         * Next draw calls will use such shader, until Shdader::unbind is not called
        */
        void Shader::bind()
        {
                if( !isValid() )
                {
                        LOG_ERROR("Shader::bind() failed: shader instance is not valid!");
                        unbind();
                        return;
                }

                glUseProgram(m_programHandle);
        }


        /**
         * @brief Shader::setUniform
         * Sets uniform @name to @p value.
         * @return True on success, false otherwise
         * @warning The shader must be bound before calling any of these methods!
         * @{
         */

        /**
         * @brief DEFINE_METHOD_SHADER_SET_UNIFORM
         * Utility macro to avoid repetitions during methods definitions...
         */
        #define DEFINE_METHOD_SHADER_SET_UNIFORM(valueType, openGlFunc, ...)                    \
                bool Shader::setUniform(const std::string& name, const valueType& value)        \
                {                                                                               \
                        auto uniformHandle = m_uniformsMap.find(name);                          \
                        if(uniformHandle == m_uniformsMap.end())                                \
                                return false;                                                   \
                                                                                                \
                        openGlFunc(uniformHandle->second, ##__VA_ARGS__);                       \
                        return true;                                                            \
                }

        DEFINE_METHOD_SHADER_SET_UNIFORM(glm::vec2, glUniform2f, value.x, value.y)
        DEFINE_METHOD_SHADER_SET_UNIFORM(glm::vec3, glUniform3f, value.x, value.y, value.z)
        DEFINE_METHOD_SHADER_SET_UNIFORM(glm::vec4, glUniform4f, value.x, value.y, value.z, value.w)

        DEFINE_METHOD_SHADER_SET_UNIFORM(glm::mat2, glUniformMatrix2fv, 1, GL_FALSE, glm::value_ptr(value))
        DEFINE_METHOD_SHADER_SET_UNIFORM(glm::mat3, glUniformMatrix3fv, 1, GL_FALSE, glm::value_ptr(value))
        DEFINE_METHOD_SHADER_SET_UNIFORM(glm::mat4, glUniformMatrix4fv, 1, GL_FALSE, glm::value_ptr(value))

        #undef DEFINE_METHOD_SHADER_SET_UNIFORM
        /// @} End of doxygen group for Shader::setUniform methods


        /**
         * @brief Shader::loadFileContent
         * @return A string with all the content of the file at the specified @p path;
         * an empty string if any error occurs
        */
        std::string Shader::loadFileContent(const std::filesystem::path& path) const
        {
                if(path.empty())
                {
                        LOG_ERROR("Shader::loadFileContent() failed: given file path is empty!");
                        return "";
                }

                std::ifstream stream(path.string());
                if( !stream.is_open() )
                {
                        LOG_ERROR("Shader::loadFileContent() failed: cannot open file \"%s\"", path.string().c_str());
                        return "";
                }

                std::string fileContent;
                std::string currLine;

                while( std::getline(stream, currLine) )
                {
                        fileContent.append(currLine);
                        fileContent += '\n';

                        currLine.clear();
                }

                return fileContent;
        }


        /**
         * @brief Shader::createShaderModule
         * @param shaderType Type of shader module to be compiled
         * @return Handle to a shader module built by compilng @p code,
         * INVALID_MODULE_HANDLE if any error occurs
        */
        GLuint Shader::createShaderModule(const std::string& code, const GLenum shaderType) const
        {
                if(code.empty())
                {
                        LOG_ERROR("Shader::createShaderModule() failed: no source code is given for %s!", shaderTypeToStr(shaderType));
                        return INVALID_MODULE_HANDLE;
                }

                GLuint shader = glCreateShader(shaderType);
                if(shader == 0)
                {
                        LOG_ERROR("Shader::createShaderModule() failed: glCreateShade() failed for %s!", shaderTypeToStr(shaderType));
                        return INVALID_MODULE_HANDLE;
                }

                GLint success = GL_FALSE;
                int codeLength = code.size();
                const char* srcCode = code.c_str();

                // Set shader source code and try to compile it
                glShaderSource(shader, 1, &srcCode, &codeLength);
                glCompileShader(shader);

                glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

                // If compilation failed
                if(success != GL_TRUE)
                {
                        GLint errorMsgLength = 0;
                        constexpr GLint MAX_ERROR_MSG_LENGTH = 512;
                        GLchar errorMsg[MAX_ERROR_MSG_LENGTH];

                        // Get error message
                        glGetShaderInfoLog(shader, MAX_ERROR_MSG_LENGTH, &errorMsgLength, errorMsg);
                        LOG_ERROR("Shader::createShaderModule() failed: %s compilation failed:\n%s", shaderTypeToStr(shaderType), errorMsg);

                        // Delete the shader
                        glDeleteShader(shader);
                        return INVALID_MODULE_HANDLE;
                }

                return shader;
        }


        /**
         * @ Shader::createShaderProgram
         * @return Handle to a shader program built using the modules @p vrtShaderModule
         * and @p fragShaderModule, INVALID_PROGRAM_HANDLE if any error occurs
        */
        GLuint Shader::createShaderProgram(const GLuint vrtxShaderModule, const GLuint fragShaderModule)
        {
                if(vrtxShaderModule == INVALID_MODULE_HANDLE || fragShaderModule == INVALID_MODULE_HANDLE)
                {
                        LOG_ERROR("Shader::createShaderProgram() failed: vertex and/or fragment shader module is invalid!");
                        return INVALID_PROGRAM_HANDLE;
                }

                GLuint program = glCreateProgram();
                if(program == 0)
                {
                        LOG_ERROR("Shader::createShaderProgram() failed: glCreateProgram() failed!");
                        return INVALID_PROGRAM_HANDLE;
                }

                GLint success = GL_FALSE;

                // Set shader modules and try to link them toghether
                glAttachShader(program, vrtxShaderModule);
                glAttachShader(program, fragShaderModule);
                glLinkProgram(program);

                glGetProgramiv(program, GL_LINK_STATUS, &success);

                // If linking failed
                if(success != GL_TRUE)
                {
                        GLint errorMsgLength = 0;
                        constexpr GLint MAX_ERROR_MSG_LENGTH = 512;
                        GLchar errorMsg[MAX_ERROR_MSG_LENGTH];

                        // Get error message
                        glGetProgramInfoLog(program, MAX_ERROR_MSG_LENGTH, &errorMsgLength, errorMsg);
                        LOG_ERROR("Shader::createShaderProgram() failed: linking of shader program failed:\n%s", errorMsg);

                        // Delete the program
                        glDeleteProgram(program);
                        return INVALID_PROGRAM_HANDLE;

                }

                // Load all uniforms declared in the shader
                GLint uniformsCount = 0;
                glGetProgramiv(program, GL_ACTIVE_UNIFORMS, &uniformsCount);

                for(GLuint i = 0; i < uniformsCount; ++i)
                {
                        GLenum uniformType;
                        GLsizei uniformSize = 0;

                        GLint nameLength = 0;
                        constexpr GLsizei MAX_NAME_LENGTH = 128;
                        std::string uniformName(MAX_NAME_LENGTH, '\0');

                        glGetActiveUniform(program, i, MAX_NAME_LENGTH, &nameLength, &uniformSize, &uniformType, uniformName.data());

                        uniformName.resize(nameLength);
                        m_uniformsMap.insert( { uniformName, i } );
                }

                return program;
        }


        /**
         * @brief Shader::shaderTypeToStr
         * @return A human readable name for the given @p shaderType
        */
        const char* Shader::shaderTypeToStr(const GLenum shaderType)
        {
                switch(shaderType)
                {
                        case GL_COMPUTE_SHADER:                 return "COMPUTE SHADER";                        break;
                        case GL_VERTEX_SHADER:                  return "VERTEX SHADER";                         break;
                        case GL_TESS_CONTROL_SHADER:            return "TESSELLATION CONTROL SHADER";           break;
                        case GL_TESS_EVALUATION_SHADER:         return "TESSELLATION EVALUATION SHADER";        break;
                        case GL_GEOMETRY_SHADER:                return "GEOMETRY SHADER";                       break;
                        case GL_FRAGMENT_SHADER:                return "FRAGMENT SHADER";                       break;

                        default:
                                // Unknown shader type...
                                break;
                }

                return "UNKNOWN SHADER TYPE";
        }


} // namespace oglfun
