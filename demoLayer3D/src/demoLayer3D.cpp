
#include "demoLayer3D.hpp"
#include "application.hpp"

namespace oglfun {

        #define RESOURCES_FOLDER "../../demoLayer3D/resources"

        const std::filesystem::path DemoLayer3D::VRTX_SHADER_FILE_PATH    = std::filesystem::path(RESOURCES_FOLDER "/shaders/demoVrtxShader.vert");
        const std::filesystem::path DemoLayer3D::FRAG_SHADER_FILE_PATH    = std::filesystem::path(RESOURCES_FOLDER "/shaders/demoFragShader.frag");
        const std::filesystem::path DemoLayer3D::DEMO_TEXTURE_FILE_PATH   = std::filesystem::path(RESOURCES_FOLDER "/images/crate-texture.jpg");


        DemoLayer3D::DemoLayer3D()
                : m_app(nullptr)
                , m_vao(0)
                , m_vbo(0)
                , m_rotateModel(false)
                , m_polygonMode(GL_FILL)
                , m_wndAspectRatio(1.0f)
                , m_rotationAxis( glm::vec3(1.0f, 1.0f, 0.0f) )
        {
                // Nothing to do here...
        }


        void DemoLayer3D::onAttach(Application& app)
        {
                LOG_INFO("DemoLayer3D attached!");
                LOG_INFO("Controls:");
                LOG_INFO("    - \"R\" to enable/disable rotation");
                LOG_INFO("    - \"W\" to enable/disable wireframe mode");

                m_app = &app;

                // Skip initialization of graphic resources if they are already initialized
                if(areGfxResourcesInit())
                        return;

                static const float CUBE_VERTICES[] = {
                //        X      Y      Z        U      V
                        -0.5f, -0.5f, -0.5f,    0.0f, 0.0f,
                        0.5f, -0.5f, -0.5f,     1.0f, 0.0f,
                        0.5f, 0.5f, -0.5f,      1.0f, 1.0f,
                        0.5f, 0.5f, -0.5f,      1.0f, 1.0f,
                        -0.5f, 0.5f, -0.5f,     0.0f, 1.0f,
                        -0.5f, -0.5f, -0.5f,    0.0f, 0.0f,
                        -0.5f, -0.5f, 0.5f,     0.0f, 0.0f,
                        0.5f, -0.5f, 0.5f,      1.0f, 0.0f,
                        0.5f, 0.5f, 0.5f,       1.0f, 1.0f,
                        0.5f, 0.5f, 0.5f,       1.0f, 1.0f,
                        -0.5f, 0.5f, 0.5f,      0.0f, 1.0f,
                        -0.5f, -0.5f, 0.5f,     0.0f, 0.0f,
                        -0.5f, 0.5f, 0.5f,      1.0f, 0.0f,
                        -0.5f, 0.5f, -0.5f,     1.0f, 1.0f,
                        -0.5f, -0.5f, -0.5f,    0.0f, 1.0f,
                        -0.5f, -0.5f, -0.5f,    0.0f, 1.0f,
                        -0.5f, -0.5f, 0.5f,     0.0f, 0.0f,
                        -0.5f, 0.5f, 0.5f,      1.0f, 0.0f,
                        0.5f, 0.5f, 0.5f,       1.0f, 0.0f,
                        0.5f, 0.5f, -0.5f,      1.0f, 1.0f,
                        0.5f, -0.5f, -0.5f,     0.0f, 1.0f,
                        0.5f, -0.5f, -0.5f,     0.0f, 1.0f,
                        0.5f, -0.5f, 0.5f,      0.0f, 0.0f,
                        0.5f, 0.5f, 0.5f,       1.0f, 0.0f,
                        -0.5f, -0.5f, -0.5f,    0.0f, 1.0f,
                        0.5f, -0.5f, -0.5f,     1.0f, 1.0f,
                        0.5f, -0.5f, 0.5f,      1.0f, 0.0f,
                        0.5f, -0.5f, 0.5f,      1.0f, 0.0f,
                        -0.5f, -0.5f, 0.5f,     0.0f, 0.0f,
                        -0.5f, -0.5f, -0.5f,    0.0f, 1.0f,
                        -0.5f, 0.5f, -0.5f,     0.0f, 1.0f,
                        0.5f, 0.5f, -0.5f,      1.0f, 1.0f,
                        0.5f, 0.5f, 0.5f,       1.0f, 0.0f,
                        0.5f, 0.5f, 0.5f,       1.0f, 0.0f,
                        -0.5f, 0.5f, 0.5f,      0.0f, 0.0f,
                        -0.5f, 0.5f, -0.5f,     0.0f, 1.0f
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
                glBufferData(GL_ARRAY_BUFFER, sizeof(CUBE_VERTICES), CUBE_VERTICES, GL_STATIC_DRAW);

                // Define vertex attributes format (position attribute)
                glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*) 0);
                glEnableVertexAttribArray(0);

                // UV vertex attribute
                glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*) (3 * sizeof(float)));
                glEnableVertexAttribArray(1);

                // Set winding order, enable depth test and face culling
                glFrontFace(GL_CW);
                glCullFace(GL_BACK);

                //glEnable(GL_CULL_FACE);
                glEnable(GL_DEPTH_TEST);

                // Define clear values for color and depth buffer
                glClearColor(0.75f, 0.35f, 0.0f, 1.0f);
                glClearDepth(1.0f);

                // Reset model rotation and polygon mode settings
                m_rotateModel = false;
                m_polygonMode = GL_FILL;

                // Compute main window's aspect ratio
                int wndWidth, wndHeight;
                glfwGetWindowSize( app.getMainWindow(), &wndWidth, &wndHeight );
                m_wndAspectRatio = wndWidth / wndHeight;
        }


        void DemoLayer3D::onDetach(Application& app)
        {
                m_demoTexture.unload();
                m_mainShader.unload();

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

                LOG_INFO("DemoLayer3D detached!");
        }


        void DemoLayer3D::update()
        {
                // TODO: Add implementation...
        }


        void DemoLayer3D::render()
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
                        viewMat = glm::translate(viewMat, glm::vec3(0.0f, 0.0f, -4.0f));

                        glm::mat4 projMat(1.0f);
                        projMat = glm::perspective( glm::radians(45.0f), m_wndAspectRatio, 0.1f, 100.0f );

                        transformMat = projMat * viewMat * modelMat;
                }

                m_mainShader.setUniform("u_transformMat", transformMat);

                glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
                glDrawArrays(GL_TRIANGLES, 0, 36);
        }


        void DemoLayer3D::onKeyEvent(GLFWwindow* wnd, int key, int scanCode, int actions, int mods)
        {
                LOG_INFO("DemoLayer3D received a KEY event (key: %d, scanCode: %d, actions: %d, mods: %d)", key, scanCode, actions, mods);

                if(actions == GLFW_PRESS)
                {
                        switch(key)
                        {
                                case GLFW_KEY_R:
                                        // Toggle model rotation upon R key press
                                        m_rotateModel = !(m_rotateModel);
                                        break;

                                case GLFW_KEY_W:
                                        // Toggle wireframe mode upon W key press
                                        m_polygonMode = (m_polygonMode == GL_LINE ? GL_FILL : GL_LINE);
                                        glPolygonMode(GL_FRONT_AND_BACK, m_polygonMode);
                                        break;

                                default:
                                        // Ignore key press...
                                        break;
                        }
                }
        }


        void DemoLayer3D::onMouseButtonEvent(GLFWwindow* wnd, int btn, int actions, int mods)
        {
                LOG_INFO("DemoLayer3D received a MOUSE_BUTTON event (btn: %d, actions: %d, mods: %d)", btn, actions, mods);
        }


        void DemoLayer3D::onWindowResized(GLFWwindow* wnd, int newWidth, int newHeight)
        {
                LOG_INFO("DemoLayer3D received a window resize event (width: %d height: %d)", newWidth, newHeight);

                // Recompute window's aspect ratio
                m_wndAspectRatio = newWidth / newHeight;
        }


        /**
         * @brief DemoLayer3D::areGfxResourcesInit
         * @return True if all the graphics resources necessary for the demo are
         * correcly initialized, false otherwise
        */
        bool DemoLayer3D::areGfxResourcesInit() const
        {
                return ( m_demoTexture.isValid()
                        && m_mainShader.isValid()
                        && m_vao != 0 && m_vbo != 0 );
        }

} // namespace oglfun
