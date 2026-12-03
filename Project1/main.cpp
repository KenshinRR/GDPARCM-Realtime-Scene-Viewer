#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <iostream>
#include "User Interface/Include/UIHandler.h"
#include "Networking/NetworkClient.h"
#include <string>
#include "../Common/NetworkProtocol.h"
int main()
{
    if (!glfwInit())
        return -1;

    GLFWwindow* window =
        glfwCreateWindow(800, 600, "OpenGL", nullptr, nullptr);

    if (!window)
    {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD\n";
        return -1;
    }

    std::cout << glGetString(GL_VERSION) << std::endl;



    // Networking //
    // 
    // Create network client

    // Create network client
    NetworkClient client;

    // Initialize Winsock
    if (!client.Initialize())
    {
        glfwTerminate();
        return -1;
    }

    // Connect to server
    if (!client.ConnectToServer("127.0.0.1", 8080))
    {
        client.Shutdown();
        glfwTerminate();
        return -1;
    }

    // Request Scene 1
    if (!client.SendMessage(
        MessageType::REQUEST_SCENE,
        "1"))
    {
        client.Shutdown();
        glfwTerminate();
        return -1;
    }

    // Receive server response
    MessageType responseType;
    std::string response;

    if (!client.ReceiveMessage(responseType, response))
    {
        client.Shutdown();
        glfwTerminate();
        return -1;
    }

    // Verify response type
    if (responseType != MessageType::SCENE_INFO)
    {
        std::cout << "Unexpected server response type!\n";

        client.Shutdown();
        glfwTerminate();
        return -1;
    }

    std::cout << "Server response: " << response << std::endl;

    // Close network connection
    client.Shutdown();

////////////////////////////////////






    UIHandler* ui = new UIHandler(window);

    while (!glfwWindowShouldClose(window))
    {
        glClear(GL_COLOR_BUFFER_BIT);

        ui->Draw();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    ui->ShutDown();

    glfwTerminate();
}