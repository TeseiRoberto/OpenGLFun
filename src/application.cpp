
#include "application.hpp"
#include "logging.hpp"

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
         * @return True on success, false otherwise
        */
        bool Application::init()
        {
                if(isInit())
                {
                        LOG_WARN("Application::init() called but application instance has already been initialized!");
                        return true;
                }

                // TODO: Add implementation...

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

                // TODO: Add implementation...
        }


} // namespace oglfun
