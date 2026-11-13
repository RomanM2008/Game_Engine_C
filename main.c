#include "app.h"

#include <string.h>

int main(int argc, char **argv)
{
    App app;

    (void) argc;
    (void) argv;
    memset(&app, 0, sizeof(App));

    if (app_init(&app))
    {
        app_run(&app);
    }

    app_shutdown(&app);

    return 0;
}
