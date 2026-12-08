//
//  spotLight.h
//  A SPOT light : same as a point light, but the light is limited to a cone.
//
//  Two angles control the cone :
//      cutOff       = inner angle, full brightness inside this
//      outerCutOff  = outer angle, light fades down to zero between the two
//
//  The shader compares COSINES instead of angles (it is faster that way),
//  so this class converts the angles with glm::cos(glm::radians(...)).
//
//  lightNumber says which slot in the shader array this light writes to,
//  the same idea as pointLight.h.
//

#ifndef spotLight_h
#define spotLight_h

#include <glad/glad.h>
#include <glm/glm.hpp>
#include "shader.h"

class SpotLight {
public:
    glm::vec3 position;
    glm::vec3 direction;    // which way the cone points
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;
    float k_c;
    float k_l;
    float k_q;
    float cutOff;           // inner angle, in degrees
    float outerCutOff;      // outer angle, in degrees
    int lightNumber;

    SpotLight(float posX, float posY, float posZ,
        float dirX, float dirY, float dirZ,
        float ambR, float ambG, float ambB,
        float diffR, float diffG, float diffB,
        float specR, float specG, float specB,
        float constant, float linear, float quadratic,
        float cut, float outerCut, int num)
    {
        position = glm::vec3(posX, posY, posZ);
        direction = glm::vec3(dirX, dirY, dirZ);
        ambient = glm::vec3(ambR, ambG, ambB);
        diffuse = glm::vec3(diffR, diffG, diffB);
        specular = glm::vec3(specR, specG, specB);
        k_c = constant;
        k_l = linear;
        k_q = quadratic;
        cutOff = cut;
        outerCutOff = outerCut;
        lightNumber = num;
    }

    void setUpSpotLight(Shader& lightingShader)
    {
        lightingShader.use();

        if (lightNumber == 1)
        {
            lightingShader.setVec3("spotLights[0].position", position);
            lightingShader.setVec3("spotLights[0].direction", direction);
            lightingShader.setVec3("spotLights[0].ambient", ambientOn * ambient);
            lightingShader.setVec3("spotLights[0].diffuse", diffuseOn * diffuse);
            lightingShader.setVec3("spotLights[0].specular", specularOn * specular);
            lightingShader.setFloat("spotLights[0].k_c", k_c);
            lightingShader.setFloat("spotLights[0].k_l", k_l);
            lightingShader.setFloat("spotLights[0].k_q", k_q);
            // angles -> cosines, because the shader works with cosines
            lightingShader.setFloat("spotLights[0].cut_off", glm::cos(glm::radians(cutOff)));
            lightingShader.setFloat("spotLights[0].outer_cut_off", glm::cos(glm::radians(outerCutOff)));
        }
        else
        {
            lightingShader.setVec3("spotLights[1].position", position);
            lightingShader.setVec3("spotLights[1].direction", direction);
            lightingShader.setVec3("spotLights[1].ambient", ambientOn * ambient);
            lightingShader.setVec3("spotLights[1].diffuse", diffuseOn * diffuse);
            lightingShader.setVec3("spotLights[1].specular", specularOn * specular);
            lightingShader.setFloat("spotLights[1].k_c", k_c);
            lightingShader.setFloat("spotLights[1].k_l", k_l);
            lightingShader.setFloat("spotLights[1].k_q", k_q);
            lightingShader.setFloat("spotLights[1].cut_off", glm::cos(glm::radians(cutOff)));
            lightingShader.setFloat("spotLights[1].outer_cut_off", glm::cos(glm::radians(outerCutOff)));
        }
    }

    void turnOff()
    {
        ambientOn = 0.0;
        diffuseOn = 0.0;
        specularOn = 0.0;
    }
    void turnOn()
    {
        ambientOn = 1.0;
        diffuseOn = 1.0;
        specularOn = 1.0;
    }

private:
    float ambientOn = 1.0;
    float diffuseOn = 1.0;
    float specularOn = 1.0;
};

#endif /* spotLight_h */