// 1. 定义宏，禁用GLFW自动包含OpenGL原生头文件，防止与GLAD冲突
#define GLFW_INCLUDE_NONE

// 2. 包含头文件，顺序很重要：先GLFW，再GLAD
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <iostream>

// 窗口尺寸
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

int main()
{
    // --- 1. 初始化 GLFW ---
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    // --- 2. 配置 GLFW 窗口属性 ---
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3); // OpenGL 主版本号
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3); // OpenGL 次版本号
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE); // 使用核心模式

    // --- 3. 创建窗口对象 ---
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "My First OpenGL Window", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window); // 将窗口的上下文设为当前线程的主上下文
    glfwSetFramebufferSizeCallback(window, [](GLFWwindow* window, int width, int height) {
        glViewport(0, 0, width, height);
    });

    // --- 4. 初始化 GLAD ---
    // 必须在创建窗口上下文之后，调用任何OpenGL函数之前初始化
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // --- 5. 渲染循环 ---
    while (!glfwWindowShouldClose(window))
    {
        // 清空颜色缓冲，设置为深绿色背景
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // 交换颜色缓冲并轮询事件
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // --- 6. 释放资源 ---
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
