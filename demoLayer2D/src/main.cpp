
#include "application.hpp"
#include "demoLayer2D.hpp"

int main()
{
        oglfun::AppSettings settings;
        oglfun::Application app;

        if( !app.init(settings) )
                return 0;

        oglfun::DemoLayer2D* demoLayer = new oglfun::DemoLayer2D();
        app.attachLayer(demoLayer);

        app.run();

        app.terminate();
        delete demoLayer;

        return 0;
}
