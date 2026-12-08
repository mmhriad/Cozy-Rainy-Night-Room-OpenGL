#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "shader.h"
#include "camera.h"
#include "basic_camera.h"
#include "pointLight.h"
#include "spotlight.h"
#include "sphere.h"

#include <iostream>

using namespace std;

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
void processInput(GLFWwindow* window);
void drawCube(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 model, float r, float g, float b);
void drawGlowCube(unsigned int& cubeVAO, Shader& ourShader, glm::mat4 model, float r, float g, float b);
void room(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether);
void bed(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether);
void door(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether);
void windowFrame(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether);
void computerTable(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether);
void chair(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether);
void sideTable(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether);
void tableLamp(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether);
void wardrobe(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether);
void bookshelf(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether);
void openShelf(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether, float posX);
void sofa(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether);
void dressingTable(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether);
void floorMattress(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether);
void ceilingLamp(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether);
void ceilingFan(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether);
void outsideScene(unsigned int& cubeVAO, Shader& lightingShader, Shader& ourShader, glm::mat4 alTogether);
void rain(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether);
void wallStripLight(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether);
void switchBoard(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether);


// settings
const unsigned int SCR_WIDTH = 1920;
const unsigned int SCR_HEIGHT = 1080;

// true  = real full screen, no title bar, exactly 1920x1080  (use for the demo)
// false = an ordinary window you can move and close easily   (use while coding)
bool fullScreen = true;

// modelling transform
float rotateAngle_X = 0.0;
float rotateAngle_Y = 0.0;
float rotateAngle_Z = 0.0;
float rotateAxis_X = 0.0;
float rotateAxis_Y = 0.0;
float rotateAxis_Z = 1.0;
float translate_X = 0.0;
float translate_Y = 0.0;
float translate_Z = 0.0;
float scale_X = 1.0;
float scale_Y = 1.0;
float scale_Z = 1.0;

// door  (0 = closed, 90 = fully open) 
float doorAngle = 0.0f;
bool  doorOpening = false;    // true = swinging open, false = swinging shut
float doorSpeed = 90.0f;      // degrees per second

// switch board : one flag per indoor light
bool light1On = true;    // wall strip
bool light2On = true;    // table lamp
bool light3On = true;    // room centre light
bool light4On = true;    // outside light near the window

// ceiling fan 
float fanAngle = 0.0f;
bool  fanOn = true;
float fanSpeed = 0.0f;         // CURRENT speed, degrees per second (starts stopped)
float fanMaxSpeed = 220.0f;    // top speed it works up to
float fanAccel = 70.0f;        // speeds up by this much each second  -> ~3.1 s to full
float fanDecel = 35.0f;        // slows down by this much each second -> ~6.3 s to stop
// decel is smaller because a real fan just coasts

// rain  (animation comes in step 3)
float rainOffset = 0.0f;
bool  rainOn = true;
float rainSpeed = 3.5f;       // units per second

// camera  (standing INSIDE the room, looking towards +z)
Camera camera(glm::vec3(0.0f, 1.5f, -2.0f));
float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;

float eyeX = 0.0, eyeY = 1.0, eyeZ = 3.0;
float lookAtX = 0.0, lookAtY = 0.0, lookAtZ = 0.0;
glm::vec3 V = glm::vec3(0.0f, 1.0f, 0.0f);
BasicCamera basic_camera(eyeX, eyeY, eyeZ, lookAtX, lookAtY, lookAtZ, V);


// positions of the point lights
// FIXED : light 1 now sits inside the wall strip, light 2 just under the
//         table lamp shade.  Before this they were buried inside solid cubes.
glm::vec3 pointLightPositions[] = {
    glm::vec3(-4.70f,  3.86f,  0.0f),    // 1 : inside the wall strip light
    glm::vec3(-4.55f,  1.05f, -1.70f),   // 2 : just under the table lamp shade
    glm::vec3(0.0f,   3.60f,  0.0f),    // 3 : general room light
    glm::vec3(6.5f,   2.60f,  0.0f)     // 4 : outside, lights the grass near the window
};
PointLight pointlight1(

    pointLightPositions[0].x, pointLightPositions[0].y, pointLightPositions[0].z,  // position
    0.05f, 0.05f, 0.05f,     // ambient
    0.8f, 0.8f, 0.8f,     // diffuse
    1.0f, 1.0f, 1.0f,        // specular
    1.0f,   //k_c
    0.09f,  //k_l
    0.032f, //k_q
    1       // light number
);
PointLight pointlight2(

    pointLightPositions[1].x, pointLightPositions[1].y, pointLightPositions[1].z,  // position
    0.05f, 0.05f, 0.05f,     // ambient
    0.8f, 0.8f, 0.8f,     // diffuse
    1.0f, 1.0f, 1.0f,        // specular
    1.0f,   //k_c
    0.09f,  //k_l
    0.032f, //k_q
    2       // light number
);
PointLight pointlight3(

    pointLightPositions[2].x, pointLightPositions[2].y, pointLightPositions[2].z,  // position
    0.05f, 0.05f, 0.05f,     // ambient
    0.8f, 0.8f, 0.8f,     // diffuse
    1.0f, 1.0f, 1.0f,        // specular
    1.0f,   //k_c
    0.09f,  //k_l
    0.032f, //k_q
    3       // light number
);
PointLight pointlight4(

    pointLightPositions[3].x, pointLightPositions[3].y, pointLightPositions[3].z,  // position
    0.05f, 0.05f, 0.05f,     // ambient
    0.8f, 0.8f, 0.8f,     // diffuse
    1.0f, 1.0f, 1.0f,        // specular
    1.0f,   //k_c
    0.09f,  //k_l
    0.032f, //k_q
    4       // light number
);

// ---- SPOT LIGHT : the ceiling lamp above the bed, shining straight down ----
SpotLight spotlight1(
    -3.45f, 2.95f, 0.0f,     // position : inside the ceiling lamp
    0.0f, -1.0f, 0.0f,      // direction : straight down
    0.06f, 0.05f, 0.03f,     // ambient
    1.00f, 0.85f, 0.55f,     // diffuse : warm light
    0.70f, 0.60f, 0.40f,     // specular
    1.0f,     //k_c
    0.09f,    //k_l
    0.020f,   //k_q
    20.0f,    // inner angle : full brightness inside this
    30.0f,    // outer angle : fades to nothing by here
    1         // spot light number
);
bool spotLightOn = true;

// ---- SPOT LIGHT 2 : the street lamp outside, shining down on the grass ----
SpotLight spotlight2(
    12.0f, 3.35f, 4.5f,      // position : just under the lamp head
    0.0f, -1.0f, 0.0f,      // direction : straight down
    0.05f, 0.05f, 0.04f,     // ambient
    1.00f, 0.92f, 0.70f,     // diffuse : bright white-yellow street light
    0.60f, 0.55f, 0.45f,     // specular
    1.0f,     //k_c
    0.09f,    //k_l
    0.020f,   //k_q
    30.0f,    // inner angle
    45.0f,    // outer angle
    2         // spot light number
);
bool spotLight2On = true;



// light settings
bool pointLightOn = true;
bool ambientToggle = true;
bool diffuseToggle = true;
bool specularToggle = true;


// timing
float deltaTime = 0.0f;    // time between current frame and last frame
float lastFrame = 0.0f;

int main()
{
    // glfw: initialize and configure
    // ------------------------------
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    // glfw window creation
    // --------------------
    // Passing a monitor here makes it REAL full screen.  Passing NULL makes it
    // an ordinary window.  A 1920x1080 *window* does not fit a 1920x1080
    // screen, because the title bar and borders need room too - so for Full HD
    // the monitor has to be handed over.
    GLFWmonitor* monitor = fullScreen ? glfwGetPrimaryMonitor() : NULL;

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "CSE 444: Computer Graphics Laboratory", monitor, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetKeyCallback(window, key_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);

    // tell GLFW to capture our mouse
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // glad: load all OpenGL function pointers
    // ---------------------------------------
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // Make the viewport match the REAL framebuffer.  Windows can shrink a
    // window that does not fit the screen, and the callback below is
    // registered too late to catch that first resize.
    int fbWidth, fbHeight;
    glfwGetFramebufferSize(window, &fbWidth, &fbHeight);
    glViewport(0, 0, fbWidth, fbHeight);

    // configure global opengl state
    // -----------------------------
    glEnable(GL_DEPTH_TEST);

    // build and compile our shader zprogram
    // ------------------------------------
    Shader lightingShader("vertexShaderForPhongShading.vs", "fragmentShaderForPhongShading.fs");
    //Shader lightingShader("vertexShaderForGouraudShading.vs", "fragmentShaderForGouraudShading.fs");
    Shader ourShader("vertexShader.vs", "fragmentShader.fs");

    // set up vertex data (and buffer(s)) and configure vertex attributes
    // ------------------------------------------------------------------

    float cube_vertices[] = {
        // positions      // normals
        0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f,
        1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f,
        1.0f, 1.0f, 0.0f, 0.0f, 0.0f, -1.0f,
        0.0f, 1.0f, 0.0f, 0.0f, 0.0f, -1.0f,

        1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
        1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f,
        1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f,
        1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f,

        0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
        1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
        1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f,
        0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f,

        0.0f, 0.0f, 1.0f, -1.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 1.0f, -1.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, -1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f,

        1.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f,
        1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f,

        0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f,
        1.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f,
        1.0f, 0.0f, 1.0f, 0.0f, -1.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f, -1.0f, 0.0f
    };
    unsigned int cube_indices[] = {
        0, 3, 2,
        2, 1, 0,

        4, 5, 7,
        7, 6, 4,

        8, 9, 10,
        10, 11, 8,

        12, 13, 14,
        14, 15, 12,

        16, 17, 18,
        18, 19, 16,

        20, 21, 22,
        22, 23, 20
    };

    unsigned int cubeVAO, cubeVBO, cubeEBO;
    glGenVertexArrays(1, &cubeVAO);
    glGenBuffers(1, &cubeVBO);
    glGenBuffers(1, &cubeEBO);

    glBindVertexArray(cubeVAO);

    glBindBuffer(GL_ARRAY_BUFFER, cubeVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cube_vertices), cube_vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, cubeEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(cube_indices), cube_indices, GL_STATIC_DRAW);


    // position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // vertex normal attribute
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)12);
    glEnableVertexAttribArray(1);

    // second, configure the light's VAO (VBO stays the same; the vertices are the same for the light object which is also a 3D cube)
    unsigned int lightCubeVAO;
    glGenVertexArrays(1, &lightCubeVAO);
    glBindVertexArray(lightCubeVAO);

    glBindBuffer(GL_ARRAY_BUFFER, cubeVBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, cubeEBO);
    // note that we update the lamp's position attribute's stride to reflect the updated buffer data
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    //Sphere sphere = Sphere();

    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);



    //ourShader.use();
    //lightingShader.use();

    // render loop
    // -----------
    while (!glfwWindowShouldClose(window))
    {
        // per-frame time logic
        // --------------------
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // input
        // -----
        processInput(window);

        // render
        // ------
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // be sure to activate shader when setting uniforms/drawing objects
        lightingShader.use();
        lightingShader.setVec3("viewPos", camera.Position);

        pointlight1.setUpPointLight(lightingShader);
        pointlight2.setUpPointLight(lightingShader);
        pointlight3.setUpPointLight(lightingShader);
        pointlight4.setUpPointLight(lightingShader);
        spotlight1.setUpSpotLight(lightingShader);
        spotlight2.setUpSpotLight(lightingShader);

        // activate shader
        lightingShader.use();

        // pass projection matrix to shader (note that in this case it could change every frame)
        // use the LIVE framebuffer size, so the picture never stretches
        // if the window gets resized
        glfwGetFramebufferSize(window, &fbWidth, &fbHeight);
        float aspect = (fbHeight > 0) ? (float)fbWidth / (float)fbHeight : 1.0f;
        glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), aspect, 0.1f, 100.0f);
        //glm::mat4 projection = glm::ortho(-2.0f, +2.0f, -1.5f, +1.5f, 0.1f, 100.0f);
        lightingShader.setMat4("projection", projection);

        // camera/view transformation
        glm::mat4 view = camera.GetViewMatrix();
        //glm::mat4 view = basic_camera.createViewMatrix();
        lightingShader.setMat4("view", view);

        // ourShader paints the GLOWING objects, so it needs the same camera
        ourShader.use();
        ourShader.setMat4("projection", projection);
        ourShader.setMat4("view", view);
        lightingShader.use();

        // Modelling Transformation
        glm::mat4 identityMatrix = glm::mat4(1.0f); // make sure to initialize matrix to identity matrix first
        glm::mat4 translateMatrix, rotateXMatrix, rotateYMatrix, rotateZMatrix, scaleMatrix, model;
        translateMatrix = glm::translate(identityMatrix, glm::vec3(translate_X, translate_Y, translate_Z));
        rotateXMatrix = glm::rotate(identityMatrix, glm::radians(rotateAngle_X), glm::vec3(1.0f, 0.0f, 0.0f));
        rotateYMatrix = glm::rotate(identityMatrix, glm::radians(rotateAngle_Y), glm::vec3(0.0f, 1.0f, 0.0f));
        rotateZMatrix = glm::rotate(identityMatrix, glm::radians(rotateAngle_Z), glm::vec3(0.0f, 0.0f, 1.0f));
        scaleMatrix = glm::scale(identityMatrix, glm::vec3(scale_X, scale_Y, scale_Z));
        model = translateMatrix * rotateXMatrix * rotateYMatrix * rotateZMatrix * scaleMatrix;
        lightingShader.setMat4("model", model);

        //glBindVertexArray(cubeVAO);
        //glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
        //glDrawArrays(GL_TRIANGLES, 0, 36);

        // ---------------- DRAW EVERYTHING ----------------
        room(cubeVAO, lightingShader, model);
        bed(cubeVAO, lightingShader, model);
        door(cubeVAO, lightingShader, model);
        windowFrame(cubeVAO, lightingShader, model);
        computerTable(cubeVAO, lightingShader, model);
        chair(cubeVAO, lightingShader, model);
        sideTable(cubeVAO, lightingShader, model);
        tableLamp(cubeVAO, lightingShader, model);
        wardrobe(cubeVAO, lightingShader, model);
        bookshelf(cubeVAO, lightingShader, model);
        openShelf(cubeVAO, lightingShader, model, 1.30);
        sofa(cubeVAO, lightingShader, model);
        dressingTable(cubeVAO, lightingShader, model);
        floorMattress(cubeVAO, lightingShader, model);
        ceilingLamp(cubeVAO, lightingShader, model);
        ceilingFan(cubeVAO, lightingShader, model);
        outsideScene(cubeVAO, lightingShader, ourShader, model);
        rain(cubeVAO, lightingShader, model);
        wallStripLight(cubeVAO, lightingShader, model);
        switchBoard(cubeVAO, lightingShader, model);


        //glm::mat4 modelForSphere = glm::mat4(1.0f);
        //modelForSphere = glm::translate(model, glm::vec3(1.5f, 1.2f, 0.5f));
        //sphere.drawSphere(lightingShader, modelForSphere);

        // also draw the lamp object(s)   -- debug markers, kept OFF
        //ourShader.use();
        //ourShader.setMat4("projection", projection);
        //ourShader.setMat4("view", view);

        //glBindVertexArray(lightCubeVAO);
        //for (unsigned int i = 4; i < 8; i++)
        //{
        //    model = glm::mat4(1.0f);
        //    model = glm::translate(model, pointLightPositions[i]);
        //    model = glm::scale(model, glm::vec3(0.2f));
        //    ourShader.setMat4("model", model);
        //    ourShader.setVec3("color", glm::vec3(0.8f, 0.8f, 0.8f));
        //    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
        //}

        // glfw: swap buffers and poll IO events (keys pressed/released, mouse moved etc.)
        // -------------------------------------------------------------------------------
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // optional: de-allocate all resources once they've outlived their purpose:
    // ------------------------------------------------------------------------
    glDeleteVertexArrays(1, &cubeVAO);
    glDeleteVertexArrays(1, &lightCubeVAO);
    glDeleteBuffers(1, &cubeVBO);
    glDeleteBuffers(1, &cubeEBO);

    // glfw: terminate, clearing all previously allocated GLFW resources.
    // ------------------------------------------------------------------
    glfwTerminate();
    return 0;
}

void drawCube(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 model = glm::mat4(1.0f), float r = 1.0f, float g = 1.0f, float b = 1.0f)
{
    lightingShader.use();

    lightingShader.setVec3("material.ambient", glm::vec3(r, g, b));
    lightingShader.setVec3("material.diffuse", glm::vec3(r, g, b));
    lightingShader.setVec3("material.specular", glm::vec3(0.5f, 0.5f, 0.5f));
    lightingShader.setFloat("material.shininess", 32.0f);

    lightingShader.setMat4("model", model);

    glBindVertexArray(cubeVAO);
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
}

// ---------------------------------------------------------------------------
//  Draws a cube that GLOWS.  It uses ourShader, which paints one flat colour
//  and ignores the lighting completely, so the cube stays bright no matter
//  how far it is from any light.  Use it for things that ARE a light source :
//  window panes, bulbs, screens, the street lamp head.
// ---------------------------------------------------------------------------
void drawGlowCube(unsigned int& cubeVAO, Shader& ourShader, glm::mat4 model,
    float r, float g, float b)
{
    ourShader.use();
    ourShader.setMat4("model", model);
    ourShader.setVec3("color", glm::vec3(r, g, b));

    glBindVertexArray(cubeVAO);
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
}
// ---------------------------------------------------------------------------
//  ROOM : floor + 4 walls (ceiling is off for now)
//
//  Room goes from x = -5 to +5 , z = -5 to +5 , floor at y = 0
//  Every part uses the same trick as bed():
//      translate2 = where the part goes
//      scale      = how big the part is
//      translate  = (-0.5, 0, -0.5) centres the cube in X and Z,
//                   but keeps it standing on the floor in Y
// ---------------------------------------------------------------------------
void room(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether)
{
    float roomWidth = 10.0;
    float roomLength = 10.0;
    float wallHeight = 4.5;
    float thickness = 0.1;

    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 translate = glm::mat4(1.0f);
    glm::mat4 translate2 = glm::mat4(1.0f);
    glm::mat4 scale = glm::mat4(1.0f);

    //floor
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(0.0, -thickness, 0.0));
    scale = glm::scale(model, glm::vec3(roomWidth, thickness, roomLength));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.35, 0.35, 0.35);

    //---- wall 1 (far wall, z = +5) is split into 3 pieces to leave a door hole ----
    float doorWidth = 1.4;
    float doorHeight = 2.6;

    //wall 1a : left of the door
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(-(roomWidth / 2 + doorWidth / 2) / 2, 0.0, roomLength / 2));
    scale = glm::scale(model, glm::vec3(roomWidth / 2 - doorWidth / 2, wallHeight, thickness));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.55, 0.55, 0.55);

    //wall 1b : right of the door
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3((roomWidth / 2 + doorWidth / 2) / 2, 0.0, roomLength / 2));
    scale = glm::scale(model, glm::vec3(roomWidth / 2 - doorWidth / 2, wallHeight, thickness));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.55, 0.55, 0.55);

    //wall 1c : above the door
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(0.0, doorHeight, roomLength / 2));
    scale = glm::scale(model, glm::vec3(doorWidth, wallHeight - doorHeight, thickness));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.55, 0.55, 0.55);

    //wall 2  (near wall, z = -5)
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(0.0, 0.0, -roomLength / 2));
    scale = glm::scale(model, glm::vec3(roomWidth, wallHeight, thickness));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.45, 0.45, 0.45);

    //---- wall 3 (x = +5) is split into 4 pieces to leave a window hole ----
    float winFront = 2.0;     // window goes from z = -2 to z = +2
    float sillY = 1.0;        // bottom of the window
    float winTop = 3.2;       // top of the window

    //wall 3a : under the window
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(roomWidth / 2, 0.0, 0.0));
    scale = glm::scale(model, glm::vec3(thickness, sillY, roomLength));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.50, 0.50, 0.50);

    //wall 3b : above the window
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(roomWidth / 2, winTop, 0.0));
    scale = glm::scale(model, glm::vec3(thickness, wallHeight - winTop, roomLength));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.50, 0.50, 0.50);

    //wall 3c : far side of the window
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(roomWidth / 2, sillY, -(roomLength / 2 + winFront) / 2));
    scale = glm::scale(model, glm::vec3(thickness, winTop - sillY, roomLength / 2 - winFront));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.50, 0.50, 0.50);

    //wall 3d : near side of the window
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(roomWidth / 2, sillY, (roomLength / 2 + winFront) / 2));
    scale = glm::scale(model, glm::vec3(thickness, winTop - sillY, roomLength / 2 - winFront));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.50, 0.50, 0.50);

    //wall 4  (x = -5, the bed wall)
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(-roomWidth / 2, 0.0, 0.0));
    scale = glm::scale(model, glm::vec3(thickness, wallHeight, roomLength));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.50, 0.50, 0.50);

    //ceiling  
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(0.0, wallHeight, 0.0));
    scale = glm::scale(model, glm::vec3(roomWidth, thickness, roomLength));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.30, 0.30, 0.30);
}

// ---------------------------------------------------------------------------
//  BED : lies along X, head touching the x = -5 wall
// ---------------------------------------------------------------------------
void bed(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether)
{
    // bed head touches the x = -5 wall, and it is centred on the wall (z = 0)
    // centerX rule :  -4.95 + bedLength / 2
    float centerX = -3.45;
    float centerZ = 0.0;
    float bedLength = 3.0;    // along X
    float bedWidth = 2.4;     // along Z
    float baseHeight = 0.45;

    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 translate = glm::mat4(1.0f);
    glm::mat4 translate2 = glm::mat4(1.0f);
    glm::mat4 scale = glm::mat4(1.0f);

    //base (wooden frame)
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX, 0.0, centerZ));
    scale = glm::scale(model, glm::vec3(bedLength, baseHeight, bedWidth));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.360, 0.220, 0.130);

    //mattress
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX, baseHeight, centerZ));
    scale = glm::scale(model, glm::vec3(bedLength - 0.06, 0.24, bedWidth - 0.06));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.900, 0.880, 0.840);

    //blanket
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX + 0.65, baseHeight + 0.24, centerZ));
    scale = glm::scale(model, glm::vec3(1.70, 0.06, bedWidth - 0.12));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.250, 0.320, 0.550);

    //folded edge of the blanket
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX + 1.40, baseHeight + 0.24, centerZ));
    scale = glm::scale(model, glm::vec3(0.30, 0.12, bedWidth - 0.12));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.360, 0.430, 0.650);

    //pillow 1
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX - 1.05, baseHeight + 0.24, centerZ + 0.50));
    scale = glm::scale(model, glm::vec3(0.60, 0.16, 0.85));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.930, 0.900, 0.820);

    //pillow 2
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX - 1.05, baseHeight + 0.24, centerZ - 0.50));
    scale = glm::scale(model, glm::vec3(0.60, 0.16, 0.85));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.880, 0.850, 0.760);

    //headboard against the wall
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(-4.93, 0.0, centerZ));
    scale = glm::scale(model, glm::vec3(0.12, 1.30, bedWidth));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.300, 0.180, 0.110);
}

// ---------------------------------------------------------------------------
//  DOOR : sits in the hole of the far wall, turns on a hinge
//
//  To rotate around the hinge instead of the centre we do:
//      move to hinge  ->  rotate  ->  move back
//  The knob uses the SAME matrices, so it swings with the door.
// ---------------------------------------------------------------------------
void door(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether)
{
    float doorWidth = 1.4;
    float doorHeight = 2.6;
    float doorThick = 0.08;

    float hingeX = -doorWidth / 2;
    float hingeZ = 5.0;

    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 translate = glm::mat4(1.0f);
    glm::mat4 translate2 = glm::mat4(1.0f);
    glm::mat4 scale = glm::mat4(1.0f);
    glm::mat4 toHinge = glm::mat4(1.0f);
    glm::mat4 rotate = glm::mat4(1.0f);
    glm::mat4 backFromHinge = glm::mat4(1.0f);

    toHinge = glm::translate(glm::mat4(1.0f), glm::vec3(hingeX, 0.0, hingeZ));
    rotate = glm::rotate(glm::mat4(1.0f), glm::radians(doorAngle), glm::vec3(0.0f, 1.0f, 0.0f));
    backFromHinge = glm::translate(glm::mat4(1.0f), glm::vec3(-hingeX, 0.0, -hingeZ));

    //door panel
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(0.0, 0.0, hingeZ));
    scale = glm::scale(model, glm::vec3(doorWidth, doorHeight, doorThick));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * toHinge * rotate * backFromHinge * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.396, 0.239, 0.141);

    //door knob
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(doorWidth / 2 - 0.18, 1.25, hingeZ - 0.09));
    scale = glm::scale(model, glm::vec3(0.09, 0.09, 0.12));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * toHinge * rotate * backFromHinge * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.85, 0.72, 0.25);
}

// ---------------------------------------------------------------------------
//  WINDOW FRAME + GLASS  (sits in the hole of wall 3, x = +5)
// ---------------------------------------------------------------------------
void windowFrame(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether)
{
    float wallX = 5.0;
    float winFront = 2.0;
    float sillY = 1.0;
    float winTop = 3.2;
    float winHeight = winTop - sillY;
    float frameX = wallX - 0.07;

    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 translate = glm::mat4(1.0f);
    glm::mat4 translate2 = glm::mat4(1.0f);
    glm::mat4 scale = glm::mat4(1.0f);

    //bottom bar
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(frameX, sillY, 0.0));
    scale = glm::scale(model, glm::vec3(0.12, 0.10, winFront * 2 + 0.2));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.20, 0.16, 0.13);

    //top bar
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(frameX, winTop - 0.10, 0.0));
    scale = glm::scale(model, glm::vec3(0.12, 0.10, winFront * 2 + 0.2));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.20, 0.16, 0.13);

    //far post
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(frameX, sillY, -winFront));
    scale = glm::scale(model, glm::vec3(0.12, winHeight, 0.12));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.20, 0.16, 0.13);

    //near post
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(frameX, sillY, winFront));
    scale = glm::scale(model, glm::vec3(0.12, winHeight, 0.12));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.20, 0.16, 0.13);

    //middle vertical bar
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(frameX, sillY, 0.0));
    scale = glm::scale(model, glm::vec3(0.10, winHeight, 0.08));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.20, 0.16, 0.13);

    //middle horizontal bar
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(frameX, sillY + winHeight / 2, 0.0));
    scale = glm::scale(model, glm::vec3(0.10, 0.08, winFront * 2));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.20, 0.16, 0.13);

    //window sill
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(wallX - 0.20, sillY - 0.10, 0.0));
    scale = glm::scale(model, glm::vec3(0.40, 0.10, winFront * 2 + 0.3));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.30, 0.22, 0.16);
}

// ---------------------------------------------------------------------------
//  COMPUTER TABLE : against the window wall (x = +5), under the window sill
// ---------------------------------------------------------------------------
void computerTable(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether)
{
    float centerX = 4.45;     // table is pushed to the window wall
    float centerZ = 0.0;      // middle of the wall, same as the window
    float tableDepth = 0.90;  // along X
    float tableLength = 2.60; // along Z
    float topY = 0.80;        // height of the table top

    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 translate = glm::mat4(1.0f);
    glm::mat4 translate2 = glm::mat4(1.0f);
    glm::mat4 scale = glm::mat4(1.0f);

    //table top
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX, topY, centerZ));
    scale = glm::scale(model, glm::vec3(tableDepth, 0.07, tableLength));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.450, 0.290, 0.160);

    //leg 1
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX - 0.35, 0.0, centerZ - 1.20));
    scale = glm::scale(model, glm::vec3(0.08, topY, 0.08));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.330, 0.200, 0.110);

    //leg 2
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX + 0.35, 0.0, centerZ - 1.20));
    scale = glm::scale(model, glm::vec3(0.08, topY, 0.08));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.330, 0.200, 0.110);

    //leg 3
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX - 0.35, 0.0, centerZ + 1.20));
    scale = glm::scale(model, glm::vec3(0.08, topY, 0.08));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.330, 0.200, 0.110);

    //leg 4
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX + 0.35, 0.0, centerZ + 1.20));
    scale = glm::scale(model, glm::vec3(0.08, topY, 0.08));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.330, 0.200, 0.110);

    //drawer box under the table top
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX, 0.30, centerZ - 0.95));
    scale = glm::scale(model, glm::vec3(0.80, 0.50, 0.65));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.400, 0.250, 0.140);

    //drawer handle
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX - 0.42, 0.48, centerZ - 0.95));
    scale = glm::scale(model, glm::vec3(0.05, 0.05, 0.28));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.750, 0.650, 0.300);

    //monitor stand base
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX + 0.15, topY + 0.07, centerZ + 0.30));
    scale = glm::scale(model, glm::vec3(0.35, 0.04, 0.45));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.160, 0.170, 0.200);

    //monitor stand pole
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX + 0.15, topY + 0.11, centerZ + 0.30));
    scale = glm::scale(model, glm::vec3(0.08, 0.32, 0.08));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.160, 0.170, 0.200);

    //monitor back shell
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX + 0.17, topY + 0.40, centerZ + 0.30));
    scale = glm::scale(model, glm::vec3(0.06, 0.62, 1.00));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.130, 0.140, 0.170);

    //monitor screen (faces into the room)
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX + 0.12, topY + 0.45, centerZ + 0.30));
    scale = glm::scale(model, glm::vec3(0.03, 0.52, 0.90));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.250, 0.480, 0.750);

    //keyboard
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX - 0.20, topY + 0.07, centerZ + 0.30));
    scale = glm::scale(model, glm::vec3(0.28, 0.03, 0.80));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.180, 0.190, 0.220);

    //mouse
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX - 0.20, topY + 0.07, centerZ + 0.95));
    scale = glm::scale(model, glm::vec3(0.12, 0.05, 0.18));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.180, 0.190, 0.220);

    //CPU tower on the floor under the table
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX + 0.15, 0.0, centerZ + 1.00));
    scale = glm::scale(model, glm::vec3(0.40, 0.68, 0.22));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.150, 0.160, 0.190);
}

// ---------------------------------------------------------------------------
//  FLOOR RUG : fills the empty floor in front of the bed
//  Three flat layers so it looks like a rug with a border, not one plain box
// ---------------------------------------------------------------------------
void floorMattress(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether)
{
    float centerX = 0.0;      // in front of the bed
    float centerZ = 0.0;      // lined up with the bed
    float rugW = 3.40;        // along X
    float rugL = 3.00;        // along Z

    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 translate = glm::mat4(1.0f);
    glm::mat4 translate2 = glm::mat4(1.0f);
    glm::mat4 scale = glm::mat4(1.0f);

    //outer border, darkest
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX, 0.0, centerZ));
    scale = glm::scale(model, glm::vec3(rugW, 0.03, rugL));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.420, 0.320, 0.280);

    //middle band
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX, 0.03, centerZ));
    scale = glm::scale(model, glm::vec3(rugW - 0.35, 0.02, rugL - 0.35));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.620, 0.520, 0.440);

    //inner part, lightest
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX, 0.05, centerZ));
    scale = glm::scale(model, glm::vec3(rugW - 0.80, 0.02, rugL - 0.80));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.740, 0.660, 0.560);

    //a small pattern square in the middle
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX, 0.07, centerZ));
    scale = glm::scale(model, glm::vec3(1.10, 0.02, 1.10));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.480, 0.380, 0.330);
}

// ---------------------------------------------------------------------------
//  OPEN SHELF UNIT : light wood, open sides, boxes and plants instead of books
//  Looks different from the bookshelf so the wall is not repeated.
// ---------------------------------------------------------------------------
void openShelf(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether, float posX)
{
    float centerX = -3.0;
    float centerZ = -4.65;
    float unitW = 2.00;
    float unitD = 0.50;
    float unitH = 1.90;

    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 translate = glm::mat4(1.0f);
    glm::mat4 translate2 = glm::mat4(1.0f);
    glm::mat4 scale = glm::mat4(1.0f);

    //4 thin vertical posts instead of solid side panels
    float postX[4] = { -0.95f, -0.32f, 0.32f, 0.95f };
    for (int i = 0; i < 4; i++)
    {
        model = glm::mat4(1.0f);
        translate = glm::mat4(1.0f);
        translate2 = glm::mat4(1.0f);
        scale = glm::mat4(1.0f);
        translate2 = glm::translate(model, glm::vec3(centerX + postX[i], 0.0, centerZ));
        scale = glm::scale(model, glm::vec3(0.07, unitH, 0.07));
        translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
        model = alTogether * translate2 * scale * translate;
        drawCube(cubeVAO, lightingShader, model, 0.200, 0.190, 0.180);
    }

    //3 boards, light wood
    for (int i = 0; i < 3; i++)
    {
        model = glm::mat4(1.0f);
        translate = glm::mat4(1.0f);
        translate2 = glm::mat4(1.0f);
        scale = glm::mat4(1.0f);
        translate2 = glm::translate(model, glm::vec3(centerX, i * 0.62, centerZ));
        scale = glm::scale(model, glm::vec3(unitW, 0.07, unitD));
        translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
        model = alTogether * translate2 * scale * translate;
        drawCube(cubeVAO, lightingShader, model, 0.720, 0.560, 0.360);
    }

    //top board, a bit wider so it sticks out
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX, 1.86, centerZ));
    scale = glm::scale(model, glm::vec3(unitW + 0.14, 0.08, unitD + 0.08));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.680, 0.520, 0.330);

    //---- storage boxes on the bottom shelf ----
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX - 0.62, 0.07, centerZ));
    scale = glm::scale(model, glm::vec3(0.52, 0.42, unitD - 0.08));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.300, 0.420, 0.520);

    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX, 0.07, centerZ));
    scale = glm::scale(model, glm::vec3(0.52, 0.42, unitD - 0.08));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.760, 0.620, 0.280);

    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX + 0.62, 0.07, centerZ));
    scale = glm::scale(model, glm::vec3(0.52, 0.42, unitD - 0.08));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.560, 0.330, 0.480);

    //---- middle shelf : a tall plant ----
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX - 0.62, 0.69, centerZ));
    scale = glm::scale(model, glm::vec3(0.26, 0.24, 0.26));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.620, 0.400, 0.260);

    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX - 0.62, 0.93, centerZ));
    scale = glm::scale(model, glm::vec3(0.06, 0.26, 0.06));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.220, 0.400, 0.200);

    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX - 0.70, 1.14, centerZ));
    scale = glm::scale(model, glm::vec3(0.30, 0.16, 0.24));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.170, 0.450, 0.210);

    //---- middle shelf : a clock ----
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX + 0.10, 0.69, centerZ));
    scale = glm::scale(model, glm::vec3(0.34, 0.34, 0.10));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.240, 0.160, 0.110);

    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX + 0.10, 0.73, centerZ - 0.06));
    scale = glm::scale(model, glm::vec3(0.24, 0.24, 0.03));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.920, 0.900, 0.840);

    //---- middle shelf : 3 leaning books ----
    for (int i = 0; i < 3; i++)
    {
        model = glm::mat4(1.0f);
        translate = glm::mat4(1.0f);
        translate2 = glm::mat4(1.0f);
        scale = glm::mat4(1.0f);
        translate2 = glm::translate(model, glm::vec3(centerX + 0.68 + i * 0.13, 0.69, centerZ));
        scale = glm::scale(model, glm::vec3(0.10, 0.40 + i * 0.04, unitD - 0.16));
        translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
        model = alTogether * translate2 * scale * translate;
        drawCube(cubeVAO, lightingShader, model, 0.300 + i * 0.22, 0.480 - i * 0.10, 0.620 - i * 0.18);
    }

    //---- top shelf : picture frame ----
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX - 0.45, 1.31, centerZ));
    scale = glm::scale(model, glm::vec3(0.44, 0.34, 0.06));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.260, 0.170, 0.110);

    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX - 0.45, 1.35, centerZ - 0.04));
    scale = glm::scale(model, glm::vec3(0.34, 0.24, 0.02));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.640, 0.760, 0.820);

    //---- top shelf : small round pot ----
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX + 0.35, 1.31, centerZ));
    scale = glm::scale(model, glm::vec3(0.22, 0.20, 0.22));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.820, 0.780, 0.700);

    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX + 0.35, 1.51, centerZ));
    scale = glm::scale(model, glm::vec3(0.26, 0.20, 0.24));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.200, 0.480, 0.240);

    //---- on top of the unit : a stack of magazines ----
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX - 0.50, 1.94, centerZ));
    scale = glm::scale(model, glm::vec3(0.46, 0.06, 0.32));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.780, 0.360, 0.300);

    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX - 0.50, 2.00, centerZ));
    scale = glm::scale(model, glm::vec3(0.42, 0.06, 0.28));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.320, 0.520, 0.560);
}

// ---------------------------------------------------------------------------
//  CEILING LAMP : hangs above the bed
// ---------------------------------------------------------------------------
void ceilingLamp(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether)
{
    float lampX = -3.45;      // same as the bed centre
    float lampZ = 0.0;
    float ceilY = 4.50;       // the wall height
    float cordLen = 1.10;     // how far it hangs down

    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 translate = glm::mat4(1.0f);
    glm::mat4 translate2 = glm::mat4(1.0f);
    glm::mat4 scale = glm::mat4(1.0f);

    //small plate on the ceiling
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(lampX, ceilY - 0.08, lampZ));
    scale = glm::scale(model, glm::vec3(0.26, 0.08, 0.26));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.200, 0.190, 0.180);

    //hanging cord
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(lampX, ceilY - cordLen, lampZ));
    scale = glm::scale(model, glm::vec3(0.04, cordLen, 0.04));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.150, 0.140, 0.130);

    //shade : top ring (narrow)
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(lampX, ceilY - cordLen + 0.02, lampZ));
    scale = glm::scale(model, glm::vec3(0.30, 0.10, 0.30));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.250, 0.230, 0.210);

    //shade : middle ring
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(lampX, ceilY - cordLen - 0.08, lampZ));
    scale = glm::scale(model, glm::vec3(0.46, 0.10, 0.46));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.270, 0.250, 0.230);

    //shade : bottom ring (widest, opens downward)
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(lampX, ceilY - cordLen - 0.18, lampZ));
    scale = glm::scale(model, glm::vec3(0.62, 0.10, 0.62));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.290, 0.270, 0.250);

    //bulb, hanging just under the shade so the glow is visible
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(lampX, ceilY - cordLen - 0.32, lampZ));
    scale = glm::scale(model, glm::vec3(0.18, 0.20, 0.18));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.980, 0.920, 0.700);
}

// ---------------------------------------------------------------------------
//  WARDROBE : against the z = +5 wall, beside the door
// ---------------------------------------------------------------------------
void wardrobe(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether)
{
    float centerX = -3.0;     // to the left of the door hole
    float centerZ = 4.55;     // pushed to the z = +5 wall
    float wardW = 1.90;       // along X
    float wardD = 0.75;       // along Z
    float wardH = 2.60;       // height

    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 translate = glm::mat4(1.0f);
    glm::mat4 translate2 = glm::mat4(1.0f);
    glm::mat4 scale = glm::mat4(1.0f);

    //main body
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX, 0.10, centerZ));
    scale = glm::scale(model, glm::vec3(wardW, wardH, wardD));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.330, 0.200, 0.115);

    //short legs
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX - 0.80, 0.0, centerZ - 0.28));
    scale = glm::scale(model, glm::vec3(0.12, 0.10, 0.12));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.230, 0.140, 0.080);

    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX + 0.80, 0.0, centerZ - 0.28));
    scale = glm::scale(model, glm::vec3(0.12, 0.10, 0.12));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.230, 0.140, 0.080);

    //left door panel (faces into the room, -z side)
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX - 0.47, 0.18, centerZ - 0.39));
    scale = glm::scale(model, glm::vec3(0.88, 2.40, 0.05));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.420, 0.270, 0.150);

    //right door panel
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX + 0.47, 0.18, centerZ - 0.39));
    scale = glm::scale(model, glm::vec3(0.88, 2.40, 0.05));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.420, 0.270, 0.150);

    //left handle
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX - 0.10, 1.20, centerZ - 0.43));
    scale = glm::scale(model, glm::vec3(0.05, 0.34, 0.05));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.780, 0.680, 0.320);

    //right handle
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX + 0.10, 1.20, centerZ - 0.43));
    scale = glm::scale(model, glm::vec3(0.05, 0.34, 0.05));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.780, 0.680, 0.320);

    //drawer at the bottom
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX, 0.14, centerZ - 0.39));
    scale = glm::scale(model, glm::vec3(1.82, 0.40, 0.06));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.380, 0.240, 0.135);

    //drawer handle
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX, 0.32, centerZ - 0.44));
    scale = glm::scale(model, glm::vec3(0.50, 0.05, 0.05));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.780, 0.680, 0.320);

    //top trim
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX, 2.70, centerZ));
    scale = glm::scale(model, glm::vec3(wardW + 0.10, 0.10, wardD + 0.08));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.280, 0.170, 0.095);
}

// ---------------------------------------------------------------------------
//  RAIN : thin drops falling just outside the window (window wall is x = +5)
//  In step 3 we only increase rainOffset and the whole rain moves.
// ---------------------------------------------------------------------------
void rain(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether)
{
    float fallHeight = 6.0;   // drops fall from y = 6 down to y = 0

    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 translate = glm::mat4(1.0f);
    glm::mat4 translate2 = glm::mat4(1.0f);
    glm::mat4 scale = glm::mat4(1.0f);

    for (int i = 0; i < 70; i++)
    {
        //spread the drops out without using rand(), so they do not flicker
        float dx = 5.6 + fmod(i * 1.37, 5.0);      // x from 5.6 to 10.6
        float dz = -6.0 + fmod(i * 2.13, 12.0);    // z from -6 to 6

        //each drop falls at its own speed
        float speed = 1.0 + fmod(i * 0.41, 0.8);

        //start each drop at a different height
        float start = fmod(i * 0.73, fallHeight);

        //this is the falling part
        float dy = fallHeight - fmod(rainOffset * speed + start, fallHeight);

        //brighter and dimmer drops, so the rain has depth
        float bright = 0.55 + fmod(i * 0.17, 0.35);

        model = glm::mat4(1.0f);
        translate = glm::mat4(1.0f);
        translate2 = glm::mat4(1.0f);
        scale = glm::mat4(1.0f);
        translate2 = glm::translate(model, glm::vec3(dx, dy, dz));
        scale = glm::scale(model, glm::vec3(0.035, 0.45, 0.035));
        translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
        model = alTogether * translate2 * scale * translate;
        drawCube(cubeVAO, lightingShader, model, bright * 0.75, bright * 0.88, bright);
    }
}

// ---------------------------------------------------------------------------
//  OUTSIDE SCENE : green ground -> fence -> distant buildings with lit windows
// ---------------------------------------------------------------------------
void outsideScene(unsigned int& cubeVAO, Shader& lightingShader, Shader& ourShader, glm::mat4 alTogether)
{
    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 translate = glm::mat4(1.0f);
    glm::mat4 translate2 = glm::mat4(1.0f);
    glm::mat4 scale = glm::mat4(1.0f);

    //---- green ground, starts just outside the window wall ----
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(22.6, -0.12, 0.0));
    scale = glm::scale(model, glm::vec3(35.0, 0.10, 44.0));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.180, 0.330, 0.170);

    //a slightly different green patch, so the grass is not one flat colour
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(9.0, 0.0, 1.0));
    scale = glm::scale(model, glm::vec3(7.0, 0.03, 14.0));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.210, 0.380, 0.190);

    //a stone path leading away from the window
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(9.5, 0.03, 0.0));
    scale = glm::scale(model, glm::vec3(8.0, 0.03, 1.40));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.480, 0.460, 0.420);

    //---- wooden fence, standing across the view at x = 14 ----
    float fenceX = 14.0;
    float fenceH = 2.20;

    //fence posts
    for (int i = 0; i < 13; i++)
    {
        float pz = -12.0 + i * 2.0;

        model = glm::mat4(1.0f);
        translate = glm::mat4(1.0f);
        translate2 = glm::mat4(1.0f);
        scale = glm::mat4(1.0f);
        translate2 = glm::translate(model, glm::vec3(fenceX, 0.0, pz));
        scale = glm::scale(model, glm::vec3(0.22, fenceH, 0.22));
        translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
        model = alTogether * translate2 * scale * translate;
        drawCube(cubeVAO, lightingShader, model, 0.330, 0.210, 0.130);
    }

    //vertical fence boards, packed close together
    for (int i = 0; i < 60; i++)
    {
        float pz = -12.0 + i * 0.42;

        model = glm::mat4(1.0f);
        translate = glm::mat4(1.0f);
        translate2 = glm::mat4(1.0f);
        scale = glm::mat4(1.0f);
        translate2 = glm::translate(model, glm::vec3(fenceX, 0.0, pz));
        scale = glm::scale(model, glm::vec3(0.10, fenceH - 0.25, 0.30));
        translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
        model = alTogether * translate2 * scale * translate;
        drawCube(cubeVAO, lightingShader, model, 0.420, 0.280, 0.170);
    }

    //two horizontal rails across the whole fence
    for (int i = 0; i < 2; i++)
    {
        model = glm::mat4(1.0f);
        translate = glm::mat4(1.0f);
        translate2 = glm::mat4(1.0f);
        scale = glm::mat4(1.0f);
        translate2 = glm::translate(model, glm::vec3(fenceX - 0.10, 0.45 + i * 1.10, 0.0));
        scale = glm::scale(model, glm::vec3(0.08, 0.18, 26.0));
        translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
        model = alTogether * translate2 * scale * translate;
        drawCube(cubeVAO, lightingShader, model, 0.300, 0.190, 0.120);
    }

    //top cap rail
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(fenceX, fenceH - 0.22, 0.0));
    scale = glm::scale(model, glm::vec3(0.34, 0.14, 26.0));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.280, 0.175, 0.110);

    //---- bushes along the fence ----
    float bushZ[6] = { -7.5f, -4.0f, -1.0f, 2.5f, 5.5f, 8.5f };
    for (int i = 0; i < 6; i++)
    {
        float bh = 0.70 + (i % 3) * 0.18;

        model = glm::mat4(1.0f);
        translate = glm::mat4(1.0f);
        translate2 = glm::mat4(1.0f);
        scale = glm::mat4(1.0f);
        translate2 = glm::translate(model, glm::vec3(fenceX - 1.10, 0.0, bushZ[i]));
        scale = glm::scale(model, glm::vec3(1.20, bh, 1.20));
        translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
        model = alTogether * translate2 * scale * translate;
        drawCube(cubeVAO, lightingShader, model, 0.130, 0.300, 0.150);

        //a lighter top so the bush is not one flat block
        model = glm::mat4(1.0f);
        translate = glm::mat4(1.0f);
        translate2 = glm::mat4(1.0f);
        scale = glm::mat4(1.0f);
        translate2 = glm::translate(model, glm::vec3(fenceX - 1.10, bh, bushZ[i]));
        scale = glm::scale(model, glm::vec3(0.85, 0.35, 0.85));
        translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
        model = alTogether * translate2 * scale * translate;
        drawCube(cubeVAO, lightingShader, model, 0.170, 0.380, 0.190);
    }

    //---- distant buildings with lit windows ----
    float bx[6] = { 24.0f, 30.0f, 26.0f, 34.0f, 28.5f, 22.0f };
    float bz[6] = { -9.0f,  -2.0f,  6.0f, -6.0f, 12.0f,  9.0f };
    float bh[6] = { 7.0f,  10.0f,  5.5f, 12.0f,  8.0f,  6.0f };
    float bw[6] = { 4.5f,   5.0f,  4.0f,  5.5f,  4.5f,  4.0f };

    for (int i = 0; i < 6; i++)
    {
        //the building block
        model = glm::mat4(1.0f);
        translate = glm::mat4(1.0f);
        translate2 = glm::mat4(1.0f);
        scale = glm::mat4(1.0f);
        translate2 = glm::translate(model, glm::vec3(bx[i], 0.0, bz[i]));
        scale = glm::scale(model, glm::vec3(bw[i], bh[i], bw[i]));
        translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
        model = alTogether * translate2 * scale * translate;
        drawCube(cubeVAO, lightingShader, model, 0.190, 0.200, 0.260);

        //roof slab
        model = glm::mat4(1.0f);
        translate = glm::mat4(1.0f);
        translate2 = glm::mat4(1.0f);
        scale = glm::mat4(1.0f);
        translate2 = glm::translate(model, glm::vec3(bx[i], bh[i], bz[i]));
        scale = glm::scale(model, glm::vec3(bw[i] + 0.40, 0.30, bw[i] + 0.40));
        translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
        model = alTogether * translate2 * scale * translate;
        drawCube(cubeVAO, lightingShader, model, 0.150, 0.160, 0.210);

        //lit windows on the side facing the room
        for (int row = 0; row < 5; row++)
        {
            float wy = 1.20 + row * 1.60;
            if (wy > bh[i] - 1.20) continue;

            for (int col = 0; col < 3; col++)
            {
                //some windows are dark, so it looks alive
                if ((i + row + col) % 4 == 0) continue;

                float wz = bz[i] - 1.30 + col * 1.30;

                //brighter and dimmer windows
                float warm = ((i + row + col) % 3 == 0) ? 1.00f : 0.80f;

                model = glm::mat4(1.0f);
                translate = glm::mat4(1.0f);
                translate2 = glm::mat4(1.0f);
                scale = glm::mat4(1.0f);
                translate2 = glm::translate(model, glm::vec3(bx[i] - bw[i] / 2 - 0.06, wy, wz));
                scale = glm::scale(model, glm::vec3(0.08, 0.70, 0.55));
                translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
                model = alTogether * translate2 * scale * translate;
                // GLOWING : a lit window IS a light source, so it must not be
                // dimmed by distance.  Warm yellow, low blue.
                drawGlowCube(cubeVAO, ourShader, model, warm, warm * 0.80f, warm * 0.34f);
            }
        }
    }

    //---- a street lamp near the fence ----
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(12.0, 0.0, 4.5));
    scale = glm::scale(model, glm::vec3(0.18, 3.40, 0.18));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.160, 0.160, 0.180);

    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(12.0, 3.40, 4.5));
    scale = glm::scale(model, glm::vec3(0.55, 0.30, 0.55));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawGlowCube(cubeVAO, ourShader, model, 1.000, 0.900, 0.600);
}

// ---------------------------------------------------------------------------
//  CEILING FAN : hangs in the middle of the room
//  Only the blades and motor spin, using  move to centre -> rotate -> move back
//  This is the MOVING OBJECT for the project.
// ---------------------------------------------------------------------------
void ceilingFan(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether)
{
    float fanX = 0.0;         // middle of the room
    float fanZ = 0.0;
    float ceilY = 4.50;       // the wall height
    float rodLen = 0.60;      // how far the motor hangs down
    float motorY = ceilY - rodLen;

    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 translate = glm::mat4(1.0f);
    glm::mat4 translate2 = glm::mat4(1.0f);
    glm::mat4 scale = glm::mat4(1.0f);

    //---- these parts do NOT move ----

    //ceiling plate
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(fanX, ceilY - 0.08, fanZ));
    scale = glm::scale(model, glm::vec3(0.40, 0.08, 0.40));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.180, 0.175, 0.170);

    //hanging rod
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(fanX, motorY, fanZ));
    scale = glm::scale(model, glm::vec3(0.10, rodLen, 0.10));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.200, 0.195, 0.190);

    //---- these parts SPIN ----
    glm::mat4 toCenter = glm::translate(glm::mat4(1.0f), glm::vec3(fanX, 0.0, fanZ));
    glm::mat4 spin = glm::rotate(glm::mat4(1.0f), glm::radians(fanAngle), glm::vec3(0.0f, 1.0f, 0.0f));
    glm::mat4 backFromCenter = glm::translate(glm::mat4(1.0f), glm::vec3(-fanX, 0.0, -fanZ));
    glm::mat4 spinAll = alTogether * toCenter * spin * backFromCenter;

    //motor body (spins with the blades)
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(fanX, motorY - 0.22, fanZ));
    scale = glm::scale(model, glm::vec3(0.55, 0.26, 0.55));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = spinAll * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.230, 0.225, 0.215);

    //bottom cap of the motor
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(fanX, motorY - 0.32, fanZ));
    scale = glm::scale(model, glm::vec3(0.30, 0.10, 0.30));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = spinAll * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.300, 0.250, 0.150);

    //---- 4 blades, each turned 90 degrees more than the last ----
    for (int i = 0; i < 4; i++)
    {
        float bladeAngle = i * 90.0f;

        glm::mat4 bladeTurn = glm::rotate(glm::mat4(1.0f), glm::radians(bladeAngle), glm::vec3(0.0f, 1.0f, 0.0f));
        glm::mat4 bladeBase = spinAll * toCenter * bladeTurn * backFromCenter;

        //arm that joins the motor to the blade
        model = glm::mat4(1.0f);
        translate = glm::mat4(1.0f);
        translate2 = glm::mat4(1.0f);
        scale = glm::mat4(1.0f);
        translate2 = glm::translate(model, glm::vec3(fanX + 0.42, motorY - 0.14, fanZ));
        scale = glm::scale(model, glm::vec3(0.34, 0.07, 0.16));
        translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
        model = bladeBase * translate2 * scale * translate;
        drawCube(cubeVAO, lightingShader, model, 0.250, 0.245, 0.235);

        //the blade itself, long and flat
        model = glm::mat4(1.0f);
        translate = glm::mat4(1.0f);
        translate2 = glm::mat4(1.0f);
        scale = glm::mat4(1.0f);
        translate2 = glm::translate(model, glm::vec3(fanX + 1.35, motorY - 0.16, fanZ));
        scale = glm::scale(model, glm::vec3(1.80, 0.05, 0.45));
        translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
        model = bladeBase * translate2 * scale * translate;
        drawCube(cubeVAO, lightingShader, model, 0.420, 0.280, 0.170);
    }
}

// ---------------------------------------------------------------------------
//  WALL STRIP LIGHT : long thin bar on the x = -5 wall, above the bed
//  Point light 1 sits inside it.
// ---------------------------------------------------------------------------
void wallStripLight(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether)
{
    float wallX = -4.88;      // just off the wall face
    float stripY = 3.60;      // height above the bed
    float stripLen = 3.60;    // along Z

    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 translate = glm::mat4(1.0f);
    glm::mat4 translate2 = glm::mat4(1.0f);
    glm::mat4 scale = glm::mat4(1.0f);

    //dark metal housing at the back
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(wallX - 0.04, stripY, 0.0));
    scale = glm::scale(model, glm::vec3(0.10, 0.16, stripLen));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.180, 0.170, 0.160);

    //the glowing bar itself
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(wallX + 0.04, stripY + 0.02, 0.0));
    scale = glm::scale(model, glm::vec3(0.07, 0.12, stripLen - 0.10));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 1.000, 0.930, 0.760);

    //end cap 1
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(wallX, stripY, -stripLen / 2));
    scale = glm::scale(model, glm::vec3(0.14, 0.18, 0.10));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.200, 0.190, 0.180);

    //end cap 2
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(wallX, stripY, stripLen / 2));
    scale = glm::scale(model, glm::vec3(0.14, 0.18, 0.10));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.200, 0.190, 0.180);
}

// ---------------------------------------------------------------------------
//  TABLE LAMP : stands on the side table (top surface is at y = 0.71)
// ---------------------------------------------------------------------------
void tableLamp(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether)
{
    float lampX = -4.55;
    float lampZ = -1.70;
    float baseY = 0.71;      // top surface of the side table

    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 translate = glm::mat4(1.0f);
    glm::mat4 translate2 = glm::mat4(1.0f);
    glm::mat4 scale = glm::mat4(1.0f);

    //wide bottom base
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(lampX, baseY, lampZ));
    scale = glm::scale(model, glm::vec3(0.30, 0.05, 0.30));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.230, 0.150, 0.100);

    //second step of the base
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(lampX, baseY + 0.05, lampZ));
    scale = glm::scale(model, glm::vec3(0.20, 0.05, 0.20));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.230, 0.150, 0.100);

    //thin pole
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(lampX, baseY + 0.10, lampZ));
    scale = glm::scale(model, glm::vec3(0.06, 0.34, 0.06));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.600, 0.520, 0.250);

    //bulb (bright yellow-white, sits inside the shade)
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(lampX, baseY + 0.42, lampZ));
    scale = glm::scale(model, glm::vec3(0.12, 0.14, 0.12));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 1.000, 0.950, 0.750);

    //lamp shade : lower part (wider)
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(lampX, baseY + 0.40, lampZ));
    scale = glm::scale(model, glm::vec3(0.42, 0.10, 0.42));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.950, 0.820, 0.450);

    //lamp shade : middle part
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(lampX, baseY + 0.50, lampZ));
    scale = glm::scale(model, glm::vec3(0.36, 0.10, 0.36));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.930, 0.790, 0.420);

    //lamp shade : top part (narrowest)
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(lampX, baseY + 0.60, lampZ));
    scale = glm::scale(model, glm::vec3(0.30, 0.08, 0.30));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.910, 0.760, 0.400);
}

// ---------------------------------------------------------------------------
//  BOOKSHELF : against the z = -5 wall, with 4 shelves and colourful books
// ---------------------------------------------------------------------------
void bookshelf(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether)
{
    float centerX = 0.0;      // middle of the wall
    float centerZ = -4.65;    // pushed to the z = -5 wall
    float shelfW = 2.40;      // along X
    float shelfD = 0.55;      // along Z
    float shelfH = 2.20;      // height

    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 translate = glm::mat4(1.0f);
    glm::mat4 translate2 = glm::mat4(1.0f);
    glm::mat4 scale = glm::mat4(1.0f);

    //back panel
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX, 0.0, centerZ - 0.24));
    scale = glm::scale(model, glm::vec3(shelfW, shelfH, 0.06));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.260, 0.155, 0.090);

    //left side panel
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX - 1.17, 0.0, centerZ));
    scale = glm::scale(model, glm::vec3(0.06, shelfH, shelfD));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.330, 0.200, 0.115);

    //right side panel
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX + 1.17, 0.0, centerZ));
    scale = glm::scale(model, glm::vec3(0.06, shelfH, shelfD));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.330, 0.200, 0.115);

    //4 horizontal boards : bottom, 2 middle, and the top
    for (int i = 0; i < 4; i++)
    {
        float boardY = i * 0.70;

        model = glm::mat4(1.0f);
        translate = glm::mat4(1.0f);
        translate2 = glm::mat4(1.0f);
        scale = glm::mat4(1.0f);
        translate2 = glm::translate(model, glm::vec3(centerX, boardY, centerZ));
        scale = glm::scale(model, glm::vec3(shelfW - 0.12, 0.06, shelfD));
        translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
        model = alTogether * translate2 * scale * translate;
        drawCube(cubeVAO, lightingShader, model, 0.400, 0.250, 0.140);
    }

    //---- books standing on the shelves ----
    float bookR[6] = { 0.72f, 0.20f, 0.85f, 0.30f, 0.60f, 0.90f };
    float bookG[6] = { 0.25f, 0.45f, 0.62f, 0.55f, 0.30f, 0.85f };
    float bookB[6] = { 0.21f, 0.46f, 0.22f, 0.75f, 0.60f, 0.40f };

    for (int level = 0; level < 3; level++)
    {
        float baseY = level * 0.70 + 0.06;     // top of that board
        float startX = centerX - 1.05;

        for (int i = 0; i < 9; i++)
        {
            int c = (i + level * 2) % 6;
            float bh = 0.44 + ((i + level) % 3) * 0.06;     // height changes
            float bw = 0.09 + ((i * 2 + level) % 3) * 0.02; // width changes

            model = glm::mat4(1.0f);
            translate = glm::mat4(1.0f);
            translate2 = glm::mat4(1.0f);
            scale = glm::mat4(1.0f);
            translate2 = glm::translate(model, glm::vec3(startX + i * 0.14, baseY, centerZ));
            scale = glm::scale(model, glm::vec3(bw, bh, shelfD - 0.14));
            translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
            model = alTogether * translate2 * scale * translate;
            drawCube(cubeVAO, lightingShader, model, bookR[c], bookG[c], bookB[c]);
        }
    }

    //a few books lying flat on the right of the middle shelf
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX + 0.75, 0.76, centerZ));
    scale = glm::scale(model, glm::vec3(0.55, 0.08, 0.38));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.450, 0.300, 0.560);

    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX + 0.75, 0.84, centerZ));
    scale = glm::scale(model, glm::vec3(0.50, 0.08, 0.34));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.250, 0.480, 0.620);

    //small plant pot on the very top
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX + 0.85, 2.16, centerZ));
    scale = glm::scale(model, glm::vec3(0.24, 0.22, 0.24));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.500, 0.290, 0.180);

    //leaves
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX + 0.85, 2.38, centerZ));
    scale = glm::scale(model, glm::vec3(0.30, 0.26, 0.28));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.160, 0.420, 0.200);

    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX + 0.75, 2.56, centerZ + 0.06));
    scale = glm::scale(model, glm::vec3(0.18, 0.20, 0.18));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.190, 0.480, 0.230);
}

// ---------------------------------------------------------------------------
//  SIDE TABLE (nightstand) : beside the bed, against the x = -5 wall
// ---------------------------------------------------------------------------
void sideTable(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether)
{
    float centerX = -4.55;    // pushed to the bed wall
    float centerZ = -1.70;    // just past the edge of the bed
    float tableW = 0.70;      // along X
    float tableL = 0.70;      // along Z
    float topY = 0.65;        // height of the table top

    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 translate = glm::mat4(1.0f);
    glm::mat4 translate2 = glm::mat4(1.0f);
    glm::mat4 scale = glm::mat4(1.0f);

    //table top
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX, topY, centerZ));
    scale = glm::scale(model, glm::vec3(tableW, 0.06, tableL));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.450, 0.290, 0.160);

    //leg 1
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX - 0.28, 0.0, centerZ - 0.28));
    scale = glm::scale(model, glm::vec3(0.07, topY, 0.07));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.330, 0.200, 0.110);

    //leg 2
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX + 0.28, 0.0, centerZ - 0.28));
    scale = glm::scale(model, glm::vec3(0.07, topY, 0.07));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.330, 0.200, 0.110);

    //leg 3
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX - 0.28, 0.0, centerZ + 0.28));
    scale = glm::scale(model, glm::vec3(0.07, topY, 0.07));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.330, 0.200, 0.110);

    //leg 4
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX + 0.28, 0.0, centerZ + 0.28));
    scale = glm::scale(model, glm::vec3(0.07, topY, 0.07));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.330, 0.200, 0.110);

    //drawer
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX, 0.34, centerZ));
    scale = glm::scale(model, glm::vec3(tableW - 0.08, 0.25, tableL - 0.08));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.400, 0.250, 0.140);

    //drawer handle (faces into the room, +x side)
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX + 0.33, 0.46, centerZ));
    scale = glm::scale(model, glm::vec3(0.05, 0.05, 0.26));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.750, 0.650, 0.300);

    //lower shelf
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX, 0.14, centerZ));
    scale = glm::scale(model, glm::vec3(tableW - 0.10, 0.05, tableL - 0.10));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.380, 0.230, 0.130);

    //a book lying on the lower shelf
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX, 0.19, centerZ));
    scale = glm::scale(model, glm::vec3(0.34, 0.06, 0.44));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.700, 0.250, 0.220);
}

// ---------------------------------------------------------------------------
//  CHAIR : in front of the computer table, facing the desk (+x)
// ---------------------------------------------------------------------------
void chair(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether)
{
    float centerX = 3.20;     // in front of the table
    float centerZ = 0.30;     // lined up with the monitor
    float seatW = 0.70;       // along X
    float seatL = 0.70;       // along Z
    float seatY = 0.50;       // height of the seat

    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 translate = glm::mat4(1.0f);
    glm::mat4 translate2 = glm::mat4(1.0f);
    glm::mat4 scale = glm::mat4(1.0f);

    //seat
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX, seatY, centerZ));
    scale = glm::scale(model, glm::vec3(seatW, 0.10, seatL));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.380, 0.240, 0.130);

    //leg 1
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX - 0.28, 0.0, centerZ - 0.28));
    scale = glm::scale(model, glm::vec3(0.07, seatY, 0.07));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.320, 0.200, 0.110);

    //leg 2
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX + 0.28, 0.0, centerZ - 0.28));
    scale = glm::scale(model, glm::vec3(0.07, seatY, 0.07));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.320, 0.200, 0.110);

    //leg 3
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX - 0.28, 0.0, centerZ + 0.28));
    scale = glm::scale(model, glm::vec3(0.07, seatY, 0.07));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.320, 0.200, 0.110);

    //leg 4
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX + 0.28, 0.0, centerZ + 0.28));
    scale = glm::scale(model, glm::vec3(0.07, seatY, 0.07));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.320, 0.200, 0.110);

    //back post 1  (back is on the -x side, away from the desk)
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX - 0.30, seatY, centerZ - 0.28));
    scale = glm::scale(model, glm::vec3(0.07, 0.80, 0.07));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.320, 0.200, 0.110);

    //back post 2
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX - 0.30, seatY, centerZ + 0.28));
    scale = glm::scale(model, glm::vec3(0.07, 0.80, 0.07));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.320, 0.200, 0.110);

    //back rest panel
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX - 0.30, seatY + 0.42, centerZ));
    scale = glm::scale(model, glm::vec3(0.05, 0.32, seatL - 0.04));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.380, 0.240, 0.130);

    //cushion on the seat
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX, seatY + 0.10, centerZ));
    scale = glm::scale(model, glm::vec3(seatW - 0.08, 0.07, seatL - 0.08));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.280, 0.350, 0.560);
}

// ---------------------------------------------------------------------------
//  SOFA : in the corner between the bookshelf and the window wall
// ---------------------------------------------------------------------------
void sofa(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether)
{
    float centerX = 3.30;     // corner near the window wall
    float centerZ = -4.25;    // close to the z = -5 wall
    float sofaW = 2.40;       // along X
    float sofaD = 1.00;       // along Z
    float seatY = 0.38;       // height of the seat cushion

    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 translate = glm::mat4(1.0f);
    glm::mat4 translate2 = glm::mat4(1.0f);
    glm::mat4 scale = glm::mat4(1.0f);

    //base block
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX, 0.12, centerZ));
    scale = glm::scale(model, glm::vec3(sofaW, seatY - 0.12, sofaD));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.210, 0.260, 0.400);

    //short legs
    float legX[4] = { -1.05f, 1.05f, -1.05f, 1.05f };
    float legZ[4] = { -0.40f, -0.40f, 0.40f, 0.40f };
    for (int i = 0; i < 4; i++)
    {
        model = glm::mat4(1.0f);
        translate = glm::mat4(1.0f);
        translate2 = glm::mat4(1.0f);
        scale = glm::mat4(1.0f);
        translate2 = glm::translate(model, glm::vec3(centerX + legX[i], 0.0, centerZ + legZ[i]));
        scale = glm::scale(model, glm::vec3(0.10, 0.12, 0.10));
        translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
        model = alTogether * translate2 * scale * translate;
        drawCube(cubeVAO, lightingShader, model, 0.280, 0.170, 0.100);
    }

    //2 seat cushions
    for (int i = 0; i < 2; i++)
    {
        model = glm::mat4(1.0f);
        translate = glm::mat4(1.0f);
        translate2 = glm::mat4(1.0f);
        scale = glm::mat4(1.0f);
        translate2 = glm::translate(model, glm::vec3(centerX - 0.48 + i * 0.96, seatY, centerZ + 0.06));
        scale = glm::scale(model, glm::vec3(0.92, 0.22, sofaD - 0.28));
        translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
        model = alTogether * translate2 * scale * translate;
        drawCube(cubeVAO, lightingShader, model, 0.320, 0.390, 0.560);
    }

    //back rest (on the -z side, against the wall)
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX, 0.12, centerZ - 0.36));
    scale = glm::scale(model, glm::vec3(sofaW, 0.86, 0.28));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.210, 0.260, 0.400);

    //2 back cushions
    for (int i = 0; i < 2; i++)
    {
        model = glm::mat4(1.0f);
        translate = glm::mat4(1.0f);
        translate2 = glm::mat4(1.0f);
        scale = glm::mat4(1.0f);
        translate2 = glm::translate(model, glm::vec3(centerX - 0.48 + i * 0.96, seatY + 0.20, centerZ - 0.28));
        scale = glm::scale(model, glm::vec3(0.92, 0.50, 0.16));
        translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
        model = alTogether * translate2 * scale * translate;
        drawCube(cubeVAO, lightingShader, model, 0.320, 0.390, 0.560);
    }

    //left arm rest
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX - 1.08, 0.12, centerZ));
    scale = glm::scale(model, glm::vec3(0.26, 0.58, sofaD));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.230, 0.290, 0.440);

    //right arm rest
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX + 1.08, 0.12, centerZ));
    scale = glm::scale(model, glm::vec3(0.26, 0.58, sofaD));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.230, 0.290, 0.440);

    //small pillow on the left, a warm colour so it stands out
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX - 0.62, seatY + 0.22, centerZ - 0.12));
    scale = glm::scale(model, glm::vec3(0.40, 0.36, 0.14));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.800, 0.520, 0.260);

    //small pillow on the right
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX + 0.68, seatY + 0.22, centerZ - 0.12));
    scale = glm::scale(model, glm::vec3(0.38, 0.34, 0.14));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.680, 0.300, 0.300);
}

// ---------------------------------------------------------------------------
//  SWITCH BOARD : on the door wall (z = +5), beside the door
//  Three switches.  Each one turns GREEN when its light is on,
//  and dark RED when it is off, so you can see the state.
//      switch 1 = wall strip light   (key 8)
//      switch 2 = table lamp         (key 9)
//      switch 3 = room centre light  (key 0)
// ---------------------------------------------------------------------------
void switchBoard(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether)
{
    float boardX = 1.30;      // free wall space beside the door
    float boardZ = 4.92;      // just off the z = +5 wall
    float boardY = 1.40;      // normal switch height

    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 translate = glm::mat4(1.0f);
    glm::mat4 translate2 = glm::mat4(1.0f);
    glm::mat4 scale = glm::mat4(1.0f);

    //back plate
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(boardX, boardY, boardZ));
    scale = glm::scale(model, glm::vec3(0.70, 0.45, 0.05));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.880, 0.870, 0.840);

    //thin border so the plate does not look flat
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(boardX, boardY + 0.03, boardZ - 0.02));
    scale = glm::scale(model, glm::vec3(0.62, 0.39, 0.03));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.760, 0.750, 0.720);

    //---- the three switches ----
    for (int i = 0; i < 3; i++)
    {
        float sx = boardX - 0.20 + i * 0.20;

        //pick the colour from the flag of that light
        bool isOn = true;
        if (i == 0) isOn = light1On;
        if (i == 1) isOn = light2On;
        if (i == 2) isOn = spotLightOn;   // 3rd switch = ceiling spot light

        float r = isOn ? 0.20f : 0.55f;
        float g = isOn ? 0.75f : 0.18f;
        float b = isOn ? 0.30f : 0.18f;

        //the rocker button
        model = glm::mat4(1.0f);
        translate = glm::mat4(1.0f);\
        translate2 = glm::mat4(1.0f);
        scale = glm::mat4(1.0f);
        translate2 = glm::translate(model, glm::vec3(sx, boardY + 0.10, boardZ - 0.05));
        scale = glm::scale(model, glm::vec3(0.13, 0.22, 0.04));
        translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
        model = alTogether * translate2 * scale * translate;
        drawCube(cubeVAO, lightingShader, model, r, g, b);

        //small dark slot under each switch, like a label strip
        model = glm::mat4(1.0f);
        translate = glm::mat4(1.0f);
        translate2 = glm::mat4(1.0f);
        scale = glm::mat4(1.0f);
        translate2 = glm::translate(model, glm::vec3(sx, boardY + 0.05, boardZ - 0.05));
        scale = glm::scale(model, glm::vec3(0.13, 0.03, 0.03));
        translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
        model = alTogether * translate2 * scale * translate;
        drawCube(cubeVAO, lightingShader, model, 0.200, 0.190, 0.180);
    }
}

// ---------------------------------------------------------------------------
//  DRESSING TABLE : on the door wall (z = +5), on the window side of the door
// ---------------------------------------------------------------------------
void dressingTable(unsigned int& cubeVAO, Shader& lightingShader, glm::mat4 alTogether)
{
    float centerX = 3.10;     // between the door and the window wall
    float centerZ = 4.60;     // pushed to the z = +5 wall
    float tableW = 1.70;      // along X
    float tableD = 0.60;      // along Z
    float topY = 0.85;        // height of the table top

    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 translate = glm::mat4(1.0f);
    glm::mat4 translate2 = glm::mat4(1.0f);
    glm::mat4 scale = glm::mat4(1.0f);

    //table top
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX, topY, centerZ));
    scale = glm::scale(model, glm::vec3(tableW, 0.07, tableD));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.470, 0.310, 0.180);

    //left drawer block
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX - 0.60, 0.0, centerZ));
    scale = glm::scale(model, glm::vec3(0.48, topY, tableD - 0.04));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.380, 0.240, 0.135);

    //right drawer block
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX + 0.60, 0.0, centerZ));
    scale = glm::scale(model, glm::vec3(0.48, topY, tableD - 0.04));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.380, 0.240, 0.135);

    //3 drawer fronts on the left block (facing into the room, -z)
    for (int i = 0; i < 3; i++)
    {
        model = glm::mat4(1.0f);
        translate = glm::mat4(1.0f);
        translate2 = glm::mat4(1.0f);
        scale = glm::mat4(1.0f);
        translate2 = glm::translate(model, glm::vec3(centerX - 0.60, 0.06 + i * 0.26, centerZ - 0.29));
        scale = glm::scale(model, glm::vec3(0.42, 0.22, 0.05));
        translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
        model = alTogether * translate2 * scale * translate;
        drawCube(cubeVAO, lightingShader, model, 0.520, 0.350, 0.200);

        //handle
        model = glm::mat4(1.0f);
        translate = glm::mat4(1.0f);
        translate2 = glm::mat4(1.0f);
        scale = glm::mat4(1.0f);
        translate2 = glm::translate(model, glm::vec3(centerX - 0.60, 0.14 + i * 0.26, centerZ - 0.33));
        scale = glm::scale(model, glm::vec3(0.22, 0.04, 0.04));
        translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
        model = alTogether * translate2 * scale * translate;
        drawCube(cubeVAO, lightingShader, model, 0.800, 0.700, 0.330);
    }

    //3 drawer fronts on the right block
    for (int i = 0; i < 3; i++)
    {
        model = glm::mat4(1.0f);
        translate = glm::mat4(1.0f);
        translate2 = glm::mat4(1.0f);
        scale = glm::mat4(1.0f);
        translate2 = glm::translate(model, glm::vec3(centerX + 0.60, 0.06 + i * 0.26, centerZ - 0.29));
        scale = glm::scale(model, glm::vec3(0.42, 0.22, 0.05));
        translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
        model = alTogether * translate2 * scale * translate;
        drawCube(cubeVAO, lightingShader, model, 0.520, 0.350, 0.200);

        //handle
        model = glm::mat4(1.0f);
        translate = glm::mat4(1.0f);
        translate2 = glm::mat4(1.0f);
        scale = glm::mat4(1.0f);
        translate2 = glm::translate(model, glm::vec3(centerX + 0.60, 0.14 + i * 0.26, centerZ - 0.33));
        scale = glm::scale(model, glm::vec3(0.22, 0.04, 0.04));
        translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
        model = alTogether * translate2 * scale * translate;
        drawCube(cubeVAO, lightingShader, model, 0.800, 0.700, 0.330);
    }

    //---- mirror ----
    //mirror frame
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX, topY + 0.07, centerZ + 0.16));
    scale = glm::scale(model, glm::vec3(1.10, 1.40, 0.08));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.330, 0.200, 0.115);

    //mirror glass (light grey blue, faces into the room)
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX, topY + 0.15, centerZ + 0.11));
    scale = glm::scale(model, glm::vec3(0.92, 1.22, 0.03));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.700, 0.780, 0.820);

    //---- things on the table top ----
    //jewellery box
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX - 0.58, topY + 0.07, centerZ - 0.08));
    scale = glm::scale(model, glm::vec3(0.30, 0.16, 0.22));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.560, 0.280, 0.400);

    //perfume bottle 1
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX + 0.48, topY + 0.07, centerZ - 0.10));
    scale = glm::scale(model, glm::vec3(0.12, 0.22, 0.12));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.850, 0.720, 0.500);

    //perfume bottle 2, a bit shorter
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX + 0.65, topY + 0.07, centerZ - 0.06));
    scale = glm::scale(model, glm::vec3(0.10, 0.16, 0.10));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.400, 0.620, 0.560);

    //small hair brush
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX - 0.10, topY + 0.07, centerZ - 0.14));
    scale = glm::scale(model, glm::vec3(0.26, 0.05, 0.10));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.300, 0.190, 0.120);

    //---- small stool in front ----
    model = glm::mat4(1.0f);
    translate = glm::mat4(1.0f);
    translate2 = glm::mat4(1.0f);
    scale = glm::mat4(1.0f);
    translate2 = glm::translate(model, glm::vec3(centerX, 0.42, centerZ - 0.95));
    scale = glm::scale(model, glm::vec3(0.62, 0.10, 0.50));
    translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
    model = alTogether * translate2 * scale * translate;
    drawCube(cubeVAO, lightingShader, model, 0.320, 0.390, 0.560);

    //stool legs
    float sx[4] = { -0.24f, 0.24f, -0.24f, 0.24f };
    float sz[4] = { -0.18f, -0.18f, 0.18f, 0.18f };
    for (int i = 0; i < 4; i++)
    {
        model = glm::mat4(1.0f);
        translate = glm::mat4(1.0f);
        translate2 = glm::mat4(1.0f);
        scale = glm::mat4(1.0f);
        translate2 = glm::translate(model, glm::vec3(centerX + sx[i], 0.0, centerZ - 0.95 + sz[i]));
        scale = glm::scale(model, glm::vec3(0.06, 0.42, 0.06));
        translate = glm::translate(model, glm::vec3(-0.5, 0, -0.5));
        model = alTogether * translate2 * scale * translate;
        drawCube(cubeVAO, lightingShader, model, 0.300, 0.190, 0.110);
    }
}
// process all input: query GLFW whether relevant keys are pressed/released this frame and react accordingly
// ---------------------------------------------------------------------------------------------------------
void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        camera.ProcessKeyboard(FORWARD, deltaTime);
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        camera.ProcessKeyboard(BACKWARD, deltaTime);
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        camera.ProcessKeyboard(LEFT, deltaTime);
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        camera.ProcessKeyboard(RIGHT, deltaTime);
    }

    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS)
    {
        if (rotateAxis_X) rotateAngle_X -= 0.1;
        else if (rotateAxis_Y) rotateAngle_Y -= 0.1;
        else rotateAngle_Z -= 0.1;
    }
    if (glfwGetKey(window, GLFW_KEY_I) == GLFW_PRESS) translate_Y += 0.001;
    if (glfwGetKey(window, GLFW_KEY_K) == GLFW_PRESS) translate_Y -= 0.001;
    if (glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS) translate_X += 0.001;
    if (glfwGetKey(window, GLFW_KEY_J) == GLFW_PRESS) translate_X -= 0.001;
    if (glfwGetKey(window, GLFW_KEY_O) == GLFW_PRESS) translate_Z += 0.001;
    if (glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS) translate_Z -= 0.001;
    if (glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS) scale_X += 0.001;
    if (glfwGetKey(window, GLFW_KEY_V) == GLFW_PRESS) scale_X -= 0.001;
    if (glfwGetKey(window, GLFW_KEY_B) == GLFW_PRESS) scale_Y += 0.001;
    if (glfwGetKey(window, GLFW_KEY_N) == GLFW_PRESS) scale_Y -= 0.001;
    if (glfwGetKey(window, GLFW_KEY_M) == GLFW_PRESS) scale_Z += 0.001;
    if (glfwGetKey(window, GLFW_KEY_U) == GLFW_PRESS) scale_Z -= 0.001;

    if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS)
    {
        rotateAngle_X += 0.1;
        rotateAxis_X = 1.0;
        rotateAxis_Y = 0.0;
        rotateAxis_Z = 0.0;
    }
    if (glfwGetKey(window, GLFW_KEY_Y) == GLFW_PRESS)
    {
        rotateAngle_Y += 0.1;
        rotateAxis_X = 0.0;
        rotateAxis_Y = 1.0;
        rotateAxis_Z = 0.0;
    }
    if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS)
    {
        rotateAngle_Z += 0.1;
        rotateAxis_X = 0.0;
        rotateAxis_Y = 0.0;
        rotateAxis_Z = 1.0;
    }

    if (glfwGetKey(window, GLFW_KEY_H) == GLFW_PRESS)
    {
        eyeX += 2.5 * deltaTime;
        basic_camera.changeEye(eyeX, eyeY, eyeZ);
    }
    if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS)
    {
        eyeX -= 2.5 * deltaTime;
        basic_camera.changeEye(eyeX, eyeY, eyeZ);
    }
    if (glfwGetKey(window, GLFW_KEY_T) == GLFW_PRESS)
    {
        eyeZ += 2.5 * deltaTime;
        basic_camera.changeEye(eyeX, eyeY, eyeZ);
    }
    if (glfwGetKey(window, GLFW_KEY_G) == GLFW_PRESS)
    {
        eyeZ -= 2.5 * deltaTime;
        basic_camera.changeEye(eyeX, eyeY, eyeZ);
    }
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
    {
        eyeY += 2.5 * deltaTime;
        basic_camera.changeEye(eyeX, eyeY, eyeZ);
    }
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
    {
        eyeY -= 2.5 * deltaTime;
        basic_camera.changeEye(eyeX, eyeY, eyeZ);
    }

    // ---------------- ANIMATION ----------------
// deltaTime is the seconds since the last frame, so multiplying by it
// keeps the speed the same on a fast computer and a slow one.

// 1. FAN : keeps turning as long as it is on
    // The fan does NOT jump to full speed.  fanSpeed is the speed right now,
    // and it walks towards the target a little bit each frame.
    if (fanOn)
    {
        fanSpeed += fanAccel * deltaTime;                    // winding up
        if (fanSpeed > fanMaxSpeed) fanSpeed = fanMaxSpeed;  // do not overshoot
    }
    else
    {
        fanSpeed -= fanDecel * deltaTime;                    // coasting down
        if (fanSpeed < 0.0f) fanSpeed = 0.0f;                // never go backwards
    }

    // turn the blades by whatever the speed is this frame
    fanAngle += fanSpeed * deltaTime;
    if (fanAngle > 360.0f) fanAngle -= 360.0f;   // keep the number small

    // 2. DOOR : swings towards open or towards shut, then stops
    if (doorOpening && doorAngle < 90.0f)
    {
        doorAngle += doorSpeed * deltaTime;
        if (doorAngle > 90.0f) doorAngle = 90.0f;    // do not overshoot
    }
    if (!doorOpening && doorAngle > 0.0f)
    {
        doorAngle -= doorSpeed * deltaTime;
        if (doorAngle < 0.0f) doorAngle = 0.0f;
    }

    // 3. RAIN : keeps falling.  rain() uses fmod(), so the drops
    //           jump back to the top by themselves.
    if (rainOn)
    {
        rainOffset += rainSpeed * deltaTime;
    }

}

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    // ------------------------------------------------------------------
    //  ALL controls are on the number keys 1 2 3 4 5 6 7 8 9 0
    //
    //    1  all lights on / off (master switch)
    //    2  wall strip light  -> lights 1 + 3 + 4 together
    //    3  table lamp        (point light 2)
    //    4  ceiling spot light      (spot light 1)
    //    5  street lamp spot light  (spot light 2)
    //    8  fan   on / off
    //    9  door  open / close
    //    0  rain  on / off
    //
    //  Every one uses  key == ... && action == GLFW_PRESS
    //  so ONE press gives ONE toggle.
    // ------------------------------------------------------------------

    // ---- 1 : master switch, everything at once ----
    if (key == GLFW_KEY_1 && action == GLFW_PRESS)
    {
        pointLightOn = !pointLightOn;

        // keep each single switch in step with the master
        light1On = pointLightOn;
        light2On = pointLightOn;
        light3On = pointLightOn;
        light4On = pointLightOn;
        spotLightOn = pointLightOn;
        spotLight2On = pointLightOn;

        if (pointLightOn)
        {
            pointlight1.turnOn();
            pointlight2.turnOn();
            pointlight3.turnOn();
            pointlight4.turnOn();
            spotlight1.turnOn();
            spotlight2.turnOn();
        }
        else
        {
            pointlight1.turnOff();
            pointlight2.turnOff();
            pointlight3.turnOff();
            pointlight4.turnOff();
            spotlight1.turnOff();
            spotlight2.turnOff();
        }
    }

    // ---- 2 : THE WALL STRIP SWITCH ----
    //  One switch drives THREE point lights :
    //     light 1 sits inside the strip itself
    //     light 3 is hidden in the middle of the room
    //     light 4 is hidden outside the window
    //  Lights 3 and 4 have no lamp of their own.  Tying them to this one
    //  switch means flicking the strip on lights the WHOLE room at once,
    //  which is faked, but it reads as one big realistic light.
    if (key == GLFW_KEY_2 && action == GLFW_PRESS)
    {
        light1On = !light1On;
        light3On = light1On;    // hidden fill follows the strip
        light4On = light1On;    // hidden fill follows the strip

        if (light1On)
        {
            pointlight1.turnOn();
            pointlight3.turnOn();
            pointlight4.turnOn();
        }
        else
        {
            pointlight1.turnOff();
            pointlight3.turnOff();
            pointlight4.turnOff();
        }
    }

    // ---- 3 : table lamp ----
    if (key == GLFW_KEY_3 && action == GLFW_PRESS)
    {
        light2On = !light2On;
        if (light2On) pointlight2.turnOn();
        else          pointlight2.turnOff();
    }

    // ---- 4 and 5 : the two spot lights ----
    if (key == GLFW_KEY_4 && action == GLFW_PRESS)
    {
        spotLightOn = !spotLightOn;
        if (spotLightOn) spotlight1.turnOn();
        else             spotlight1.turnOff();
    }

    if (key == GLFW_KEY_5 && action == GLFW_PRESS)
    {
        spotLight2On = !spotLight2On;
        if (spotLight2On) spotlight2.turnOn();
        else              spotlight2.turnOff();
    }

    // ---- 8, 9, 0 : the three animations ----
    if (key == GLFW_KEY_8 && action == GLFW_PRESS)
        fanOn = !fanOn;                 // fan winds up / coasts down

    if (key == GLFW_KEY_9 && action == GLFW_PRESS)
        doorOpening = !doorOpening;     // door swings open / shut

    if (key == GLFW_KEY_0 && action == GLFW_PRESS)
        rainOn = !rainOn;               // rain falls / stops
}

// glfw: whenever the window size changed (by OS or user resize) this callback function executes
// ---------------------------------------------------------------------------------------------
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    // make sure the viewport matches the new window dimensions; note that width and
    // height will be significantly larger than specified on retina displays.
    glViewport(0, 0, width, height);
}


// glfw: whenever the mouse moves, this callback is called
// -------------------------------------------------------
void mouse_callback(GLFWwindow* window, double xposIn, double yposIn)
{
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; // reversed since y-coordinates go from bottom to top

    lastX = xpos;
    lastY = ypos;

    camera.ProcessMouseMovement(xoffset, -yoffset);
}

// glfw: whenever the mouse scroll wheel scrolls, this callback is called
// ----------------------------------------------------------------------
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    camera.ProcessMouseScroll(static_cast<float>(yoffset));
}