#version 450

// Interpolated color input from the vertex shader
layout (location = 0) in vec3 fragColor;

// Final pixel color output
layout (location = 0) out vec4 outColor;

// Per-draw transform and color data
layout(push_constant) uniform Push
{
    mat4 transform;
    vec3 color;
}
push;

void main()
{
    // Output the push-constant color with full opacity
    outColor = vec4(fragColor, 1.0);
}
