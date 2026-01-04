#version 410 core

out vec4 FragColor;
in vec3 TexCoords;

uniform samplerCube skybox;

// ceata usoara
uniform vec3 fogColor = vec3(0.05, 0.07, 0.12);
uniform float skyFogStrength = 0.2; 

void main()
{
    vec3 skyColor = texture(skybox, TexCoords).rgb;

    // dark night tone
    skyColor *= vec3(0.7, 0.75, 0.85);
    skyColor = pow(skyColor, vec3(1.3));

    // ceata foarte usoara
    vec3 finalColor = mix(skyColor, fogColor, skyFogStrength);

    FragColor = vec4(finalColor, 1.0);
}
