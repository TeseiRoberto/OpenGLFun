
#include "application.hpp"
#include "demoLayer3D.hpp"

int main()
{
        oglfun::AppSettings settings;
        oglfun::Application app;

        if( !app.init(settings) )
                return 0;

        oglfun::DemoLayer3D* demoLayer = new oglfun::DemoLayer3D();
        app.attachLayer(demoLayer);

        app.run();

        app.terminate();
        delete demoLayer;

        return 0;
}
