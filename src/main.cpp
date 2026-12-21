
#include "application.hpp"
#include "demoLayer/src/demoLayer.hpp"

int main()
{
        oglfun::AppSettings settings;
        oglfun::Application app;

        if( !app.init(settings) )
                return 0;

        oglfun::DemoLayer* demoLayer = new oglfun::DemoLayer();
        app.attachLayer(demoLayer);

        app.run();

        app.terminate();
        delete demoLayer;

        return 0;
}
