
#include "application.hpp"
#include "logging.hpp"
#include <functional>

namespace oglfun {


        /**
         * @brief Application::Application
         * Dummy constructor, creates an uninitialized application instance
        */
        Application::Application()
                : m_mainWnd(nullptr)
        {
                // Nothing to do here...
        }


        /**
         * @brief Application::~Application
         * Class destructor, terminates the app if not terminated yet
        */
        Application::~Application()
        {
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
                if(isInit())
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
                glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);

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

                m_isInit = true;
                return m_isInit;
        }


        /**
         * @brief Application::terminate()
         * Terminates the application
        */
        void Application::terminate()
        {
                if( !isInit() )
                {
                        LOG_WARN("Application::terminate() called but application instance is not initialized!");
                        return;
                }

                // TODO: Add implementation...

                // Destroy the main window
                glfwDestroyWindow(m_mainWnd);
                m_mainWnd = nullptr;

                glfwTerminate();

                m_isInit = false;
        }


        /**
         * @brief Application::run()
         * Runs the application
        */
        void Application::run()
        {
                if( !isInit() )
                {
                        LOG_WARN("Application::run() failed: application instance is not initialized!");
                        return;
                }

                while( !glfwWindowShouldClose(m_mainWnd) )
                {
                        glfwPollEvents();
                        glfwSwapBuffers(m_mainWnd);
                }
        }


        /**
         * @brief Application::onKeyEvent
         * Callback invoked when a key event is received by the main window
        */
        void Application::onKeyEvent(GLFWwindow* wnd, int key, int scanCode, int actions, int mods)
        {
                // TODO: Add implementation...
                LOG_INFO("Main window received a KEY event (key: %d, scanCode: %d, actions: %d, mods: %d)", key, scanCode, actions, mods);
        }


        /**
         * @brief Application::onMouseButtonEvent
         * Callback invoked when a mouse button event is received by the main window
        */
        void Application::onMouseButtonEvent(GLFWwindow* wnd, int btn, int actions, int mods)
        {
                // TODO: Add implementation...
                LOG_INFO("Main window received a MOUSE_BUTTON event (btn: %d, actions: %d, mods: %d)", btn, actions, mods);
        }


        /**
         * @brief Application::onWindowResized
         * Callback invoked when the main window gets resized
        */
        void Application::onWindowResized(GLFWwindow* wnd, int newWidth, int newHeight)
        {
                // TODO: Add implementation...
                LOG_INFO("Main window resized %d, %d", newWidth, newHeight);
        }


} // namespace oglfun
