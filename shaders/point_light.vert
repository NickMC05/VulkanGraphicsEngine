#version 450

// Defines the six vertices used to form a square
const vec2 OFFSETS[6] = vec2[](
    vec2(-1.0, -1.0),
    vec2(-1.0, 1.0),
    vec2(1.0, -1.0),
    vec2(1.0, -1.0),
    vec2(-1.0, 1.0),
    vec2(1.0, 1.0)
);

layout(location = 0) out vec2 fragOffset;

// Stores shared camera and lighting data
layout(set = 0, binding = 0) uniform GlobalUbo
{
    mat4 projection;
    mat4 view;
    vec4 ambientLightColor; // w = intensity
    vec3 lightPosition;
    vec4 lightColor;
}
ubo;

const float LIGHT_RADIUS = 0.05;

void main()
{
    // Selects a square vertex based on its vertex index
    fragOffset = OFFSETS[gl_VertexIndex];

    // Extracts the camera's right and up directions
    vec3 cameraRightWorld = {ubo.view[0][0], ubo.view[1][0], ubo.view[2][0]};
    vec3 cameraUpWorld = {ubo.view[0][1], ubo.view[1][1], ubo.view[2][1]};

    // Positions the square around the light, facing the camera
    vec3 positionWorld = ubo.lightPosition.xyz
        + LIGHT_RADIUS * fragOffset.x * cameraRightWorld
        + LIGHT_RADIUS * fragOffset.y * cameraUpWorld;

    // Projects the light's square into screen space
    gl_Position = ubo.projection * ubo.view * vec4(positionWorld, 1.0);
}
