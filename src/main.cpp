#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include "shaders.h"

#include <iostream>


void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void processInput(GLFWwindow *window);
void loadTexture(const char *, unsigned int *);

// settings
const unsigned int SCR_WIDTH = 600;
const unsigned int SCR_HEIGHT = 600;
const float ASPECT_RATIO = (float) SCR_WIDTH / (float) SCR_HEIGHT;

#define GRID_ROWS 20 // Represents Z-axis
#define GRID_COLS 20 // Represents X-axis

// Player position and orientation
glm::vec3 pos;
float yaw   = 0.0f; // horizontal look angle
float pitch = 0.0f; // vertical look angle

float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;

int main()
{
    // glfw: initialize and configure
    // ------------------------------
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    // glfw window creation
    // --------------------
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "LearnOpenGL", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // Register mouse callback and disable cursor for FPS camera feel
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // glad: load all OpenGL function pointers
    // ---------------------------------------
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // configure global opengl state
    // -----------------------------
    glEnable(GL_DEPTH_TEST);

    // build and compile our shader program
    // ------------------------------------
    Shader ourShader("assets/shaders/vert/block.vert", "assets/shaders/frag/block.frag");

    // set up vertex data (and buffer(s)) and configure vertex attributes
    // ------------------------------------------------------------------
    // Each vertex structure: [X, Y, Z] (Position), [U, V] (Texture), [NX, NY, NZ] (Normals)
    float vertices[] = {
        // ==============================================================================
        // TOP FACE (Vertices 0-3) | Face Normal: Up (0, 1, 0)
        // ==============================================================================
        -0.5f,  0.5f, -0.5f,   0.0f, 1.0f,    0.0f,  1.0f,  0.0f, // 0: A (Back-Left)
         0.5f,  0.5f, -0.5f,   1.0f, 1.0f,    0.0f,  1.0f,  0.0f, // 1: B (Back-Right)
         0.5f,  0.5f,  0.5f,   1.0f, 0.0f,    0.0f,  1.0f,  0.0f, // 2: D (Front-Right)
        -0.5f,  0.5f,  0.5f,   0.0f, 0.0f,    0.0f,  1.0f,  0.0f, // 3: C (Front-Left)

        // ==============================================================================
        // BOTTOM FACE (Vertices 4-7) | Face Normal: Down (0, -1, 0)
        // ==============================================================================
        -0.5f, -0.5f,  0.5f,   0.0f, 1.0f,    0.0f, -1.0f,  0.0f, // 4: H (Front-Left)
         0.5f, -0.5f,  0.5f,   1.0f, 1.0f,    0.0f, -1.0f,  0.0f, // 5: E (Front-Right)
         0.5f, -0.5f, -0.5f,   1.0f, 0.0f,    0.0f, -1.0f,  0.0f, // 6: F (Back-Right)
        -0.5f, -0.5f, -0.5f,   0.0f, 0.0f,    0.0f, -1.0f,  0.0f, // 7: G (Back-Left)

        // ==============================================================================
        // FRONT FACE (Vertices 8-11) | Face Normal: Forward (0, 0, 1)
        // ==============================================================================
        -0.5f,  0.5f,  0.5f,   0.0f, 1.0f,    0.0f,  0.0f,  1.0f, // 8:  C (Top-Left)
         0.5f,  0.5f,  0.5f,   1.0f, 1.0f,    0.0f,  0.0f,  1.0f, // 9:  D (Top-Right)
         0.5f, -0.5f,  0.5f,   1.0f, 0.0f,    0.0f,  0.0f,  1.0f, // 10: E (Bottom-Right)
        -0.5f, -0.5f,  0.5f,   0.0f, 0.0f,    0.0f,  0.0f,  1.0f, // 11: H (Bottom-Left)

        // ==============================================================================
        // BACK FACE (Vertices 12-15) | Face Normal: Backward (0, 0, -1)
        // ==============================================================================
         0.5f,  0.5f, -0.5f,   0.0f, 1.0f,    0.0f,  0.0f, -1.0f, // 12: B (Top-Left)
        -0.5f,  0.5f, -0.5f,   1.0f, 1.0f,    0.0f,  0.0f, -1.0f, // 13: A (Top-Right)
        -0.5f, -0.5f, -0.5f,   1.0f, 0.0f,    0.0f,  0.0f, -1.0f, // 14: G (Bottom-Right)
         0.5f, -0.5f, -0.5f,   0.0f, 0.0f,    0.0f,  0.0f, -1.0f, // 15: F (Bottom-Left)

        // ==============================================================================
        // LEFT FACE (Vertices 16-19) | Face Normal: Left (-1, 0, 0)
        // ==============================================================================
        -0.5f,  0.5f, -0.5f,   0.0f, 1.0f,   -1.0f,  0.0f,  0.0f, // 16: A (Top-Left)
        -0.5f,  0.5f,  0.5f,   1.0f, 1.0f,   -1.0f,  0.0f,  0.0f, // 17: C (Top-Right)
        -0.5f, -0.5f,  0.5f,   1.0f, 0.0f,   -1.0f,  0.0f,  0.0f, // 18: H (Bottom-Right)
        -0.5f, -0.5f, -0.5f,   0.0f, 0.0f,   -1.0f,  0.0f,  0.0f, // 19: G (Bottom-Left)

        // ==============================================================================
        // RIGHT FACE (Vertices 20-23) | Face Normal: Right (1, 0, 0)
        // ==============================================================================
         0.5f,  0.5f,  0.5f,   0.0f, 1.0f,    1.0f,  0.0f,  0.0f, // 20: D (Top-Left)
         0.5f,  0.5f, -0.5f,   1.0f, 1.0f,    1.0f,  0.0f,  0.0f, // 21: B (Top-Right)
         0.5f, -0.5f, -0.5f,   1.0f, 0.0f,    1.0f,  0.0f,  0.0f, // 22: F (Bottom-Right)
         0.5f, -0.5f,  0.5f,   0.0f, 0.0f,    1.0f,  0.0f,  0.0f, // 23: E (Bottom-Left)
    };

    unsigned int indices[] = {
         0,  3,  2,   2,  1,  0,  // Top Face (A-C-D-B)
         4,  7,  6,   6,  5,  4,  // Bottom Face (H-G-F-E)
         8, 11, 10,  10,  9,  8,  // Front Face (C-H-E-D)
        12, 15, 14,  14, 13, 12,  // Back Face (B-F-G-A)
        16, 19, 18,  18, 17, 16,  // Left Face (A-G-H-C)
        20, 23, 22,  22, 21, 20   // Right Face (D-E-F-B)
    };

    unsigned int VBO, VAO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // texture coord attribute
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // face normal attribute
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(5 * sizeof(float)));
    glEnableVertexAttribArray(2);

    // load and create textures
    // ------------------------
    unsigned int block_top, block_side, block_bottom;
    loadTexture("assets/textures/grass-block-side.png", &block_side);
    loadTexture("assets/textures/grass-block-top.png", &block_top);
    loadTexture("assets/textures/grass-block-bottom.png", &block_bottom);

    // Set initial player position (centered horizontally, raised slightly, placed at positive Z)
    pos = glm::vec3(0.0f, 0.5f, ((float)GRID_ROWS / 2.0f) + 1.0f);

    // render loop
    // -----------
    while (!glfwWindowShouldClose(window))
    {
        processInput(window);

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Bind Textures to different texture units
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, block_top);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, block_side);
        glActiveTexture(GL_TEXTURE2);
        glBindTexture(GL_TEXTURE_2D, block_bottom);

        // Compute view matrix using simple pitch and yaw rotations (Method A)
        glm::mat4 view = glm::mat4(1.0f);
        view = glm::rotate(view, glm::radians(pitch), glm::vec3(1.0f, 0.0f, 0.0f)); // Rotation up/down (pitch)
        view = glm::rotate(view, glm::radians(yaw),   glm::vec3(0.0f, 1.0f, 0.0f)); // Rotation left/right (yaw)
        view = glm::translate(view, -pos);                                          // World translation

        glm::mat4 projection;
        projection = glm::perspective(glm::radians(45.0f), ASPECT_RATIO, 0.1f, 100.0f);

        // Activate shader and set uniforms
        ourShader.use();
        ourShader.setMat4("view", view);
        ourShader.setMat4("projection", projection);

        ourShader.setInt("blockTop", 0);
        ourShader.setInt("blockSide", 1);
        ourShader.setInt("blockBottom", 2);

        glBindVertexArray(VAO);

        // Render floor grid of cubes
        for (int x=0; x<10; x++) {
            for (int z=0; z<10; z++) {
                float px = 0.5f + (float)x - ((float)GRID_COLS / 2.0f);
                float py = -0.5f;
                float pz = 0.5f + (float)z - ((float)GRID_ROWS / 2.0f);

                glm::mat4 model = glm::mat4(1.0f);
                model = glm::translate(model, glm::vec3(px, py, pz));

                ourShader.setMat4("model", model);
                glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
            }
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // de-allocate resources
    // --------------------
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteTextures(1, &block_top);
    glDeleteTextures(1, &block_side);
    glDeleteTextures(1, &block_bottom);

    glfwTerminate();
    return 0;
}

void processInput(GLFWwindow *window)
{
    float step = 0.1f;

    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    // Simple axis-aligned movement relative to the global coordinates
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
        pos.z -= step; // Move forward (towards negative Z)
    }
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
        pos.z += step; // Move backward (towards positive Z)
    }
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
        pos.x -= step; // Move left (towards negative X)
    }
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
        pos.x += step; // Move right (towards positive X)
    }
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        pos.y += step; // Move up (towards positive Y)
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        pos.y -= step; // Move down (towards negative Y)
    }
}

// GLFW mouse callback to update yaw & pitch directly
void mouse_callback(GLFWwindow* window, double xposIn, double yposIn)
{
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; // reversed since y-coordinates go from bottom to top
    lastX = xpos;
    lastY = ypos;

    float sensitivity = 0.1f;
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    yaw   += xoffset;
    pitch += yoffset;

    // Clamp pitch to avoid screen flipping (look straight up / straight down limits)
    if (pitch > 89.0f)
        pitch = 89.0f;
    if (pitch < -89.0f)
        pitch = -89.0f;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void loadTexture(const char* filename, unsigned int *texture) {
    int width, height, channels;
    unsigned char *img_data;

    glActiveTexture(GL_TEXTURE0);
    glGenTextures(1, texture);
    glBindTexture(GL_TEXTURE_2D, *texture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    stbi_set_flip_vertically_on_load(true);
    img_data = stbi_load(filename, &width, &height, &channels, 0);
    if (img_data)
    {
        GLenum format = (channels == 4) ? GL_RGBA : GL_RGB;
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, img_data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        std::cout << "Failed to load texture" << std::endl;
    }
    stbi_image_free(img_data);
}