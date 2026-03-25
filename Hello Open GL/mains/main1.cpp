//
//  main.cpp
//  Hello Open GL
//
//  Created by Robert Tessler on 1/1/2026.
//

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>

const char* vertexShaderSource = "#version 330 core\n"
"layout (location = 0) in vec3 aPos;\n"
"void main()\n"
"{\n"
"   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
"}\0";

const char* fragmentShaderSource = "#version 330 core\n"
"out vec4 FragColor;\n"
"void main()\n"
"{\n"
" FragColor = vec4(0.8f, 0.3f, 0.02f, 1.0f);\n"
"}\n\0";

int main(int argc, const char * argv[]) {
    std::cout << "Hello, Open GL!\n";
    // 1. Initialize GLFW
    if (!glfwInit()) return -1;
    
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // 2. Create a windowed mode window and its OpenGL context: width, height, name, fullscreen:bool,
    GLFWwindow* window = glfwCreateWindow(800, 600, "OpenGL Window 2026", NULL, NULL);
    if (!window) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    // 3. Make the window's context current
    glfwMakeContextCurrent(window);

    // 4. Initialize GLEW (must be done after making context current)
    if (glewInit() != GLEW_OK) return -1;
    
    // area of the screen we want to draw in
    //glViewport(0,0, 400, 400);
    
    // the front buffer holds what is displayed
    // we perform graphics operations in the back buffer
    // when we are finished we swap the front and back buffers
    
    // coords are x,y: -1..1 where y=-1 is the bottom of the screen
    
    GLfloat vertices[] = {
        -0.5f, -0.5f * float(sqrt(3)) / 3, 0.0f,
        0.5f, -0.5f * float(sqrt(3)) / 3, 0.0f,
        0.0f, 0.5f * float(sqrt(3)) * 2 / 3, 0.0f
    };
    
    // this is strange code, I think because shaders are talking to the GPU
    
    // create a shader
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    // set the source code, 1 screen
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    // the GPU cant understand source code so we compile to machine code
    glCompileShader(vertexShader);
    
    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);
    
    // we create a shader program and attach shaders to it
    
    GLuint shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    
    // once the shaders are in the program we can delete them
    
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
    
    // send data from cpu to gpu
    // VBO: vertex buffer object
    // we need to tell opengl how to interpret data
    // vertex array object to interpret data
    
    GLuint VAO, VBO;
    
    glGenVertexArrays(1, &VAO);     // 1 3d object
    glGenBuffers(1, &VBO);          // create the buffer
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO); // set the current object
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);  // store the data in the buffer
    // GL_STREAM_DATA modified once
    // GL_DYNAMIC_DATA
    // GL_STATIC_DATA
    // DRAW, READ, COPY
    
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);   // describe the shape of the verticies, start at 0, 3 vertices, type, size of vertex, offset
    glEnableVertexAttribArray(0);   // enable it
    glBindBuffer(GL_ARRAY_BUFFER, 0);   // optional
    
    glfwSwapBuffers(window);
    
    // 5. Loop until the user closes the window
    while (!glfwWindowShouldClose(window)) {
        // Render here
        // rgba     a: 1 opaque, 0: transparent
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Clear with a specific color (Dark Gray)
//        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        // draw a triangle
        // coordinate system is -1..1
        
//        glBegin(GL_TRIANGLES);
//        glVertex2f(-0.5f, -0.5f);
//        glVertex2f(0.0f, 0.5f);
//        glVertex2f(0.5f, -0.5f);
//        glEnd();
        
        glUseProgram(shaderProgram);
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 3);   // draw 3 vertices

        // Swap front and back buffers
        glfwSwapBuffers(window);

        // Poll for and process events: resize wndow, window appear,...
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}

