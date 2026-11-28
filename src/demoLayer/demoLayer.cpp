
#include "demoLayer.hpp"
#include "core/application.hpp"

namespace oglfun {


        int DemoLayer::LAYER_NUM_COUNTER = 0;

        DemoLayer::DemoLayer()
                : m_app(nullptr),
                m_layerNum(++LAYER_NUM_COUNTER)
        {
                // Nothing to do here...
        }


        void DemoLayer::onAttach(Application& app)
        {
                LOG_WARN("Layer %d attached!", m_layerNum);
                m_app = &app;
        }


        void DemoLayer::onDetach(Application& app)
        {
                LOG_WARN("Layer %d detached!", m_layerNum);
        }


        void DemoLayer::update()
        {
                // TODO: Add implementation...
        }


        void DemoLayer::render()
        {
                // TODO: Add implementation...
        }


        void DemoLayer::onKeyEvent(GLFWwindow* wnd, int key, int scanCode, int actions, int mods)
        {
                LOG_INFO("Layer %d received a KEY event (key: %d, scanCode: %d, actions: %d, mods: %d)", m_layerNum, key, scanCode, actions, mods);
                
                if(actions != GLFW_PRESS)
                        return;
                
                switch(key)
                {
                        case GLFW_KEY_D:
                        {
                                // Detach the current layer
                                LOG_WARN("Detach layer requested!");
                                auto* layer = m_app->detachLayer();
                                delete layer;
                        } break;

                        case GLFW_KEY_A:
                                // Attach a new layer
                                LOG_WARN("Attach layer requested!");
                                m_app->attachLayer( new DemoLayer() );
                                break;

                        default:
                                // Nothing to do...
                                break;
                }
        }


        void DemoLayer::onMouseButtonEvent(GLFWwindow* wnd, int btn, int actions, int mods)
        {
                LOG_INFO("Layer %d received a MOUSE_BUTTON event (btn: %d, actions: %d, mods: %d)", m_layerNum, btn, actions, mods);
        }


        void DemoLayer::onWindowResized(GLFWwindow* wnd, int newWidth, int newHeight)
        {
                LOG_INFO("Layer %d received a window resize event (width: %d height: %d(", m_layerNum, newWidth, newHeight);
        }


} // namespace oglfun
