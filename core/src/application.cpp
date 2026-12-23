
#include "application.hpp"
#include "logging.hpp"
#include "layers/iLayer.hpp"

#include <functional>

namespace oglfun {


        /**
         * @brief Application::Application
         * Dummy constructor, creates an uninitialized application instance
        */
        Application::Application()
                : m_currState(State::TERMINATED)
                , m_mainWnd(nullptr)
                , m_skipMainLoopIteration(false)
        {
                // Nothing to do here...
        }


        /**
         * @brief Application::~Application
         * Class destructor, terminates the app if not terminated yet
        */
        Application::~Application()
        {
                if(m_currState != State::TERMINATED)
                        terminate();
        }


        /**
         * @brief Application::init()
         * Tries to initialize the application instance
         * @param settings Settings to be used to intiialize the application instance
         * @return True on success, false otherwise
        */
        bool Application::init(const AppSettings& settings)
        {
                if(m_currState != State::TERMINATED)
                {
                        LOG_WARN("Application::init() called but application instance has already been initialized!");
                        return true;
                }

                // Try to initialize GLFW
                if( !glfwInit() )
                {
                        LOG_ERROR("Application::init() failed: GLFW initialization failed!");
                        return false;
                }

                glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
                glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 4);

                // Try to create the application's main window
                m_mainWnd = glfwCreateWindow( static_cast<int>(settings.wndWidth), static_cast<int>(settings.wndHeight), settings.appName.c_str(), NULL, NULL);
                if(m_mainWnd == NULL)
                {
                        LOG_ERROR("Application::init() failed: GLFW window creation failed!");
                        glfwTerminate();
                        return false;
                }

                // Associate the newly created window and this app instance (necessary to retrieve app instance in callback functions)
                glfwSetWindowUserPointer(m_mainWnd, (void*) this);

                // Set callbacks to handle window events
                glfwSetKeyCallback(m_mainWnd, Application::onKeyEvent);
                glfwSetMouseButtonCallback( m_mainWnd, &Application::onMouseButtonEvent);
                glfwSetFramebufferSizeCallback( m_mainWnd, &Application::onWindowResized);

                glfwMakeContextCurrent(m_mainWnd);

                // Try to initialize OpenGL using glad
                if( !gladLoadGL() )
                {
                        LOG_ERROR("Application::init() failed: OpenGL initialization failed!");

                        glfwDestroyWindow(m_mainWnd);
                        m_mainWnd = nullptr;

                        glfwTerminate();
                        return false;
                }

                m_currState = State::INITIALIZED;
                m_skipMainLoopIteration = false;

                return true;
        }


        /**
         * @brief Application::terminate()
         * Terminates the application
        */
        void Application::terminate()
        {
                if(m_currState != State::INITIALIZED && m_currState != State::RUNNING)
                {
                        LOG_WARN("Application::terminate() called but application instance is not initialized/running!");
                        return;
                }

                // TODO: Add implementation...

                // Detach all remaining layers
                while( !m_layers.empty() )
                        detachLayer();

                // Destroy the main window
                glfwDestroyWindow(m_mainWnd);
                m_mainWnd = nullptr;

                glfwTerminate();

                m_currState = State::TERMINATED;
        }


        /**
         * @brief Application::run()
         * Runs the application
        */
        void Application::run()
        {
                if(m_currState != State::INITIALIZED)
                {
                        LOG_WARN("Application::run() failed: application instance is not initialized!");
                        return;
                }

                m_currState = State::RUNNING;

                // Until the main window is open and there is a layer to be runned
                while( !glfwWindowShouldClose(m_mainWnd) && !m_layers.empty() )
                {
                        glfwPollEvents();
                        glfwSwapBuffers(m_mainWnd);

                        if( !m_layers.empty() )
                                m_layers.back()->update();

                        if(m_skipMainLoopIteration)
                        {
                                m_skipMainLoopIteration = false;
                                continue;
                        }

                        m_layers.back()->render();
                }

                m_currState = State::INITIALIZED;
        }


        /**
         * @brief Application::attachLayer
         * Attaches a new layer to the application and sets it as the current one
         * @param layer Layer to be attached and runned
         * @return True on success, false otherwise
         * @note This method calls the "ILayer::onAttach()" method after the layer gets inserted
         * into the stack of attached layers
         * @warning The given layer must remain valid until it gets detached from the application;
         * only after being detached, the layer can be safely deallocated
        */
        bool Application::attachLayer(ILayer* layer)
        {
                if(layer == nullptr)
                {
                        LOG_ERROR("Application::attachLayer() failed: given layer is nullptr!");
                        return false;
                }

                m_skipMainLoopIteration = true;

                m_layers.push_back(layer);
                layer->onAttach( *this );

                return true;
        }


        /**
         * @brief Application::detachLayer
         * Detaches the layer that is currently being run by the application
         * @return Pointer to the layer that got detached, nullptr if no layer is attached to the application
         * @note This method calls the "ILayer::onDetach()" method after the layer gets removed from
         * the stack of attached layers
        */
        ILayer* Application::detachLayer()
        {
                if(m_layers.empty())
                        return nullptr;

                ILayer* currLayer = m_layers.back();
                m_layers.pop_back();

                m_skipMainLoopIteration = true;

                currLayer->onDetach( *this );
                return currLayer;
        }


        /**
         * @brief Application::onKeyEvent
         * Callback invoked when a key event is received by the main window
        */
        void Application::onKeyEvent(GLFWwindow* wnd, int key, int scanCode, int actions, int mods)
        {
                // Try to retrieve application instance
                auto* appInstance = static_cast<Application*>( glfwGetWindowUserPointer(wnd) );
                if(appInstance == nullptr)
                        return;

                if(appInstance->m_layers.empty())
                        return;

                appInstance->m_layers.back()->onKeyEvent(wnd, key, scanCode, actions, mods);
        }


        /**
         * @brief Application::onMouseButtonEvent
         * Callback invoked when a mouse button event is received by the main window
        */
        void Application::onMouseButtonEvent(GLFWwindow* wnd, int btn, int actions, int mods)
        {
                // Try to retrieve application instance
                auto* appInstance = static_cast<Application*>( glfwGetWindowUserPointer(wnd) );
                if(appInstance == nullptr)
                        return;

                if(appInstance->m_layers.empty())
                        return;

                appInstance->m_layers.back()->onMouseButtonEvent(wnd, btn, actions, mods);
        }


        /**
         * @brief Application::onWindowResized
         * Callback invoked when the main window gets resized
        */
        void Application::onWindowResized(GLFWwindow* wnd, int newWidth, int newHeight)
        {
                // Try to retrieve application instance
                auto* appInstance = static_cast<Application*>( glfwGetWindowUserPointer(wnd) );
                if(appInstance == nullptr)
                        return;

                // Resize GL viewport
                glViewport(0, 0, newWidth, newHeight);

                if(appInstance->m_layers.empty())
                        return;

                appInstance->m_layers.back()->onWindowResized(wnd, newWidth, newHeight);
        }


} // namespace oglfun

