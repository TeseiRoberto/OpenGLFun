
#ifndef OGLFUN_APPLICATION_H
#define OGLFUN_APPLICATION_H

#include <GLFW/glfw3.h>


namespace oglfun {


        /**
         * @class Application
         * Implements a GUI application based on GLFW and OpenGL API
        */
        class Application {
        public:
                explicit                Application();
                                        ~Application();

                bool                    init();
                void                    terminate();

                inline const bool       isInit() const          { return m_isInit; }

                void                    run();

        private:
                bool            m_isInit = false;               ///< Indicates if the app has been correctly initialized
                GLFWwindow*     m_mainWnd = nullptr;            ///< Main window used by the app
        };


} // namespace oglfun

#endif // OGLFUN_APPLICATION_H
