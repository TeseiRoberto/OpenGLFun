
#include "demoLayer2D.hpp"
#include "application.hpp"

namespace oglfun {

        #define RESOURCES_FOLDER "../../demoLayer2D/resources"

        const std::filesystem::path DemoLayer2D::VRTX_SHADER_FILE_PATH    = std::filesystem::path(RESOURCES_FOLDER "/shaders/demoVrtxShader.vert");
        const std::filesystem::path DemoLayer2D::FRAG_SHADER_FILE_PATH    = std::filesystem::path(RESOURCES_FOLDER "/shaders/demoFragShader.frag");
        const std::filesystem::path DemoLayer2D::DEMO_TEXTURE_FILE_PATH   = std::filesystem::path(RESOURCES_FOLDER "/images/crate-texture.jpg");


        DemoLayer2D::DemoLayer2D()
                : m_app(nullptr)
                , m_vao(0)
                , m_vbo(0)
                , m_ibo(0)
                , m_rotateModel(false)
                , m_wndAspectRatio(1.0f)
                , m_rotationAxis( glm::vec3(0.0f, 1.0f, 0.0f) )
        {
                // Nothing to do here...
        }


        void DemoLayer2D::onAttach(Application& app)
        {
                LOG_INFO("DemoLayer2D attached!");
                LOG_INFO("Press \"R\" to enable/disable rotation");
                m_app = &app;

                // Skip initialization of graphic resources if they are already initialized
                if(areGfxResourcesInit())
                        return;

                static const float QUAD_VERTICES[] = {
                //        X      Y       U       V
                        -0.5f,  0.5f,   0.0f,   1.0f,
                         0.5f,  0.5f,   1.0f,   1.0f,
                         0.5f, -0.5f,   1.0f,   0.0f,
                        -0.5f, -0.5f,   0.0f,   0.0f
                };

                static const uint16_t QUAD_INDICES[] = {
                        0, 1, 2,
                        2, 3, 0
                };

                TextureInfo textureInfo {};
                textureInfo.format = TextureFormat::R32_G32_B32;

                // Try to load the texture
                if( !m_demoTexture.load(DEMO_TEXTURE_FILE_PATH, textureInfo) )
                {
                        app.detachLayer();
                        return;
                }

                // Try to load the shader
                if( !m_mainShader.load(VRTX_SHADER_FILE_PATH, FRAG_SHADER_FILE_PATH) )
                {
                        app.detachLayer();
                        return;
                }

                // Bind texture and shader
                glActiveTexture(GL_TEXTURE0);
                m_demoTexture.bind();

                m_mainShader.bind();

                // Create a vertex array
                glGenVertexArrays(1, &m_vao);
                glBindVertexArray(m_vao);

                // Create a vertex buffer to store the rectangle vertices
                glGenBuffers(1, &m_vbo);
                glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
                glBufferData(GL_ARRAY_BUFFER, sizeof(QUAD_VERTICES), QUAD_VERTICES, GL_STATIC_DRAW);

                // Define vertex attributes format (position attribute)
                glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*) 0);
                glEnableVertexAttribArray(0);

                // UV vertex attribute
                glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*) (2 * sizeof(float)));
                glEnableVertexAttribArray(1);

                // Create an index buffer to store the rectangle indices
                glGenBuffers(1, &m_ibo);
                glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ibo);
                glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(QUAD_INDICES), QUAD_INDICES, GL_STATIC_DRAW);

                // Define clear color
                glClearColor(0.75f, 0.35f, 0.0f, 1.0f);

                // Reset model rotation setting
                m_rotateModel = false;

                // Compute main window's aspect ratio
                int wndWidth, wndHeight;
                glfwGetWindowSize( app.getMainWindow(), &wndWidth, &wndHeight );
                m_wndAspectRatio = wndWidth / wndHeight;
        }


        void DemoLayer2D::onDetach(Application& app)
        {
                m_demoTexture.unload();
                m_mainShader.unload();

                // Destroy the index buffer
                if(m_ibo != 0)
                {
                        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
                        glDeleteBuffers(1, &m_ibo);
                        m_ibo = 0;
                }

                // Destroy the vertex buffer
                if(m_vbo != 0)
                {
                        glBindBuffer(GL_ARRAY_BUFFER, 0);
                        glDeleteBuffers(1, &m_vbo);
                        m_vbo = 0;
                }

                // Destroy the vertex array
                if(m_vao != 0)
                {
                        glBindVertexArray(0);
                        glDeleteVertexArrays(1, &m_vao);
                        m_vao = 0;
                }

                LOG_INFO("DemoLayer2D detached!");
        }


        void DemoLayer2D::update()
        {
                // TODO: Add implementation...
        }


        void DemoLayer2D::render()
        {
                if( !areGfxResourcesInit() )
                        return;

                glm::mat4 transformMat(1.0f);

                // Update transform matrix, if necessary
                if(m_rotateModel)
                {
                        glm::mat4 modelMat(1.0f);
                        modelMat = glm::rotate(modelMat, glm::radians(50.0f) * (float) glfwGetTime(), m_rotationAxis);

                        glm::mat4 viewMat(1.0f);
                        viewMat = glm::translate(viewMat, glm::vec3(0.0f, 0.0f, -3.0f));

                        glm::mat4 projMat(1.0f);
                        projMat = glm::perspective( glm::radians(45.0f), m_wndAspectRatio, 0.1f, 100.0f );

                        transformMat = projMat * viewMat * modelMat;
                }

                m_mainShader.setUniform("u_transformMat", transformMat);

                glClear(GL_COLOR_BUFFER_BIT);
                glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, 0);
        }


        void DemoLayer2D::onKeyEvent(GLFWwindow* wnd, int key, int scanCode, int actions, int mods)
        {
                LOG_INFO("OpenGL demo layer received a KEY event (key: %d, scanCode: %d, actions: %d, mods: %d)", key, scanCode, actions, mods);

                // Toggle model rotation upon R key press
                if(key == GLFW_KEY_R && actions == GLFW_PRESS)
                        m_rotateModel = !(m_rotateModel);
        }


        void DemoLayer2D::onMouseButtonEvent(GLFWwindow* wnd, int btn, int actions, int mods)
        {
                LOG_INFO("OpenGL demo layer received a MOUSE_BUTTON event (btn: %d, actions: %d, mods: %d)", btn, actions, mods);
        }


        void DemoLayer2D::onWindowResized(GLFWwindow* wnd, int newWidth, int newHeight)
        {
                LOG_INFO("OpenGL demo layer received a window resize event (width: %d height: %d)", newWidth, newHeight);

                // Recompute window's aspect ratio
                m_wndAspectRatio = newWidth / newHeight;
        }


        /**
         * @brief DemoLayer2D::areGfxResourcesInit
         * @return True if all the graphics resources necessary for the demo are
         * correcly initialized, false otherwise
        */
        bool DemoLayer2D::areGfxResourcesInit() const
        {
                return ( m_demoTexture.isValid()
                        && m_mainShader.isValid()
                        && m_vao != 0 && m_vbo != 0 && m_ibo != 0 );
        }

} // namespace oglfun
