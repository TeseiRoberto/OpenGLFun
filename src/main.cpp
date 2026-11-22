
#include "application.hpp"

int main()
{
        oglfun::AppSettings settings;
        oglfun::Application app;

        if( !app.init(settings) )
                return 0;

        app.run();
        return 0;
}
