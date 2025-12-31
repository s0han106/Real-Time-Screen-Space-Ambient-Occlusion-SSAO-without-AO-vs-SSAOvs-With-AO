/*
 * 3. Multi-Pass Rendering Pipeline
 * Location: main.cpp, Lines 449-623
 * 
 * This implements a 5-pass deferred rendering pipeline with SSAO:
 * Pass 1: Geometry Pass - Render scene geometry to G-Buffer
 * Pass 2: SSAO Pass - Calculate ambient occlusion
 * Pass 3: SSAO Blur Pass - Blur the AO texture
 * Pass 4: Lighting Pass - Apply lighting with/without SSAO (3 variations)
 * Pass 5: Split-Screen Composition - Display comparison
 */

// Pass 1: Geometry Pass
// Location: main.cpp, Lines 455-487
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

// Pass 2: SSAO Pass
// Location: main.cpp, Lines 489-518
glBindFramebuffer(GL_FRAMEBUFFER, ssaoFBO);
glClear(GL_COLOR_BUFFER_BIT);

ssaoShader.UseProgram();
ssaoShader.SetInt("gPosition", 0);
ssaoShader.SetInt("gNormal", 1);
ssaoShader.SetInt("texNoise", 2);

// Upload kernel samples to shader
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

// Pass 3: SSAO Blur Pass
// Location: main.cpp, Lines 520-531
glBindFramebuffer(GL_FRAMEBUFFER, ssaoBlurFBO);
glClear(GL_COLOR_BUFFER_BIT);

ssaoBlurShader.UseProgram();
ssaoBlurShader.SetInt("ssaoInput", 0);
glActiveTexture(GL_TEXTURE0);
glBindTexture(GL_TEXTURE_2D, ssaoColorBuffer);

glBindVertexArray(quadVAO);
glDrawArrays(GL_TRIANGLES, 0, 6);
glBindVertexArray(0);

// Pass 4a: Lighting Pass - Without SSAO
// Location: main.cpp, Lines 533-556
glBindFramebuffer(GL_FRAMEBUFFER, lightingFBO_NoAO);
glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

lightingShader.UseProgram();
lightingShader.SetInt("gPosition", 0);
lightingShader.SetInt("gNormal", 1);
lightingShader.SetInt("gAlbedo", 2);
lightingShader.SetInt("ssao", 3);
lightingShader.SetVec3("lightPos", lightPos);
lightingShader.SetVec3("lightColor", lightColor);
lightingShader.SetInt("useSSAO", 0);  // No SSAO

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

// Pass 4b: Lighting Pass - With SSAO
// Location: main.cpp, Lines 558-576
glBindFramebuffer(GL_FRAMEBUFFER, lightingFBO_WithAO);
glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

lightingShader.UseProgram();
lightingShader.SetInt("useSSAO", 1);  // Enable SSAO

glActiveTexture(GL_TEXTURE0);
glBindTexture(GL_TEXTURE_2D, gPosition);
glActiveTexture(GL_TEXTURE1);
glBindTexture(GL_TEXTURE_2D, gNormal);
glActiveTexture(GL_TEXTURE2);
glBindTexture(GL_TEXTURE_2D, gAlbedo);
glActiveTexture(GL_TEXTURE3);
glBindTexture(GL_TEXTURE_2D, ssaoColorBufferBlur);  // Blurred SSAO

glBindVertexArray(quadVAO);
glDrawArrays(GL_TRIANGLES, 0, 6);
glBindVertexArray(0);

// Pass 4c: Lighting Pass - Reference (Strong SSAO)
// Location: main.cpp, Lines 578-596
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
glBindTexture(GL_TEXTURE_2D, ssaoColorBuffer);  // Non-blurred SSAO for reference

glBindVertexArray(quadVAO);
glDrawArrays(GL_TRIANGLES, 0, 6);
glBindVertexArray(0);

// Pass 5: Split-Screen Comparison Pass
// Location: main.cpp, Lines 598-614
glBindFramebuffer(GL_FRAMEBUFFER, 0);  // Bind default framebuffer (screen)
glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

screenShader.UseProgram();
screenShader.SetInt("leftTexture", 0);
screenShader.SetInt("middleTexture", 1);
screenShader.SetInt("rightTexture", 2);

glActiveTexture(GL_TEXTURE0);
glBindTexture(GL_TEXTURE_2D, lightingTexture_NoAO);      // Left: No SSAO
glActiveTexture(GL_TEXTURE1);
glBindTexture(GL_TEXTURE_2D, lightingTexture_WithAO);    // Middle: With blurred SSAO
glActiveTexture(GL_TEXTURE2);
glBindTexture(GL_TEXTURE_2D, lightingTexture_Reference); // Right: Strong SSAO reference

glBindVertexArray(quadVAO);
glDrawArrays(GL_TRIANGLES, 0, 6);
glBindVertexArray(0);

/*
 * Summary:
 * This is a deferred rendering pipeline where:
 * 1. Scene geometry is first rendered to textures (G-Buffer)
 * 2. SSAO is calculated using position and normal data from G-Buffer
 * 3. SSAO is blurred to reduce noise
 * 4. Lighting is applied 3 times with different SSAO settings
 * 5. Results are composited in a split-screen view for comparison
 */
