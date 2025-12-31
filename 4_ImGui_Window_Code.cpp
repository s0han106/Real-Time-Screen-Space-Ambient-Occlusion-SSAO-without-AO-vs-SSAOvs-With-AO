
// 4. IMGUI WINDOW CODE
// Location: main.cpp, Lines 616-680
 
// This implements a real-time GUI using Dear ImGui library for adjusting
// SSAO parameters, cube settings, and displaying debug information.

// IMGUI INITIALIZATION 
// Location: main.cpp, Lines 254-262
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

// IMGUI FRAME SETUP (Per Frame) 
// Location: main.cpp, Lines 441-447
// Start ImGui frame
ImGui_ImplOpenGL3_NewFrame();
ImGui_ImplGlfw_NewFrame();
ImGui::NewFrame();

// Update ImGui mouse capture state
imguiWantCaptureMouse = ImGui::GetIO().WantCaptureMouse;

//IMGUI GUI WINDOW 
// Location: main.cpp, Lines 616-670
if (showImGuiWindow) {
    ImGui::Begin("SSAO Controls", &showImGuiWindow, ImGuiWindowFlags_AlwaysAutoResize);
    
    // FPS Counter Section
    ImGui::Text("FPS: %.1f (%.2f ms)", fps, 1000.0f / fps);
    ImGui::Separator();
    
    // Cube Parameters Section
    if (ImGui::CollapsingHeader("Cube Parameters", ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::ColorEdit3("Cube Color", (float*)&cubeColor);
        ImGui::SliderFloat("Rotation Speed", &cubeRotationSpeed, 0.0f, 10.0f);
    }
    
    ImGui::Separator();
    
    // SSAO Parameters Section
    if (ImGui::CollapsingHeader("SSAO Parameters", ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::Checkbox("Enable SSAO", &ssaoEnabled);
        ImGui::Checkbox("Show AO Only", &showAOOnly);
        ImGui::SliderFloat("Radius", &ssaoRadius, 0.1f, 5.0f);
        ImGui::SliderInt("Sample Count", &ssaoKernelSize, 1, 128);
        ImGui::SliderFloat("Intensity", &ssaoIntensity, 0.1f, 3.0f);
        ImGui::SliderFloat("Bias", &ssaoBias, 0.0f, 0.1f, "%.4f");
        
        // Reset button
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
    
    // Display Info Section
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

// ImGui Rendering
// Location: main.cpp, Lines 672-674
// Render ImGui
ImGui::Render();
ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

// ImGui Cleanup
// Location: main.cpp, Lines 682-685
// Cleanup
ImGui_ImplOpenGL3_Shutdown();
ImGui_ImplGlfw_Shutdown();
ImGui::DestroyContext();

// MOUSE CAPTURE HANDLING FOR IMGUI
// Location: main.cpp, Lines 52-54
// This prevents camera movement when interacting with ImGui
void MouseCallback(GLFWwindow* window, double xPos, double yPos) {
    // Don't process mouse input if ImGui wants to capture it
    if (imguiWantCaptureMouse) return;
    
    // ... rest of mouse callback code
}

void ScrollCallback(GLFWwindow* window, double xOffset, double yOffset) {
    // Don't process scroll if ImGui wants to capture it
    if (imguiWantCaptureMouse) return;
    Camera.ProcessScroll(yOffset);
}

// KEYBOARD TOGGLE FOR GUI
// Location: main.cpp, Lines 714-717
// Toggle GUI
if (key == GLFW_KEY_G) {
    showImGuiWindow = !showImGuiWindow;
    std::cout << "GUI: " << (showImGuiWindow ? "ON" : "OFF") << std::endl;
}

// IMGUI GLOBAL VARIABLES
// Location: main.cpp, Lines 41-42
bool showImGuiWindow = true;
bool imguiWantCaptureMouse = false;

// EXPLANATION:
// - ImGui provides an immediate mode GUI for real-time parameter adjustment
// - Collapsing headers organize related controls
// - Mouse capture prevents camera movement when using GUI
// - 'G' key toggles GUI visibility
// - All parameters update in real-time affecting the rendering
