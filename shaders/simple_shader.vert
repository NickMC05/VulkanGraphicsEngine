#version 450

// Defines the vertex position, color, normal, and texture coordinates.
layout(location = 0) in vec3 position;
layout(location = 1) in vec3 color;
layout(location = 2) in vec3 normal;
layout(location = 3) in vec2 uv;

// Passes the calculated color to the fragment shader.
layout(location = 0) out vec3 fragColor;

// Stores shared scene data accessible to the shader.
layout(set = 0, binding = 0) uniform GlobalUbo
{
    mat4 projectionViewMatrix; // Transforms world coordinates into clip space.
    vec3 directionToLight;     // Defines the direction toward the light.
}
ubo;

// Stores per-object transformation matrices.
layout(push_constant) uniform Push
{
    mat4 modelMatrix;  // Transforms the object's vertices.
    mat4 normalMatrix; // Transforms surface normals for lighting.
}
push;

// Defines the minimum ambient brightness.
const float AMBIENT = 0.02;

void main()
{
    // Transforms the vertex position into clip space.
    gl_Position = ubo.projectionViewMatrix * push.modelMatrix * vec4(position, 1.0);

    // Transforms the normal for lighting calculations.
    vec3 normalWorldSpace = normalize(mat3(push.normalMatrix) * normal);

    // Calculates brightness based on the surface angle to the light.
    float lightIntensity = AMBIENT + max(dot(normalWorldSpace, ubo.directionToLight), 0);

    // Applies lighting to the vertex's base color.
    fragColor = lightIntensity * color;
}
