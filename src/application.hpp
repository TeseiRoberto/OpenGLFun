
#ifndef OGLFUN_APPLICATION_H
#define OGLFUN_APPLICATION_H

#include <cstdint>
#include <string>
#include <GLFW/glfw3.h>


namespace oglfun {


        /**
         * @struct AppSettings
         * Used to define the settings of an Application
        */
        struct AppSettings {
                std::string     appName = "OpenGL Fun 2026";            ///< Name of the application
                uint32_t        wndWidth = 720;                         ///< Width of the main window
                uint32_t        wndHeight = 480;                        ///< Height of the main window
        };


        /**
         * @class Application
         * Implements a GUI application based on GLFW and OpenGL API
        */
        class Application {
        public:
                explicit                Application();
                                        ~Application();

                bool                    init(const AppSettings& settings);
                void                    terminate();

                inline const bool       isInit() const          { return m_isInit; }

                void                    run();

        private:
                static void             onKeyEvent(GLFWwindow* wnd, int key, int scanCode, int actions, int mods);
                static void             onMouseButtonEvent(GLFWwindow* wnd, int btn, int actions, int mods);
                static void             onWindowResized(GLFWwindow* wnd, int newWidth, int newHeight);


                bool            m_isInit = false;               ///< Indicates if the app has been correctly initialized
                GLFWwindow*     m_mainWnd = nullptr;            ///< Main window used by the app
        };


} // namespace oglfun

#endif // OGLFUN_APPLICATION_H
