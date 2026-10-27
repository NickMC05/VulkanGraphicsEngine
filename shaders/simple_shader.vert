#version 450

// Defines the vertex position, color, normal, and texture coordinates.
layout(location = 0) in vec3 position;
layout(location = 1) in vec3 color;
layout(location = 2) in vec3 normal;
layout(location = 3) in vec2 uv;

// Passes the calculated color to the fragment shader.
layout(location = 0) out vec3 fragColor;

// Stores matrices for vertex and normal transformations.
layout(push_constant) uniform Push
{
    mat4 transform;
    mat4 normalMatrix;
}
push;

// Defines the light direction and minimum ambient brightness.
const vec3 DIRECTION_TO_LIGHT = normalize(vec3(1.0, -3.0, -1.0));
const float AMBIENT = 0.02;

void main()
{
    // Transforms the vertex position into screen space.
    gl_Position = push.transform * vec4(position, 1.0);

    // Transforms the normal for lighting calculations.
    vec3 normalWorldSpace = normalize(mat3(push.normalMatrix) * normal);

    // Calculates brightness based on the surface angle to the light.
    float lightIntensity = AMBIENT + max(dot(normalWorldSpace, DIRECTION_TO_LIGHT), 0);

    // Applies lighting to the vertex's base color.
    fragColor = lightIntensity * color;
}
