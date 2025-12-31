/*
 * 2. SSAO Kernel Generation
 * Location: main.cpp, Lines 169-193
 * 
 * This code generates sample kernel for Screen Space Ambient Occlusion (SSAO).
 * It creates random sample points in a hemisphere that will be used to 
 * calculate ambient occlusion by sampling the depth buffer around each pixel.
 */

// Generate SSAO kernel samples
std::vector<glm::vec3> GenerateSSAOKernel() {
    std::uniform_real_distribution<GLfloat> randomFloats(0.0, 1.0);
    std::default_random_engine generator;
    std::vector<glm::vec3> ssaoKernel;

    for (unsigned int i = 0; i < 64; ++i) {
        glm::vec3 sample(
            randomFloats(generator) * 2.0 - 1.0,  // X: range [-1, 1]
            randomFloats(generator) * 2.0 - 1.0,  // Y: range [-1, 1]
            randomFloats(generator)                // Z: range [0, 1] (hemisphere)
        );
        sample = glm::normalize(sample);
        sample *= randomFloats(generator);
        
        // Accelerating interpolation (more samples closer to origin)
        float scale = float(i) / 64.0f;
        scale = 0.1f + (scale * scale) * 0.9f;  // lerp between 0.1 and 1.0
        sample *= scale;
        
        ssaoKernel.push_back(sample);
    }
    return ssaoKernel;
}

/*
 * Noise Texture Generation
 * Location: main.cpp, Lines 196-217
 * This generates a 4x4 noise texture used to rotate the sample kernel
 * and reduce banding artifacts
 */

// Generate noise texture
GLuint GenerateNoiseTexture() {
    std::uniform_real_distribution<GLfloat> randomFloats(0.0, 1.0);
    std::default_random_engine generator;
    std::vector<glm::vec3> ssaoNoise;
    
    for (unsigned int i = 0; i < 16; i++) {
        glm::vec3 noise(
            randomFloats(generator) * 2.0 - 1.0,  // X: range [-1, 1]
            randomFloats(generator) * 2.0 - 1.0,  // Y: range [-1, 1]
            0.0f                                   // Z: 0 (tangent space rotation)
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

/*
 * Usage in main:
 * Location: main.cpp, Lines 402-403
 */
// Generate SSAO kernel and noise
std::vector<glm::vec3> ssaoKernel = GenerateSSAOKernel();
GLuint noiseTexture = GenerateNoiseTexture();

/*
 * Notes:
 * - Generates 64 random sample points in a hemisphere
 * - Uses accelerating interpolation to place more samples near the origin
 * - Creates 4x4 noise texture for kernel rotation (reduces banding)
 * - Samples are normalized and scaled based on their index
 */
