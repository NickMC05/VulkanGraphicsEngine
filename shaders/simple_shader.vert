#version 450

// Vertex position and color inputs
layout(location = 0) in vec2 position;
layout(location = 1) in vec3 color;

// Color passed to the fragment shader
layout(location = 0) out vec3 fragColor;

// Per-draw transform and color data
layout(push_constant) uniform Push
{
    mat2 transform;
    vec2 offset;
    vec3 color;
}
push;

void main()
{
    // Apply the push-constant transform and offset to the vertex position
    gl_Position = vec4(push.transform * position + push.offset, 0.0, 1.0);
}
