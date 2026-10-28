#version 450

layout(location = 0) in vec2 fragOffset;

layout(location = 0) out vec4 outColor;

// Stores shared camera and lighting data
layout(set = 0, binding = 0) uniform GlobalUbo
{
    mat4 projection;
    mat4 view;
    vec4 ambientLightColor; // w is intensity
    vec3 lightPosition;
    vec4 lightColor;
}
ubo;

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
    outColor = vec4(ubo.lightColor.xyz, 1.0);
}
