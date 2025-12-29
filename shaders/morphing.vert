#version 330 core

layout (location = 0) in vec3 position;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec2 texCoord;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform float morphFactor;

out VS_OUT {
    vec3 FragPos;
    vec3 Normal;
    vec2 TexCoord;
} vs_out;


vec3 cubeToSphere(vec3 p) {
    float x2 = p.x * p.x;
    float y2 = p.y * p.y;
    float z2 = p.z * p.z;
    

    float x = p.x * sqrt(max(0.0, 1.0 - y2 * 0.5 - z2 * 0.5 + y2 * z2 * (1.0/3.0)));
    float y = p.y * sqrt(max(0.0, 1.0 - z2 * 0.5 - x2 * 0.5 + z2 * x2 * (1.0/3.0)));
    float z = p.z * sqrt(max(0.0, 1.0 - x2 * 0.5 - y2 * 0.5 + x2 * y2 * (1.0/3.0)));
    
    return normalize(vec3(x, y, z));
}

void main() {
    vec3 morphedPos = position;
    vec3 morphedNormal = normal;
    
    
    if (morphFactor > 0.001) {
        vec3 spherePos = cubeToSphere(position);
        vec3 sphereNormal = normalize(spherePos);
        
        morphedPos = mix(position, spherePos, morphFactor);
        morphedNormal = mix(normal, sphereNormal, morphFactor);
    }
    
    vs_out.FragPos = vec3(model * vec4(morphedPos, 1.0));
    vs_out.Normal = mat3(transpose(inverse(model))) * morphedNormal;
    vs_out.TexCoord = texCoord;
    
    gl_Position = projection * view * vec4(vs_out.FragPos, 1.0);
}
