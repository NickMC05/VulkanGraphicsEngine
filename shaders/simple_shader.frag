#version 450

// Receives the interpolated vertex color.
layout (location = 0) in vec3 fragColor;

// Outputs the final pixel color.
layout (location = 0) out vec4 outColor;

// Stores transformation matrices shared with the shader.
layout(push_constant) uniform Push
{
    mat4 modelMatrix;
    mat4 normalMatrix;
}
push;

void main()
{
    // Outputs the color with full opacity.
    outColor = vec4(fragColor, 1.0);
}
