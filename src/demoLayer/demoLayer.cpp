
#include "demoLayer.hpp"
#include "core/application.hpp"

namespace oglfun {

        const std::filesystem::path DemoLayer::VRTX_SHADER_FILE_PATH = std::filesystem::path("../resources/shaders/demoVrtxShader.vert");
        const std::filesystem::path DemoLayer::FRAG_SHADER_FILE_PATH = std::filesystem::path("../resources/shaders/demoFragShader.frag");


        DemoLayer::DemoLayer()
                : m_app(nullptr)
                , m_vao(0)
                , m_vbo(0)
                , m_ibo(0)
        {
                // Nothing to do here...
        }


        void DemoLayer::onAttach(Application& app)
        {
                LOG_WARN("OpenGL demo layer attached!");
                m_app = &app;

                // Skip initialization of graphic resources if they are already initialized
                if(areGfxResourcesInit())
                        return;

                static const float QUAD_VERTICES[] = {
                //       X        Y      R       G       B
                        -0.5f,  0.5f,   1.0f,   0.0f,   0.0f,
                         0.5f,  0.5f,   0.0f,   1.0f,   0.0f,
                         0.5f, -0.5f,   0.0f,   0.0f,   1.0f,
                        -0.5f, -0.5f,   0.0f,   0.0f,   0.0f
                };

                static const uint16_t QUAD_INDICES[] = {
                        0, 1, 2,
                        2, 3, 0
                };

                // Try to load the shader
                if( !m_mainShader.load(VRTX_SHADER_FILE_PATH, FRAG_SHADER_FILE_PATH) )
                {
                        app.detachLayer();
                        return;
                }

                m_mainShader.bind();

                // Create a vertex array
                glGenVertexArrays(1, &m_vao);
                glBindVertexArray(m_vao);

                // Create a vertex buffer to store the rectangle vertices
                glGenBuffers(1, &m_vbo);
                glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
                glBufferData(GL_ARRAY_BUFFER, sizeof(QUAD_VERTICES), QUAD_VERTICES, GL_STATIC_DRAW);

                // Define vertex attributes format
                glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*) 0);
                glEnableVertexAttribArray(0);

                glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*) (2 * sizeof(float)));
                glEnableVertexAttribArray(1);

                // Create an index buffer to store the rectangle indices
                glGenBuffers(1, &m_ibo);
                glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ibo);
                glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(QUAD_INDICES), QUAD_INDICES, GL_STATIC_DRAW);

                // Define clear color
                glClearColor(0.75f, 0.35f, 0.0f, 1.0f);
        }


        void DemoLayer::onDetach(Application& app)
        {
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

                LOG_WARN("OpenGL demo layer detached!");
        }


        void DemoLayer::update()
        {
                // TODO: Add implementation...
        }


        void DemoLayer::render()
        {
                if( !areGfxResourcesInit() )
                        return;

                glClear(GL_COLOR_BUFFER_BIT);
                glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, 0);
        }


        void DemoLayer::onKeyEvent(GLFWwindow* wnd, int key, int scanCode, int actions, int mods)
        {
                LOG_INFO("OpenGL demo layer received a KEY event (key: %d, scanCode: %d, actions: %d, mods: %d)", key, scanCode, actions, mods);
        }


        void DemoLayer::onMouseButtonEvent(GLFWwindow* wnd, int btn, int actions, int mods)
        {
                LOG_INFO("OpenGL demo layer received a MOUSE_BUTTON event (btn: %d, actions: %d, mods: %d)", btn, actions, mods);
        }


        void DemoLayer::onWindowResized(GLFWwindow* wnd, int newWidth, int newHeight)
        {
                LOG_INFO("OpenGL demo layer received a window resize event (width: %d height: %d(", newWidth, newHeight);
        }


        /**
         * @brief DemoLayer::areGfxResourcesInit
         * @return True if all the graphics resources necessary for the demo are
         * correcly initialized, false otherwise
        */
        bool DemoLayer::areGfxResourcesInit() const
        {
                return ( m_mainShader.isValid()
                        && m_vao != 0 && m_vbo != 0 && m_ibo != 0 );
        }

} // namespace oglfun
