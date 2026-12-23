
#ifndef OGLFUN_ILAYER_H
#define OGLFUN_ILAYER_H

#include <GLFW/glfw3.h>

namespace oglfun {


        class Application;


        /**
         * @class ILayer
         * Defines the interface of an entity that can attached and runned/executed by an oglfun::Application class.
         * By implementing this interface in a derived class you can implement the logic of your application.
        */
        class ILayer {
        public:
                virtual         ~ILayer() = default;

                virtual void    onAttach(Application& app) = 0;
                virtual void    onDetach(Application& app) = 0;

                virtual void    update() = 0;
                virtual void    render() = 0;

                virtual void    onKeyEvent(GLFWwindow* wnd, int key, int scanCode, int actions, int mods) = 0;
                virtual void    onMouseButtonEvent(GLFWwindow* wnd, int btn, int actions, int mods) = 0;
                virtual void    onWindowResized(GLFWwindow* wnd, int newWidth, int newHeight) = 0;

        protected:
                ILayer() = default;
        };

} // namespace oglfun

#endif // OGLFUN_ILAYER_H
