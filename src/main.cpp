
#include "application.hpp"
#include "demoLayer/demoLayer.hpp"

int main()
{
        oglfun::AppSettings settings;
        oglfun::Application app;

        if( !app.init(settings) )
                return 0;

        oglfun::DemoLayer* firstLayer = new oglfun::DemoLayer();
        app.attachLayer(firstLayer);

        app.run();
        return 0;
}
