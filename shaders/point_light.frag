#version 450

layout(location = 0) in vec2 fragOffset;

layout(location = 0) out vec4 outColor;

struct PointLight
{
    vec4 position;  // Ignore w
    vec4 color;     // w = intensity
};

// Stores shared camera and lighting data
layout(set = 0, binding = 0) uniform GlobalUbo
{
    mat4 projection;
    mat4 view;
    mat4 invView;
    vec4 ambientLightColor; // w = intensity
    PointLight pointLights[10];
    int numLights;
}
ubo;

// Stores per-light data passed from the CPU to the shader
layout(push_constant) uniform Push
{
    vec4 position;
    vec4 color;
    float radius;
}
push;

const float M_PI = 3.1415926538;

void main()
{
    // Calculates the distance from the center of the square
    float dis = sqrt(dot(fragOffset, fragOffset));

    // Discards pixels outside the circle to create a round light
    if (dis >= 1.0)
    {
        discard;
    }

    // Colors the remaining pixels using the light's color
    float cosDis = 0.5 * (cos(dis * M_PI) + 1.0);   // Ranges from 1 -> 0
    outColor = vec4(push.color.xyz + 0.5 * cosDis, cosDis);
}
