
#ifndef OGLFUN_DEMO_LAYER3D_H
#define OGLFUN_DEMO_LAYER3D_H

#include "logging.hpp"
#include "layers/iLayer.hpp"
#include "graphics/shader.hpp"
#include "graphics/texture.hpp"
#include "glm/vec3.hpp"
#include "glm/mat4x4.hpp"
#include "glm/gtc/matrix_transform.hpp"

namespace oglfun {


        /**
         * @class DemoLayer3D
         * A demo layer which implements a 3D spinning cube
        */
        class DemoLayer3D : public ILayer
        {
        public:
                explicit        DemoLayer3D();
                virtual         ~DemoLayer3D() = default;

                virtual void    onAttach(Application& app) override;
                virtual void    onDetach(Application& app) override;

                virtual void    update() override;
                virtual void    render() override;

                virtual void    onKeyEvent(GLFWwindow* wnd, int key, int scanCode, int actions, int mods) override;
                virtual void    onMouseButtonEvent(GLFWwindow* wnd, int btn, int actions, int mods) override;
                virtual void    onWindowResized(GLFWwindow* wnd, int newWidth, int newHeight) override;

        private:
                bool            areGfxResourcesInit() const;


                Application*    m_app = nullptr;

                GLuint          m_vao = 0;                      ///< Vertex array used for the demo
                GLuint          m_vbo = 0;                      ///< Vertex buffer used for the demo
                Shader          m_mainShader;                   ///< Shader program used for the demo
                Texture         m_demoTexture;                  ///< Texture to be applied to the demo model

                bool            m_rotateModel = false;          ///< Indicates if the model used for the demo should rotate or not
                GLenum          m_polygonMode = GL_FILL;        ///< Polygon mode used to render the demo model
                float           m_wndAspectRatio = 1.0f;        ///< Aspect ratio of the application's main window
                const glm::vec3 m_rotationAxis;                 ///< Axis around which the demo model should rotate


                static const std::filesystem::path VRTX_SHADER_FILE_PATH;
                static const std::filesystem::path FRAG_SHADER_FILE_PATH;
                static const std::filesystem::path DEMO_TEXTURE_FILE_PATH;
        };


} // namespace oglfun

#endif // OGLFUN_DEMO_LAYER3D_H
