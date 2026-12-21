
#ifndef OGLFUN_DEMO_LAYER_H
#define OGLFUN_DEMO_LAYER_H

#include "core/logging.hpp"
#include "core/layers/iLayer.hpp"
#include "core/graphics/shader.hpp"
#include "core/graphics/texture.hpp"


namespace oglfun {


        /**
         * @class DemoLayer
         * A dummy layer used to test application layers management
        */
        class DemoLayer : public ILayer
        {
        public:
                explicit        DemoLayer();
                virtual         ~DemoLayer() = default;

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

                GLuint          m_vao = 0;              ///< Vertex array used for the demo
                GLuint          m_vbo = 0;              ///< Vertex buffer used for the demo
                GLuint          m_ibo = 0;              ///< Index buffer used for the demo
                Shader          m_mainShader;           ///< Shader program used for the demo
                Texture         m_demoTexture;          ///< Texture to be applied to the demo rect

                static const std::filesystem::path VRTX_SHADER_FILE_PATH;
                static const std::filesystem::path FRAG_SHADER_FILE_PATH;
                static const std::filesystem::path DEMO_TEXTURE_FILE_PATH;
        };


} // namespace oglfun

#endif // OGLFUN_DEMO_LAYER_H
