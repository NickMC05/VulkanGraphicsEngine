#version 450

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 color;
layout(location = 2) in vec3 normal;
layout(location = 3) in vec2 uv;
layout(location = 4) in vec3 tangent;

layout(location = 0) out vec3 fragColor;
layout(location = 1) out vec3 fragPosWorld;
layout(location = 2) out vec3 fragNormalWorld;
layout(location = 3) out vec2 fragUv;
layout(location = 4) out vec3 fragTangentWorld;

struct PointLight
{
    vec4 position;  // Ignore w
    vec4 color;     // w = intensity
};

// Stores shared scene data accessible to the shader
layout(set = 0, binding = 0) uniform GlobalUbo
{
    mat4 projection;
    mat4 view;
    mat4 invView;
    vec4 ambientLightColor;     // w = intensity
    PointLight pointLights[10];
    int numLights;
}
ubo;

// Stores per-object transformation matrices
layout(push_constant) uniform Push
{
    mat4 modelMatrix;  // Transforms the object's vertices
    mat4 normalMatrix; // Transforms surface normals for lighting
}
push;

void main()
{
    // Transforms the vertex position into world space
    vec4 positionWorld = push.modelMatrix * vec4(position, 1.0);

    // Projects the vertex into clip space for rendering
    gl_Position = ubo.projection * ubo.view * positionWorld;

    // Transforms and normalizes the surface normal for lighting
    fragNormalWorld = normalize(mat3(push.normalMatrix) * normal);

    // Passes the world position and base color to the fragment shader
    fragPosWorld = positionWorld.xyz;
    fragColor = color;
    fragUv = uv;
    fragTangentWorld = normalize(mat3(push.modelMatrix) * tangent);
}
