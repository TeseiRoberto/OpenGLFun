
#include "application.hpp"

int main()
{
        oglfun::Application app;

        if( !app.init() )
                return 0;

        app.run();
        app.terminate();

        return 0;
}
