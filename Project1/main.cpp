#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <iostream>
#include "User Interface/Include/UIHandler.h"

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