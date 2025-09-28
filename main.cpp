#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include <cmath>
#include <fstream>
#include <sstream>
#include <string>

/**
 * @brief Lee el contenido de un archivo de texto. Útil para cargar shaders.
 * @param filePath La ruta al archivo.
 * @return Una cadena con el contenido del archivo.
 */
std::string readFile(const char* filePath) {
    std::ifstream fileStream(filePath, std::ios::in);
    if (!fileStream.is_open()) {
        std::cerr << "Error: No se pudo leer el archivo " << filePath << std::endl;
        return "";
    }
    std::stringstream buffer;
    buffer << fileStream.rdbuf();
    return buffer.str();
}

/**
 * @brief Compila y enlaza los shaders para crear un programa de GPU.
 * @param vertexPath Ruta al archivo del vertex shader.
 * @param fragmentPath Ruta al archivo del fragment shader.
 * @return El ID del programa de shader enlazado.
 */
GLuint createShaderProgram(const char* vertexPath, const char* fragmentPath) {
    // Compilar Vertex Shader
    std::string vertexCode = readFile(vertexPath);
    const char* vShaderCode = vertexCode.c_str();
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vShaderCode, NULL);
    glCompileShader(vertexShader);
    int success;
    char infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cerr << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
    }

    // Compilar Fragment Shader
    std::string fragmentCode = readFile(fragmentPath);
    const char* fShaderCode = fragmentCode.c_str();
    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fShaderCode, NULL);
    glCompileShader(fragmentShader);
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        std::cerr << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
    }

    // Enlazar Shaders en un Programa
    GLuint shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        std::cerr << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
    }
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return shaderProgram;
}

/**
 * @brief Genera los puntos de una circunferencia usando el algoritmo de Bresenham.
 * @param points Vector donde se almacenarán los vértices (x, y, x, y, ...).
 * @param centerX Coordenada X del centro (lógica).
 * @param centerY Coordenada Y del centro (lógica).
 * @param radius Radio de la circunferencia (lógico).
 */
void generateCirclePoints(std::vector<float>& points, float centerX, float centerY, float radius) {
    int r = static_cast<int>(round(radius));
    int x = 0;
    int y = r;
    // int d = 3 - 2 * r;
    int d = 1 - r;

    // Función auxiliar para agregar los 8 puntos simétricos del círculo
    auto addOctantPoints = [&](int drawX, int drawY) {
        points.push_back(centerX + drawX); points.push_back(centerY + drawY);
        points.push_back(centerX - drawX); points.push_back(centerY + drawY);
        points.push_back(centerX + drawX); points.push_back(centerY - drawY);
        points.push_back(centerX - drawX); points.push_back(centerY - drawY);
        points.push_back(centerX + drawY); points.push_back(centerY + drawX);
        points.push_back(centerX - drawY); points.push_back(centerY + drawX);
        points.push_back(centerX + drawY); points.push_back(centerY - drawX);
        points.push_back(centerX - drawY); points.push_back(centerY - drawX);
    };

    while (x <= y) {
        addOctantPoints(x, y);
        x++;
        if (d >= 0) {
            y--;
            d = d + 2 * (x - y) + 5;
        } else {
            d = d + 2 * x + 3;
        }
    }
}

// Callback para ajustar el viewport cuando la ventana cambia de tamaño.
void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

int main() {
    glEnable(GL_PROGRAM_POINT_SIZE);
    // 1. Obtener datos del usuario
    int centerX, centerY, radius;
    std::cout << "Introduce la coordenada X del centro: ";
    std::cin >> centerX;
    std::cout << "Introduce la coordenada Y del centro: ";
    std::cin >> centerY;
    std::cout << "Introduce el radio de la circunferencia: ";
    std::cin >> radius;

    if (radius <= 0) {
        std::cerr << "El radio debe ser un número positivo." << std::endl;
        return -1;
    }

    // 2. Inicializar GLFW y crear ventana
    if (!glfwInit()) {
        std::cerr << "Fallo al inicializar GLFW" << std::endl;
        return -1;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(800, 600, "Circunferencia de Bresenham con C++ y OpenGL", NULL, NULL);
    if (window == NULL) {
        std::cerr << "Fallo al crear la ventana de GLFW" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // 3. Inicializar GLEW
    if (glewInit() != GLEW_OK) {
        std::cerr << "Fallo al inicializar GLEW" << std::endl;
        return -1;
    }

    // 4. Cargar y compilar shaders
    GLuint shaderProgram = createShaderProgram("shader.vert", "shader.frag");

    // 5. Generar datos de los vértices
    std::vector<float> circleVertices;
    generateCirclePoints(circleVertices, centerX, centerY, radius);
    
    // Definir los ejes cartesianos con un tamaño lógico muy grande
    float axesVertices[] = {
        // Eje X
        -1000000.0f, 0.0f,
         1000000.0f, 0.0f,
        // Eje Y
         0.0f, -1000000.0f,
         0.0f,  1000000.0f
    };

    // 6. Configurar VBO y VAO para la circunferencia
    GLuint circleVAO, circleVBO;
    glGenVertexArrays(1, &circleVAO);
    glGenBuffers(1, &circleVBO);
    glBindVertexArray(circleVAO);
    glBindBuffer(GL_ARRAY_BUFFER, circleVBO);
    glBufferData(GL_ARRAY_BUFFER, circleVertices.size() * sizeof(float), circleVertices.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // 7. Configurar VBO y VAO para los ejes
    GLuint axesVAO, axesVBO;
    glGenVertexArrays(1, &axesVAO);
    glGenBuffers(1, &axesVBO);
    glBindVertexArray(axesVAO);
    glBindBuffer(GL_ARRAY_BUFFER, axesVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(axesVertices), axesVertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // 8. Bucle de renderizado
    glUseProgram(shaderProgram);
    GLint resolutionLocation = glGetUniformLocation(shaderProgram, "u_resolution");
    GLint viewCenterLocation = glGetUniformLocation(shaderProgram, "u_viewCenter");
    GLint radiusLocation = glGetUniformLocation(shaderProgram, "u_radius");
    GLint colorLocation = glGetUniformLocation(shaderProgram, "u_color");

    while (!glfwWindowShouldClose(window)) {
        // Input
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, true);

        // Limpiar pantalla
        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shaderProgram);

        // Actualizar uniforms (variables globales en el shader)
        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        glUniform2f(resolutionLocation, (float)width, (float)height);
        glUniform2f(viewCenterLocation, centerX, centerY);
        glUniform1f(radiusLocation, radius);
        glEnable(GL_PROGRAM_POINT_SIZE);

	// Dibujar Ejes
        glUniform3f(colorLocation, 0.4f, 0.4f, 0.4f); // Color gris
        glBindVertexArray(axesVAO);
        glDrawArrays(GL_LINES, 0, 4);

        // Dibujar Circunferencia
        glUniform3f(colorLocation, 0.9f, 0.75f, 0.1f); // Color amarillo/dorado
        glBindVertexArray(circleVAO);
        glDrawArrays(GL_POINTS, 0, circleVertices.size() / 2);

        // Intercambiar buffers y procesar eventos
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // 9. Liberar recursos
    glDeleteVertexArrays(1, &circleVAO);
    glDeleteBuffers(1, &circleVBO);
    glDeleteVertexArrays(1, &axesVAO);
    glDeleteBuffers(1, &axesVBO);
    glDeleteProgram(shaderProgram);

    glfwTerminate();
    return 0;
}
