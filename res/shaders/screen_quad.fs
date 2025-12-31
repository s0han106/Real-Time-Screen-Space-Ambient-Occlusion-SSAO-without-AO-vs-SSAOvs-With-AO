#version 330 core

out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D leftTexture;   // Without SSAO
uniform sampler2D middleTexture; // With SSAO
uniform sampler2D rightTexture;  // Reference AO

void main()
{
    // Split screen into three vertical regions
    if(TexCoords.x < 0.333)
    {
        // Left third - Without SSAO
        vec2 leftCoords = vec2(TexCoords.x * 3.0, TexCoords.y);
        FragColor = texture(leftTexture, TexCoords);
    }
    else if(TexCoords.x < 0.666)
    {
        // Middle third - With SSAO
        vec2 middleCoords = vec2((TexCoords.x - 0.333) * 3.0, TexCoords.y);
        FragColor = texture(middleTexture, TexCoords);
    }
    else
    {
        // Right third - Reference AO
        vec2 rightCoords = vec2((TexCoords.x - 0.666) * 3.0, TexCoords.y);
        FragColor = texture(rightTexture, TexCoords);
    }
    
    // Draw vertical separators
    if(abs(TexCoords.x - 0.333) < 0.002 || abs(TexCoords.x - 0.666) < 0.002)
    {
        FragColor = vec4(1.0, 1.0, 0.0, 1.0); // Yellow line
    }
}
