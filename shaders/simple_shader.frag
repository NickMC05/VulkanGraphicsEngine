#version 450

layout(location = 0) in vec3 fragColor;
layout(location = 1) in vec3 fragPosWorld;
layout(location = 2) in vec3 fragNormalWorld;
layout(location = 3) in vec2 fragUv;
layout(location = 4) in vec3 fragTangentWorld;

layout(location = 0) out vec4 outColor;

layout(set = 1, binding = 0) uniform sampler2D albedoTexture;
layout(set = 1, binding = 1) uniform sampler2D normalTexture;
layout(set = 1, binding = 2) uniform sampler2D specularTexture;
layout(set = 1, binding = 3) uniform sampler2D glossTexture;
layout(set = 1, binding = 4) uniform sampler2D aoTexture;
layout(set = 1, binding = 5) uniform sampler2D globalAoTexture;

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

// Stores transformation matrices shared with the shader
layout(push_constant) uniform Push
{
    mat4 modelMatrix;
    mat4 normalMatrix;
}
push;

void main()
{
    // Initializes ambient lighting and specular lighting
    vec3 ambientLight = ubo.ambientLightColor.xyz * ubo.ambientLightColor.w;
    vec3 diffuseLight = vec3(0.0);
    vec3 specularLight = vec3(0.0);
    vec3 tangent = normalize(fragTangentWorld - fragNormalWorld * dot(fragNormalWorld, fragTangentWorld));
    vec3 bitangent = normalize(cross(fragNormalWorld, tangent));
    vec3 normalMap = texture(normalTexture, fragUv).xyz * 2.0 - 1.0;
    vec3 surfaceNormal = normalize(
        tangent * normalMap.x + bitangent * normalMap.y + fragNormalWorld * normalMap.z);
    float specularStrength = texture(specularTexture, fragUv).r;
    float gloss = texture(glossTexture, fragUv).r;
    // AO_01 is the robot's UV-matched occlusion map. The global AO and
    // internal ground AO images are scene/ground masks, not robot material maps.
    float ambientOcclusion = mix(1.0, texture(aoTexture, fragUv).r, 0.35);

    // Calculates the camera's world position and viewing direction
    vec3 cameraPosWorld = ubo.invView[3].xyz;
    vec3 viewDirection = normalize(cameraPosWorld - fragPosWorld);

    // Calculates lighting contributions from each active point light
    for (int i = 0; i < ubo.numLights; i++)
    {
        PointLight light = ubo.pointLights[i];
        vec3 directionToLight = light.position.xyz - fragPosWorld;

        // Reduces light intensity based on distance
        float attenuation = 1.0 / dot(directionToLight, directionToLight); // distance squared
        directionToLight = normalize(directionToLight);

        // Calculates diffuse lighting based on the surface angle to the light
        float cosAngIncidence = max(dot(surfaceNormal, directionToLight), 0);
        vec3 intensity = light.color.xyz * light.color.w * attenuation;
        diffuseLight += intensity * cosAngIncidence;

        // Calculates specular highlights using the Blinn-Phong model
        vec3 halfAngle = normalize(directionToLight + viewDirection);
        float blinnTerm = dot(surfaceNormal, halfAngle);
        blinnTerm = clamp(blinnTerm, 0, 1);
        blinnTerm = pow(blinnTerm, mix(8.0, 512.0, gloss));
        specularLight += intensity * blinnTerm * specularStrength;
    }

    // Combines diffuse and specular lighting with the surface color and texture
    vec3 albedo = texture(albedoTexture, fragUv).rgb;
    vec3 lighting = ambientLight * ambientOcclusion + diffuseLight + specularLight;
    outColor = vec4(lighting * albedo, 1.0);
}
