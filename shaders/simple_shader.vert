#version 450

// Vertex position and color inputs
layout(location = 0) in vec3 position;
layout(location = 1) in vec3 color;

// Color passed to the fragment shader
layout(location = 0) out vec3 fragColor;

// Per-draw transform and color data
layout(push_constant) uniform Push
{
    mat4 transform;
    vec3 color;
}
push;

void main()
{
    // Apply the homogeneous transform to the vertex position
    gl_Position = push.transform * vec4(position, 1.0);

    // Give color
    fragColor = color;
}
