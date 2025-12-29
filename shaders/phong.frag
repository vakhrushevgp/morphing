#version 330 core

in VS_OUT {
    vec3 FragPos;
    vec3 Normal;
    vec2 TexCoord;
} fs_in;

out vec4 FragColor;


uniform vec3 directionalDir;
uniform vec3 directionalAmbient;
uniform vec3 directionalDiffuse;
uniform vec3 directionalSpecular;
uniform float directionalIntensity;


uniform vec3 spotPos;
uniform vec3 spotDir;
uniform vec3 spotAmbient;
uniform vec3 spotDiffuse;
uniform vec3 spotSpecular;
uniform float spotCutOff;
uniform float spotOuterCutOff;
uniform float spotConstant;
uniform float spotLinear;
uniform float spotQuadratic;
uniform float spotIntensity;


uniform vec3 viewPos;
uniform float ambientIntensity;


const float shininess = 32.0;
const vec3 objectColor = vec3(0.8, 0.8, 0.9);


vec3 calcDirectionalLight(vec3 normal, vec3 viewDir) {
    vec3 lightDir = normalize(-directionalDir);
    

    float diff = max(dot(normal, lightDir), 0.0);
    vec3 diffuse = directionalDiffuse * diff;
    

    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), shininess);
    vec3 specular = directionalSpecular * spec;
    

    vec3 ambient = directionalAmbient * ambientIntensity;
    
    return (ambient + diffuse + specular) * directionalIntensity;
}


vec3 calcSpotLight(vec3 normal, vec3 fragPos, vec3 viewDir) {
    vec3 lightDir = normalize(spotPos - fragPos);
    

    float theta = dot(lightDir, normalize(-spotDir));
    float epsilon = spotCutOff - spotOuterCutOff;
    float intensity = clamp((theta - spotOuterCutOff) / epsilon, 0.0, 1.0);
    

    float distance = length(spotPos - fragPos);
    float attenuation = 1.0 / (spotConstant + spotLinear * distance + spotQuadratic * distance * distance);
    

    float diff = max(dot(normal, lightDir), 0.0);
    vec3 diffuse = spotDiffuse * diff;
    

    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), shininess);
    vec3 specular = spotSpecular * spec;
    

    vec3 ambient = spotAmbient;
    
    return (ambient + diffuse + specular) * intensity * attenuation * spotIntensity;
}

void main() {
    vec3 norm = normalize(fs_in.Normal);
    vec3 viewDir = normalize(viewPos - fs_in.FragPos);
    

    vec3 dirLight = calcDirectionalLight(norm, viewDir);
    

    vec3 spotLight = calcSpotLight(norm, fs_in.FragPos, viewDir);
    
    
    vec3 result = (dirLight + spotLight) * objectColor;
    
    FragColor = vec4(result, 1.0);
}
