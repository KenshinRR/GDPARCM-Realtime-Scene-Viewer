
#include <iostream>
#include "Server.h"

using namespace std;

int main()
{
    cout << "test run";
    Server server;

    if (!server.Initialize())
        return 1;

    if (!server.Start())
    {
        server.Shutdown();
        return 1;
    }
    while (true)
    {
        if (server.AcceptClient())
        {
            server.HandleClient();
        }
    }
    server.Shutdown();

    return 0;
}
    