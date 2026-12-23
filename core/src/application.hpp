
#ifndef OGLFUN_APPLICATION_H
#define OGLFUN_APPLICATION_H

#include <cstdint>
#include <string>
#include <vector>

#include <GLFW/glfw3.h>
#include "glad/glad.h"


namespace oglfun {

        // Forward declarations
        class ILayer;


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
         * Implements a GUI application based on GLFW and the OpenGL API.
         * This class implements the main event loop and manages a stack of layers.
         * Application logic is implemented through layers (@see oglfun::ILayer),
         * note that only one layer can be active at any given time.
        */
        class Application {
        public:

                /**
                 * @enum State
                 * Enumerates the possible states of the application
                */
                enum class State : uint8_t {
                        TERMINATED = 0,         ///< Application has been terminated (currently its not initialized)
                        INITIALIZED,            ///< Application is initialized and ready to be runned
                        RUNNING,                ///< Application is currently running a layer
                };


                explicit                Application();
                                        ~Application();

                bool                    init(const AppSettings& settings);
                void                    terminate();

                void                    run();

                inline const State      getState() const        { return m_currState; }
                inline GLFWwindow*      getMainWindow() const   { return m_mainWnd; }

                bool                    attachLayer(ILayer* layer);
                ILayer*                 detachLayer();

        private:
                static void             onKeyEvent(GLFWwindow* wnd, int key, int scanCode, int actions, int mods);
                static void             onMouseButtonEvent(GLFWwindow* wnd, int btn, int actions, int mods);
                static void             onWindowResized(GLFWwindow* wnd, int newWidth, int newHeight);


                State                   m_currState = State::TERMINATED;        ///< Current state of the applciation instance
                GLFWwindow*             m_mainWnd = nullptr;                    ///< Main window used by the app
                std::vector<ILayer*>    m_layers;                               ///< Layers managed by the application
                bool                    m_skipMainLoopIteration = false;        ///< Indicates if an iteration of the main loop must be skipped
        };


} // namespace oglfun

#endif // OGLFUN_APPLICATION_H
