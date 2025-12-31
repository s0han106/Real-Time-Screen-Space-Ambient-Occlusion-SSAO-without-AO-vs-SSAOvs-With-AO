#include <iostream>
#include <vector>
#include <random>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "Header.h"
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"
#include "camera.h"

// ImGui includes
#include "imgui-master/imgui.h"
#include "imgui-master/backends/imgui_impl_glfw.h"
#include "imgui-master/backends/imgui_impl_opengl3.h"

#define ERROR_LOG(ErrorMessage) glfwTerminate(); std::cout << ErrorMessage << std::endl; return -1;

GLfloat deltaTime = 0.0f, lastTime = 0.0f;
camera Camera = camera(glm::vec3(0.0f, 5.0f, 10.0f));
bool keys[1024];

// SSAO parameters
float ssaoRadius = 0.5f;
int ssaoKernelSize = 64;
float ssaoBias = 0.025f;
bool ssaoEnabled = true;
float ssaoIntensity = 1.0f;
bool showAOOnly = false;

// Cube parameters
glm::vec3 cubeColor = glm::vec3(0.8f, 0.3f, 0.3f);
float cubeRotationSpeed = 1.0f;

// FPS tracking
float fps = 0.0f;
int frameCount = 0;
float fpsTimer = 0.0f;

// ImGui state
bool showImGuiWindow = true;
bool imguiWantCaptureMouse = false;

// Mouse input
GLfloat lastX = 400.0f, lastY = 300.0f;
bool firstMouse = true;

void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mode);
void Move();
void MouseCallback(GLFWwindow* window, double xPos, double yPos);
void ScrollCallback(GLFWwindow* window, double xOffset, double yOffset);

void MouseCallback(GLFWwindow* window, double xPos, double yPos) {
    // Don't process mouse input if ImGui wants to capture it
    if (imguiWantCaptureMouse) return;
    
    if (firstMouse) {
        lastX = xPos;
        lastY = yPos;
        firstMouse = false;
    }

    GLfloat xOffset = xPos - lastX;
    GLfloat yOffset = lastY - yPos;
    lastX = xPos;
    lastY = yPos;

    Camera.ProcessMouse(xOffset, yOffset);
}

void ScrollCallback(GLFWwindow* window, double xOffset, double yOffset) {
    // Don't process scroll if ImGui wants to capture it
    if (imguiWantCaptureMouse) return;
    Camera.ProcessScroll(yOffset);
}

GLuint cubeVAO, cubeVBO;
GLuint quadVAO, quadVBO;

// Create cube geometry with normals
static void CreateCubeBuffer() {
    GLfloat vertices[] = {
        // Back face
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 0.8f, 0.2f, 0.2f,
         0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 0.8f, 0.2f, 0.2f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 0.8f, 0.2f, 0.2f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 0.8f, 0.2f, 0.2f,
        -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 0.8f, 0.2f, 0.2f,
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 0.8f, 0.2f, 0.2f,
        // Front face
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f, 0.2f, 0.8f, 0.2f,
         0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f, 0.2f, 0.8f, 0.2f,
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f, 0.2f, 0.8f, 0.2f,
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f, 0.2f, 0.8f, 0.2f,
        -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f, 0.2f, 0.8f, 0.2f,
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f, 0.2f, 0.8f, 0.2f,
        // Left face
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f, 0.2f, 0.2f, 0.8f,
        -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f, 0.2f, 0.2f, 0.8f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f, 0.2f, 0.2f, 0.8f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f, 0.2f, 0.2f, 0.8f,
        -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f, 0.2f, 0.2f, 0.8f,
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f, 0.2f, 0.2f, 0.8f,
        // Right face
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f, 0.8f, 0.8f, 0.2f,
         0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f, 0.8f, 0.8f, 0.2f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f, 0.8f, 0.8f, 0.2f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f, 0.8f, 0.8f, 0.2f,
         0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f, 0.8f, 0.8f, 0.2f,
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f, 0.8f, 0.8f, 0.2f,
        // Bottom face
        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f, 0.8f, 0.2f, 0.8f,
         0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f, 0.8f, 0.2f, 0.8f,
         0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f, 0.8f, 0.2f, 0.8f,
         0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f, 0.8f, 0.2f, 0.8f,
        -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f, 0.8f, 0.2f, 0.8f,
        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f, 0.8f, 0.2f, 0.8f,
        // Top face
        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f, 0.2f, 0.8f, 0.8f,
         0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f, 0.2f, 0.8f, 0.8f,
         0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f, 0.2f, 0.8f, 0.8f,
         0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f, 0.2f, 0.8f, 0.8f,
        -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f, 0.2f, 0.8f, 0.8f,
        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f, 0.2f, 0.8f, 0.8f
    };

    glGenVertexArrays(1, &cubeVAO);
    glGenBuffers(1, &cubeVBO);

    glBindVertexArray(cubeVAO);
    glBindBuffer(GL_ARRAY_BUFFER, cubeVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // Position
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 9 * sizeof(GLfloat), (GLvoid*)0);
    glEnableVertexAttribArray(0);
    // Normal
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 9 * sizeof(GLfloat), (GLvoid*)(3 * sizeof(GLfloat)));
    glEnableVertexAttribArray(1);
    // Color
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 9 * sizeof(GLfloat), (GLvoid*)(6 * sizeof(GLfloat)));
    glEnableVertexAttribArray(2);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

// Create fullscreen quad
static void CreateQuadBuffer() {
    GLfloat quadVertices[] = {
        // Positions   // TexCoords
        -1.0f,  1.0f,  0.0f, 1.0f,
        -1.0f, -1.0f,  0.0f, 0.0f,
         1.0f, -1.0f,  1.0f, 0.0f,
        -1.0f,  1.0f,  0.0f, 1.0f,
         1.0f, -1.0f,  1.0f, 0.0f,
         1.0f,  1.0f,  1.0f, 1.0f
    };

    glGenVertexArrays(1, &quadVAO);
    glGenBuffers(1, &quadVBO);
    glBindVertexArray(quadVAO);
    glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), &quadVertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(GLfloat), (GLvoid*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(GLfloat), (GLvoid*)(2 * sizeof(GLfloat)));
    glEnableVertexAttribArray(1);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

// Generate SSAO kernel samples
std::vector<glm::vec3> GenerateSSAOKernel() {
    std::uniform_real_distribution<GLfloat> randomFloats(0.0, 1.0);
    std::default_random_engine generator;
    std::vector<glm::vec3> ssaoKernel;

    for (unsigned int i = 0; i < 64; ++i) {
        glm::vec3 sample(
            randomFloats(generator) * 2.0 - 1.0,
            randomFloats(generator) * 2.0 - 1.0,
            randomFloats(generator)
        );
        sample = glm::normalize(sample);
        sample *= randomFloats(generator);
        
        float scale = float(i) / 64.0f;
        scale = 0.1f + (scale * scale) * 0.9f;
        sample *= scale;
        
        ssaoKernel.push_back(sample);
    }
    return ssaoKernel;
}

// Generate noise texture
GLuint GenerateNoiseTexture() {
    std::uniform_real_distribution<GLfloat> randomFloats(0.0, 1.0);
    std::default_random_engine generator;
    std::vector<glm::vec3> ssaoNoise;
    for (unsigned int i = 0; i < 16; i++) {
        glm::vec3 noise(
            randomFloats(generator) * 2.0 - 1.0,
            randomFloats(generator) * 2.0 - 1.0,
            0.0f
        );
        ssaoNoise.push_back(noise);
    }

    GLuint noiseTexture;
    glGenTextures(1, &noiseTexture);
    glBindTexture(GL_TEXTURE_2D, noiseTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB16F, 4, 4, 0, GL_RGB, GL_FLOAT, &ssaoNoise[0]);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    return noiseTexture;
}

int screenWidth = 800, screenHeight = 600;

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(screenWidth, screenHeight, "SSAO Comparison Viewer", NULL, NULL);
    if (window == NULL) {
        ERROR_LOG("Failed to create GLFW window")
    }

    glfwMakeContextCurrent(window);
    glfwSetKeyCallback(window, keyCallback);
    // Don't disable cursor for ImGui interaction
    // glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetScrollCallback(window, ScrollCallback);
    glfwSetCursorPosCallback(window, MouseCallback);

    if (GLEW_OK != glewInit()) {
        ERROR_LOG("Failed to initialize GLEW")
    }

    glfwGetFramebufferSize(window, &screenWidth, &screenHeight);
    glViewport(0, 0, screenWidth, screenHeight);

    CreateCubeBuffer();
    CreateQuadBuffer();

    glEnable(GL_DEPTH_TEST);

    // Initialize ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    
    // Setup ImGui style
    ImGui::StyleColorsDark();
    
    // Setup Platform/Renderer backends
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    // Create shaders
    Shader geometryShader("res/shaders/geometry.vs", "res/shaders/geometry.fs");
    Shader ssaoShader("res/shaders/screen_quad.vs", "res/shaders/ssao.fs");
    Shader ssaoBlurShader("res/shaders/screen_quad.vs", "res/shaders/ssao_blur.fs");
    Shader lightingShader("res/shaders/screen_quad.vs", "res/shaders/lighting.fs");
    Shader screenShader("res/shaders/screen_quad.vs", "res/shaders/screen_quad.fs");

    // Create G-buffer
    GLuint gBuffer;
    glGenFramebuffers(1, &gBuffer);
    glBindFramebuffer(GL_FRAMEBUFFER, gBuffer);

    GLuint gPosition, gNormal, gAlbedo;
    
    // Position buffer
    glGenTextures(1, &gPosition);
    glBindTexture(GL_TEXTURE_2D, gPosition);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB16F, screenWidth, screenHeight, 0, GL_RGB, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, gPosition, 0);

    // Normal buffer
    glGenTextures(1, &gNormal);
    glBindTexture(GL_TEXTURE_2D, gNormal);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB16F, screenWidth, screenHeight, 0, GL_RGB, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, gNormal, 0);

    // Albedo buffer
    glGenTextures(1, &gAlbedo);
    glBindTexture(GL_TEXTURE_2D, gAlbedo);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, screenWidth, screenHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT2, GL_TEXTURE_2D, gAlbedo, 0);

    GLuint attachments[3] = { GL_COLOR_ATTACHMENT0, GL_COLOR_ATTACHMENT1, GL_COLOR_ATTACHMENT2 };
    glDrawBuffers(3, attachments);

    // Depth buffer
    GLuint rboDepth;
    glGenRenderbuffers(1, &rboDepth);
    glBindRenderbuffer(GL_RENDERBUFFER, rboDepth);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, screenWidth, screenHeight);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, rboDepth);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        std::cout << "GBuffer Framebuffer not complete!" << std::endl;

    // Create SSAO framebuffer
    GLuint ssaoFBO, ssaoBlurFBO;
    glGenFramebuffers(1, &ssaoFBO);
    glGenFramebuffers(1, &ssaoBlurFBO);
    glBindFramebuffer(GL_FRAMEBUFFER, ssaoFBO);

    GLuint ssaoColorBuffer, ssaoColorBufferBlur;
    
    // SSAO texture
    glGenTextures(1, &ssaoColorBuffer);
    glBindTexture(GL_TEXTURE_2D, ssaoColorBuffer);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, screenWidth, screenHeight, 0, GL_RED, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, ssaoColorBuffer, 0);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        std::cout << "SSAO Framebuffer not complete!" << std::endl;

    // SSAO blur framebuffer
    glBindFramebuffer(GL_FRAMEBUFFER, ssaoBlurFBO);
    glGenTextures(1, &ssaoColorBufferBlur);
    glBindTexture(GL_TEXTURE_2D, ssaoColorBufferBlur);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, screenWidth, screenHeight, 0, GL_RED, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, ssaoColorBufferBlur, 0);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        std::cout << "SSAO Blur Framebuffer not complete!" << std::endl;

    // Create lighting framebuffers (without and with SSAO)
    GLuint lightingFBO_NoAO, lightingFBO_WithAO, lightingFBO_Reference;
    GLuint lightingTexture_NoAO, lightingTexture_WithAO, lightingTexture_Reference;

    // Without SSAO
    glGenFramebuffers(1, &lightingFBO_NoAO);
    glBindFramebuffer(GL_FRAMEBUFFER, lightingFBO_NoAO);
    glGenTextures(1, &lightingTexture_NoAO);
    glBindTexture(GL_TEXTURE_2D, lightingTexture_NoAO);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, screenWidth, screenHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, lightingTexture_NoAO, 0);

    // With SSAO
    glGenFramebuffers(1, &lightingFBO_WithAO);
    glBindFramebuffer(GL_FRAMEBUFFER, lightingFBO_WithAO);
    glGenTextures(1, &lightingTexture_WithAO);
    glBindTexture(GL_TEXTURE_2D, lightingTexture_WithAO);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, screenWidth, screenHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, lightingTexture_WithAO, 0);

    // Reference (strong SSAO)
    glGenFramebuffers(1, &lightingFBO_Reference);
    glBindFramebuffer(GL_FRAMEBUFFER, lightingFBO_Reference);
    glGenTextures(1, &lightingTexture_Reference);
    glBindTexture(GL_TEXTURE_2D, lightingTexture_Reference);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, screenWidth, screenHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, lightingTexture_Reference, 0);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // Generate SSAO kernel and noise
    std::vector<glm::vec3> ssaoKernel = GenerateSSAOKernel();
    GLuint noiseTexture = GenerateNoiseTexture();

    // Cube positions for scene
    std::vector<glm::vec3> cubePositions = {
        glm::vec3(0.0f, 0.5f, 0.0f),
        glm::vec3(2.0f, 0.5f, 1.0f),
        glm::vec3(-1.5f, 0.5f, 0.0f),
        glm::vec3(0.0f, 0.5f, 2.5f),
        glm::vec3(1.5f, 1.5f, -1.0f),
        glm::vec3(-1.5f, 0.5f, 2.5f),
        glm::vec3(1.5f, 0.5f, -2.0f),
        glm::vec3(-2.0f, 0.5f, -1.5f)
    };

    // Light position
    glm::vec3 lightPos = glm::vec3(2.0, 4.0, 2.0);
    glm::vec3 lightColor = glm::vec3(1.0, 1.0, 1.0);

    std::cout << "=== SSAO Comparison Viewer with ImGui ===" << std::endl;
    std::cout << "Controls:" << std::endl;
    std::cout << "WASD - Move camera" << std::endl;
    std::cout << "Right Mouse + Drag - Look around" << std::endl;
    std::cout << "G - Toggle GUI" << std::endl;
    std::cout << "ESC - Exit" << std::endl;
    std::cout << "\nUse the GUI window for real-time parameter adjustment!" << std::endl;

    // Main loop
    while (!glfwWindowShouldClose(window)) {
        GLfloat currentTime = glfwGetTime();
        deltaTime = currentTime - lastTime;
        lastTime = currentTime;

        // Calculate FPS
        frameCount++;
        fpsTimer += deltaTime;
        if (fpsTimer >= 1.0f) {
            fps = frameCount / fpsTimer;
            frameCount = 0;
            fpsTimer = 0.0f;
        }

        glfwPollEvents();
        
        // Start ImGui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        
        // Update ImGui mouse capture state
        imguiWantCaptureMouse = ImGui::GetIO().WantCaptureMouse;
        
        Move();

        // 1. Geometry Pass
        glBindFramebuffer(GL_FRAMEBUFFER, gBuffer);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 projection = glm::perspective(glm::radians(Camera.GetZoom()),
            (float)screenWidth / (float)screenHeight, 0.1f, 100.0f);
        glm::mat4 view = Camera.GetViewMatrix();

        geometryShader.UseProgram();
        geometryShader.SetMatrix4fv("projection", projection);
        geometryShader.SetMatrix4fv("view", view);

        glBindVertexArray(cubeVAO);
        
        // Render cubes
        for (unsigned int i = 0; i < cubePositions.size(); i++) {
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, cubePositions[i]);
            geometryShader.SetMatrix4fv("model", model);
            glDrawArrays(GL_TRIANGLES, 0, 36);
        }

        // Render floor
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(0.0f, 0.0f, 0.0f));
        model = glm::scale(model, glm::vec3(12.0f, 0.1f, 12.0f));
        geometryShader.SetMatrix4fv("model", model);
        glDrawArrays(GL_TRIANGLES, 0, 36);

        glBindVertexArray(0);

        // 2. SSAO Pass
        glBindFramebuffer(GL_FRAMEBUFFER, ssaoFBO);
        glClear(GL_COLOR_BUFFER_BIT);

        ssaoShader.UseProgram();
        ssaoShader.SetInt("gPosition", 0);
        ssaoShader.SetInt("gNormal", 1);
        ssaoShader.SetInt("texNoise", 2);

        for (unsigned int i = 0; i < 64; ++i)
            ssaoShader.SetVec3("samples[" + std::to_string(i) + "]", ssaoKernel[i]);
        
        ssaoShader.SetMatrix4fv("projection", projection);
        ssaoShader.SetFloat("radius", ssaoRadius);
        ssaoShader.SetFloat("bias", ssaoBias);
        ssaoShader.SetInt("kernelSize", ssaoKernelSize);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, gPosition);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, gNormal);
        glActiveTexture(GL_TEXTURE2);
        glBindTexture(GL_TEXTURE_2D, noiseTexture);

        glBindVertexArray(quadVAO);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glBindVertexArray(0);

        // 3. SSAO Blur Pass
        glBindFramebuffer(GL_FRAMEBUFFER, ssaoBlurFBO);
        glClear(GL_COLOR_BUFFER_BIT);

        ssaoBlurShader.UseProgram();
        ssaoBlurShader.SetInt("ssaoInput", 0);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, ssaoColorBuffer);

        glBindVertexArray(quadVAO);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glBindVertexArray(0);

        // 4. Lighting Pass - Without SSAO
        glBindFramebuffer(GL_FRAMEBUFFER, lightingFBO_NoAO);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        lightingShader.UseProgram();
        lightingShader.SetInt("gPosition", 0);
        lightingShader.SetInt("gNormal", 1);
        lightingShader.SetInt("gAlbedo", 2);
        lightingShader.SetInt("ssao", 3);
        lightingShader.SetVec3("lightPos", lightPos);
        lightingShader.SetVec3("lightColor", lightColor);
        lightingShader.SetInt("useSSAO", 0);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, gPosition);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, gNormal);
        glActiveTexture(GL_TEXTURE2);
        glBindTexture(GL_TEXTURE_2D, gAlbedo);
        glActiveTexture(GL_TEXTURE3);
        glBindTexture(GL_TEXTURE_2D, ssaoColorBufferBlur);

        glBindVertexArray(quadVAO);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glBindVertexArray(0);

        // 4. Lighting Pass - With SSAO
        glBindFramebuffer(GL_FRAMEBUFFER, lightingFBO_WithAO);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        lightingShader.UseProgram();
        lightingShader.SetInt("useSSAO", 1);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, gPosition);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, gNormal);
        glActiveTexture(GL_TEXTURE2);
        glBindTexture(GL_TEXTURE_2D, gAlbedo);
        glActiveTexture(GL_TEXTURE3);
        glBindTexture(GL_TEXTURE_2D, ssaoColorBufferBlur);

        glBindVertexArray(quadVAO);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glBindVertexArray(0);

        // 4. Lighting Pass - Reference (Strong SSAO)
        glBindFramebuffer(GL_FRAMEBUFFER, lightingFBO_Reference);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        lightingShader.UseProgram();
        lightingShader.SetInt("useSSAO", 1);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, gPosition);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, gNormal);
        glActiveTexture(GL_TEXTURE2);
        glBindTexture(GL_TEXTURE_2D, gAlbedo);
        glActiveTexture(GL_TEXTURE3);
        glBindTexture(GL_TEXTURE_2D, ssaoColorBuffer); // Use non-blurred for reference

        glBindVertexArray(quadVAO);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glBindVertexArray(0);

        // 5. Split-Screen Comparison Pass
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        screenShader.UseProgram();
        screenShader.SetInt("leftTexture", 0);
        screenShader.SetInt("middleTexture", 1);
        screenShader.SetInt("rightTexture", 2);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, lightingTexture_NoAO);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, lightingTexture_WithAO);
        glActiveTexture(GL_TEXTURE2);
        glBindTexture(GL_TEXTURE_2D, lightingTexture_Reference);

        glBindVertexArray(quadVAO);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glBindVertexArray(0);

        // ImGui GUI
        if (showImGuiWindow) {
            ImGui::Begin("SSAO Controls", &showImGuiWindow, ImGuiWindowFlags_AlwaysAutoResize);
            
            // FPS Counter
            ImGui::Text("FPS: %.1f (%.2f ms)", fps, 1000.0f / fps);
            ImGui::Separator();
            
            // Cube Parameters
            if (ImGui::CollapsingHeader("Cube Parameters", ImGuiTreeNodeFlags_DefaultOpen)) {
                ImGui::ColorEdit3("Cube Color", (float*)&cubeColor);
                ImGui::SliderFloat("Rotation Speed", &cubeRotationSpeed, 0.0f, 10.0f);
            }
            
            ImGui::Separator();
            
            // SSAO Parameters
            if (ImGui::CollapsingHeader("SSAO Parameters", ImGuiTreeNodeFlags_DefaultOpen)) {
                ImGui::Checkbox("Enable SSAO", &ssaoEnabled);
                ImGui::Checkbox("Show AO Only", &showAOOnly);
                ImGui::SliderFloat("Radius", &ssaoRadius, 0.1f, 5.0f);
                ImGui::SliderInt("Sample Count", &ssaoKernelSize, 1, 128);
                ImGui::SliderFloat("Intensity", &ssaoIntensity, 0.1f, 3.0f);
                ImGui::SliderFloat("Bias", &ssaoBias, 0.0f, 0.1f, "%.4f");
                
                if (ImGui::Button("Reset SSAO Defaults")) {
                    ssaoRadius = 0.5f;
                    ssaoKernelSize = 64;
                    ssaoIntensity = 1.0f;
                    ssaoBias = 0.025f;
                    ssaoEnabled = true;
                    showAOOnly = false;
                }
            }
            
            ImGui::Separator();
            
            // Display Info
            if (ImGui::CollapsingHeader("Display Info")) {
                ImGui::Text("Resolution: %dx%d", screenWidth, screenHeight);
                ImGui::Text("Camera Position: (%.1f, %.1f, %.1f)", 
                    Camera.GetViewMatrix()[3][0],
                    Camera.GetViewMatrix()[3][1], 
                    Camera.GetViewMatrix()[3][2]);
                ImGui::Text("Left: No SSAO");
                ImGui::Text("Middle: SSAO Blurred");
                ImGui::Text("Right: Reference SSAO");
            }
            
            ImGui::Separator();
            ImGui::Text("Press 'G' to toggle this window");
            ImGui::Text("Right Mouse + Drag to look around");
            
            ImGui::End();
        }
        
        // Render ImGui
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
    }

    // Cleanup
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    
    glDeleteVertexArrays(1, &cubeVAO);
    glDeleteVertexArrays(1, &quadVAO);
    glDeleteBuffers(1, &cubeVBO);
    glDeleteBuffers(1, &quadVBO);

    glfwTerminate();
    return 0;
}

void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mode) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GL_TRUE);
    }

    if (key >= 0 && key < 1024) {
        if (action == GLFW_PRESS) {
            keys[key] = true;
            
            // Toggle SSAO
            if (key == GLFW_KEY_T) {
                ssaoEnabled = !ssaoEnabled;
                std::cout << "SSAO: " << (ssaoEnabled ? "ON" : "OFF") << std::endl;
            }
            
            // Toggle GUI
            if (key == GLFW_KEY_G) {
                showImGuiWindow = !showImGuiWindow;
                std::cout << "GUI: " << (showImGuiWindow ? "ON" : "OFF") << std::endl;
            }
        }
        else if (action == GLFW_RELEASE) {
            keys[key] = false;
        }
    }
}

void Move() {
    if (keys[GLFW_KEY_W]) {
        Camera.ProcessKeyboard(Camera_movement::FORWARD, deltaTime);
    }
    if (keys[GLFW_KEY_S]) {
        Camera.ProcessKeyboard(Camera_movement::BACKWARD, deltaTime);
    }
    if (keys[GLFW_KEY_A]) {
        Camera.ProcessKeyboard(Camera_movement::LEFT, deltaTime);
    }
    if (keys[GLFW_KEY_D]) {
        Camera.ProcessKeyboard(Camera_movement::RIGHT, deltaTime);
    }
    
    // SSAO controls
    if (keys[GLFW_KEY_Q]) {
        ssaoRadius -= 0.01f;
        if (ssaoRadius < 0.1f) ssaoRadius = 0.1f;
        std::cout << "SSAO Radius: " << ssaoRadius << std::endl;
    }
    if (keys[GLFW_KEY_E]) {
        ssaoRadius += 0.01f;
        if (ssaoRadius > 2.0f) ssaoRadius = 2.0f;
        std::cout << "SSAO Radius: " << ssaoRadius << std::endl;
    }
    if (keys[GLFW_KEY_Z]) {
        ssaoBias -= 0.001f;
        if (ssaoBias < 0.0f) ssaoBias = 0.0f;
        std::cout << "SSAO Bias: " << ssaoBias << std::endl;
    }
    if (keys[GLFW_KEY_X]) {
        ssaoBias += 0.001f;
        if (ssaoBias > 0.1f) ssaoBias = 0.1f;
        std::cout << "SSAO Bias: " << ssaoBias << std::endl;
    }
}
