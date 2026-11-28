
#ifndef OGLFUN_DEMO_LAYER_H
#define OGLFUN_DEMO_LAYER_H

#include "core/logging.hpp"
#include "core/layers/iLayer.hpp"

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
                Application*    m_app = nullptr;;
                const int       m_layerNum = 0;
                static int      LAYER_NUM_COUNTER;
        };


} // namespace oglfun

#endif // OGLFUN_DEMO_LAYER_H
