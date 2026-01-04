#version 410 core

#define MAX_LIGHTS 100

out vec4 outColor;

in vec3 Normal;
in vec2 TexCoord;
in vec3 FragPosView;
in vec3 FragPosWorld;

uniform sampler2D diffuseTexture;
uniform float pointLightRadius;

// lumina lunii
uniform vec3 lightDir;
uniform vec3 lightColor;

// candelabre 
uniform int numStreetLights;
uniform vec3 streetLightPos[MAX_LIGHTS];
uniform vec3 streetLightDir[MAX_LIGHTS];
uniform float streetLightRadius;
uniform float streetLightIntensity;


// 0 = SOLID, 2 = SMOOTH, 1 = POLIGONAL
uniform int shadingMode;

// ceata
uniform vec3 fogColor = vec3(0.05, 0.07, 0.12);

// variabile faruri masina
uniform bool headlightsOn;
uniform vec3 headlightPos[2];
uniform vec3 headlightDir;

// shadow map
uniform sampler2D shadowMap;
in vec4 FragPosLightSpace;


float ShadowCalculation(vec4 fragPosLightSpace, vec3 N, vec3 Ldir)
{
    // se transforma pozitia in coordonate shadow map
    vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;
    projCoords = projCoords * 0.5 + 0.5;

    // daca suntem in afara shadow map nu e umbra
    if (projCoords.z > 1.0) return 0.0;
    if (projCoords.x < 0.0 || projCoords.x > 1.0 || projCoords.y < 0.0 || projCoords.y > 1.0) return 0.0;

    vec3 n = normalize(N);
    vec3 l = normalize(Ldir);
    float bias = max(0.005* (1.0 - dot(n, l)), 0.001);

    float shadow = 0.0;
    vec2 texelSize = 1.0 / vec2(textureSize(shadowMap, 0));
    float currentDepth = projCoords.z;

    for (int x = -1; x <= 1; x++)
    {
        for (int y = -1; y <= 1; y++)
        {
            float pcfDepth = texture(shadowMap, projCoords.xy + vec2(x, y) * texelSize).r;
            shadow += (currentDepth - bias > pcfDepth) ? 1.0 : 0.0;
        }
    }
    shadow /= 7.0;

    return shadow;
}

void main()
{
    
    vec3 albedo = texture(diffuseTexture, TexCoord).rgb;

    // MODUL SOLID - doar culoare fara luminare
    if (shadingMode == 0){
        outColor = vec4(albedo, 1.0);
        return;
    }
    vec3 N;
     if (shadingMode == 1){
        // MODUL POLIGONAL
        vec3 dFdxPos = dFdx(FragPosView);
        vec3 dFdyPos = dFdy(FragPosView);
        N = normalize(cross(dFdxPos, dFdyPos));
    } else{
        // MODUL SMOOTH 
         N = normalize(Normal);
    }
    vec3 V = normalize(-FragPosView);

    // LUMINA GLOBALA
    vec3 L = normalize(lightDir);

    vec3 ambient = 0.06 * lightColor;
    float diff = max(dot(N, L), 0.0);
    vec3 diffuse = diff * lightColor;

    vec3 R = reflect(-L, N);
    float spec = pow(max(dot(V, R), 0.0), 32.0);
    vec3 specular = 0.1 * spec * lightColor;

    // adaugam si umbrele
    float shadow  = ShadowCalculation(FragPosLightSpace, N, L);
 
    // LUMINA STALPI - SPOTLIGHT
    vec3 streetLighting = vec3(0.0);

    float innerCutoff = cos(radians(25.0));
    float outerCutoff = cos(radians(40.0));

    for (int i = 0; i < numStreetLights; i++) {

        vec3 Lp = streetLightPos[i] - FragPosView;
        float dist = length(Lp);

        if (dist < streetLightRadius) {

            vec3 L = normalize(Lp);
            vec3 D = normalize(streetLightDir[i]);

            float theta = dot(-L, D);
            float epsilon = innerCutoff - outerCutoff;
            float spotIntensity = clamp((theta - outerCutoff) / epsilon, 0.0, 1.0);

            if (spotIntensity > 0.0) {

                float diff = max(dot(N, L), 0.0);

                float attenuation = 1.0 - (dist / streetLightRadius);
                attenuation = pow(attenuation, 3.0);

                vec3 warmColor = vec3(1.0, 0.85, 0.6);

                streetLighting += diff * warmColor *attenuation *  spotIntensity * streetLightIntensity *(1.0 - shadow * 0.3);
        }
    }
}


    // FARURI MASINA
    if (headlightsOn) {
        for (int i = 0; i < 2; i++) {
            vec3 L = normalize(headlightPos[i] - FragPosView); 
            float dist = length(headlightPos[i] - FragPosView);
        
            // directia in care bate farul
            vec3 D = normalize(headlightDir); 
            float theta = dot(-L, D); 
        
            float innerCutoff = cos(radians(10.0));
            float outerCutoff = cos(radians(22.0));
            float epsilon = innerCutoff - outerCutoff;
            float intensity = clamp((theta - outerCutoff) / epsilon, 0.0, 1.0);

            if (theta > outerCutoff) {
                float diff = max(dot(N, L), 0.0);
                float attenuation = 1.0 / (1.0 + 0.001 * dist + 0.0001 * dist * dist);
            
                vec3 color = vec3(1.0, 0.9, 0.8);
                streetLighting += diff * color * attenuation * intensity * 20.0;
             }
         }
    }
    // COMBINARE  
   vec3 globalLight = ambient + (1.0 - shadow) * (diffuse + specular);
    vec3 lighting = (globalLight + streetLighting) * albedo;


    //  CEATA
    float distance = length(FragPosView);
    float fogDist = exp(-0.006 * distance); // pt ceata mai densa
    float height = FragPosView.y;
    float fogHeight = exp(-0.02 * height);
    float fogFactor = fogDist * fogHeight;
    fogFactor = pow(fogFactor, 0.1);
    fogFactor = clamp(fogFactor, 0.0, 1.0);

    vec3 finalColor = mix( lighting,fogColor, (1.0 - fogFactor) * 0.15); 

    //EFECT VIZUAL BECURI
    // efectul de cerculet sters 
    for (int i = 0; i < numStreetLights; i++) {
        float distToLight = length(streetLightPos[i] - FragPosView);
        float glow = 1.0 - smoothstep(0.0, 2.5, distToLight);
        
        if (glow > 0.0) {
            vec3 bulbColor = vec3(1.0, 0.9, 0.5);
            // Mixam finalColor (vec3) cu bulbColor (vec3)
            finalColor = mix(finalColor, bulbColor, glow * 0.5);
        }
    }

    //EFECT VIZUAL PENTRU FARURI MASINA
    if (headlightsOn) {
        for (int i = 0; i < 2; i++) {
            vec3 distVec = headlightPos[i] - FragPosView;
            // Y * 2.5 pentru a strivi si a fi efect lunguiet
            vec3 stretchedDistVec = distVec;
            stretchedDistVec.x *= 2.5; 
        
            float distToHeadlight = length(stretchedDistVec);
       
            float glowFar = 1.0 - smoothstep(0.0, 3.0, distToHeadlight); 
        
            if (glowFar > 0.0) {
                vec3 headlightBulbColor = vec3(1.0, 0.9, 0.5);
                finalColor = mix(finalColor, headlightBulbColor, glowFar * 0.9);
            }
        }
     }
    outColor = vec4(finalColor, 1.0);
}
