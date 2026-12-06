
#include <iostream>
#include "Server.h"

using namespace std;

int main()
{
    std::cout << "test run\n";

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
        SOCKET clientSocket =
            server.AcceptClient();

        if (clientSocket ==
            INVALID_SOCKET)
        {
            continue;
        }

        std::thread(
            &Server::HandleClient,
            &server,
            clientSocket)
            .detach();
    }

    server.Shutdown();

    return 0;
}
    