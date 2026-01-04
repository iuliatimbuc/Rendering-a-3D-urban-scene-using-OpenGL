//
//  main.cpp
//  OpenGL Advances Lighting
//
//  Created by CGIS on 28/11/16.
//  Copyright � 2016 CGIS. All rights reserved.
//

#if defined (__APPLE__)
	#define GLFW_INCLUDE_GLCOREARB
	#define GL_SILENCE_DEPRECATION
#else
	#define GLEW_STATIC
	#include <GL/glew.h>
#endif

#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/matrix_inverse.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Shader.hpp"
#include "Model3D.hpp"
#include "Camera.hpp"
#include "CityGrid.hpp"

#include <iostream>

int glWindowWidth = 800;
int glWindowHeight = 600;
int retina_width, retina_height;
GLFWwindow* glWindow = NULL;

glm::mat4 model;
GLuint modelLoc;
glm::mat4 view;
GLuint viewLoc;
glm::mat4 projection;
GLuint projectionLoc;
glm::mat3 normalMatrix;
GLuint normalMatrixLoc;

glm::vec3 lightDir;
GLuint lightDirLoc;
glm::vec3 lightColor;
GLuint lightColorLoc;

gps::Camera myCamera(
		glm::vec3(-1417.f, 20.f, - 800.f),  
		glm::vec3(0.0f, 1.6f, 99.0f),  
		glm::vec3(0.0f, 1.0f, 0.0f));
float cameraSpeed = 3.f;

bool pressedKeys[1024];
float angleY = 0.0f;

gps::Model3D myModel;
gps::Shader myCustomShader;

//variabile mouse
bool firstMouse = true;
float lastX = glWindowWidth / 2.0f;
float lastY = glWindowHeight / 2.0f;

float yaw = -90.0f;   
float pitch = 0.0f;
float mouseSensitivity = 0.1f;

//variabile masina 
gps::Model3D carModel;
glm::vec3 carPosition(-1400.0f, -10.0f, -870.0f);
float carScale = 20.0f;
float carRotationY = 0.0f; 
float carSpeed = 200.0f;
bool inCar = false;

// variabila faruri
bool headlightsOn = false;

//variabile skybox
GLuint cubemapTexture;
GLuint skyboxVAO, skyboxVBO;
gps::Shader skyboxShader;

//umbre
GLuint shadowFBO;
GLuint shadowMap;
const unsigned int SHADOW_WIDTH = 4096;
const unsigned int SHADOW_HEIGHT = 4096;

gps::Shader shadowShader;
glm::mat4 lightSpaceMatrix;

int shadingMode = 2; 
// pozitionare skybox
float skyboxVertices[] = {      
	-1.0f,  1.0f, -1.0f,
	-1.0f, -1.0f, -1.0f,
	 1.0f, -1.0f, -1.0f,
	 1.0f, -1.0f, -1.0f,
	 1.0f,  1.0f, -1.0f,
	-1.0f,  1.0f, -1.0f,

	-1.0f, -1.0f,  1.0f,
	-1.0f, -1.0f, -1.0f,
	-1.0f,  1.0f, -1.0f,
	-1.0f,  1.0f, -1.0f,
	-1.0f,  1.0f,  1.0f,
	-1.0f, -1.0f,  1.0f,

	 1.0f, -1.0f, -1.0f,
	 1.0f, -1.0f,  1.0f,
	 1.0f,  1.0f,  1.0f,
	 1.0f,  1.0f,  1.0f,
	 1.0f,  1.0f, -1.0f,
	 1.0f, -1.0f, -1.0f,

	-1.0f, -1.0f,  1.0f,
	-1.0f,  1.0f,  1.0f,
	 1.0f,  1.0f,  1.0f,
	 1.0f,  1.0f,  1.0f,
	 1.0f, -1.0f,  1.0f,
	-1.0f, -1.0f,  1.0f,

	-1.0f,  1.0f, -1.0f,
	 1.0f,  1.0f, -1.0f,
	 1.0f,  1.0f,  1.0f,
	 1.0f,  1.0f,  1.0f,
	-1.0f,  1.0f,  1.0f,
	-1.0f,  1.0f, -1.0f,

	-1.0f, -1.0f, -1.0f,
	-1.0f, -1.0f,  1.0f,
	 1.0f, -1.0f, -1.0f,
	 1.0f, -1.0f, -1.0f,
	-1.0f, -1.0f,  1.0f,
	 1.0f, -1.0f,  1.0f
};

// pozitia stalpilor de lumina
std::vector<glm::vec3> chandelierPositions = {

	glm::vec3(586.5, 100 ,-671.6),
	glm::vec3(291.358 , 100 ,-759),
	
	// INTERSECTIA 1
	glm::vec3(55, 100, -790.691),
	glm::vec3(85.5, 100, -669.9),
	glm::vec3(-34.2997, 100, -639.691),
	glm::vec3(-64.0947, 100 ,- 759.283),

	// INTERSECTIA 2
	glm::vec3(-482, 100, -668),
	glm::vec3(-633, 100, -671),
	glm::vec3(-665, 100, -791),
	glm::vec3(-753, 100, -640),
	glm::vec3(-784.806 ,100, - 758.439),

	// INTERSECTIA 3
	glm::vec3(-1355, 100, -671),
	glm::vec3(-1386, 100, -789.5),
	glm::vec3(-1473.89, 100 ,-641.308),
	glm::vec3(-1503.18,100, - 757.891),


	glm::vec3(-1782.89, 100 ,-672.308),
	glm::vec3(-1878.41, 100, - 758.676),

	// INTERSECTIA 4
	glm::vec3(-2090.83, 100, - 670),
	glm::vec3(-2120, 99, -790),
	glm::vec3(-2254, 100 ,-670.308),
	glm::vec3(-2239.7,100, -758),
	glm::vec3(-2374, 100 ,-640.308),
	glm::vec3(-2404, 100, -759.85),

	// INTERSECTIA 5
	glm::vec3(-2598, 100, -672),
	glm::vec3(-2593, 100, -669),
	glm::vec3(-2795.4 , 100, - 670.818),
	glm::vec3(-2826, 100 ,-790.4),
	glm::vec3(-2915,100, -639),
	glm::vec3(-2945.16, 100, - 759.273),

	// INTERSECTIA 6
	glm::vec3(-3181, 100, -670),
	glm::vec3(-3494, 100, -759),
	glm::vec3(-3726, 100, -790),
	glm::vec3(-3843, 100 ,-759),
	glm::vec3(-3813, 100, -640)
};
//variabile intro
bool introMode = true;
float introTime = 0.0f;
float introDuration = 20.0f;  

struct CameraKeyframe {
	glm::vec3 position;
	glm::vec3 target;
	float timePoint;
};

std::vector<CameraKeyframe> cameraPath = {
	{glm::vec3(900.0f, 100.0f, -720.f), glm::vec3(-3600.0f, 50.0f, -720.0f), 0.0f},
	{glm::vec3(-3700.0f, 100.0f, -720.0f), glm::vec3(-3600.0f, 100.0f, -1000.0f), 0.4f},
	{glm::vec3(-3700.0f, 200.0f, -1800.0f), glm::vec3(-1400.0f, 100.0f, -650.0f), 0.6f},
	{glm::vec3(-1500.0f, 100.0f, -1720.0f), glm::vec3(-1400.0f, 50.0f, -700.0f), 0.8f},
	{glm::vec3(-1400.0f, 50.0f, -720.0f), glm::vec3(-1400.0f, 10.0f, -900.0f), 1.0f}
}; 

GLenum glCheckError_(const char *file, int line) {
	GLenum errorCode;
	while ((errorCode = glGetError()) != GL_NO_ERROR)
	{
		std::string error;
		switch (errorCode)
		{
		case GL_INVALID_ENUM:                  error = "INVALID_ENUM"; break;
		case GL_INVALID_VALUE:                 error = "INVALID_VALUE"; break;
		case GL_INVALID_OPERATION:             error = "INVALID_OPERATION"; break;
		case GL_OUT_OF_MEMORY:                 error = "OUT_OF_MEMORY"; break;
		case GL_INVALID_FRAMEBUFFER_OPERATION: error = "INVALID_FRAMEBUFFER_OPERATION"; break;
		}
		std::cout << error << " | " << file << " (" << line << ")" << std::endl;
	}
	return errorCode;
}
#define glCheckError() glCheckError_(__FILE__, __LINE__)

void windowResizeCallback(GLFWwindow* window, int width, int height) {
	fprintf(stdout, "window resized to width: %d , and height: %d\n", width, height);
	//TODO	
	glfwGetFramebufferSize(window, &retina_width, &retina_height);
	glViewport(0, 0, retina_width, retina_height);
}

void keyboardCallback(GLFWwindow* window, int key, int scancode, int action, int mode) {
	if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
		glfwSetWindowShouldClose(window, GL_TRUE);

	if (key >= 0 && key < 1024){
		if (action == GLFW_PRESS)
			pressedKeys[key] = true;
		else if (action == GLFW_RELEASE)
			pressedKeys[key] = false;
	}
	// SKIP INTRO
	if ((pressedKeys[GLFW_KEY_SPACE] || pressedKeys[GLFW_KEY_ENTER]) && introMode) {
		introMode = false;
		introTime = introDuration;

		// scamera la pozitia finala
		myCamera.setPosition(cameraPath.back().position);
		myCamera.setTarget(cameraPath.back().target);

		std::cout << "Intro skipped!" << std::endl;
	}

	if (pressedKeys[GLFW_KEY_1]){
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
		shadingMode = 0;
		std::cout << "Mod: SOLID" << std::endl;
	}
	if (pressedKeys[GLFW_KEY_2]) {
		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
		std::cout << "Mod: WIREFRAME" << std::endl;
	}
	if (pressedKeys[GLFW_KEY_3]) {
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
		shadingMode = 1;
		std::cout << "Mod: POLIGONAL" << std::endl;
	}
	if (pressedKeys[GLFW_KEY_4]) {
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
		shadingMode = 2;
		std::cout << "Mod: SMOOTH" << std::endl;
	}
	if (pressedKeys[GLFW_KEY_L]) {
		headlightsOn = !headlightsOn;
	}
	if (pressedKeys[GLFW_KEY_C]){
		float distanceToCar = glm::distance(myCamera.getPosition(), carPosition);
		if (!inCar && distanceToCar < 100.0f)   // raza de interactiune
			inCar = true;
		else if(inCar) inCar = false;
	}
}

void mouseCallback(GLFWwindow* window, double xpos, double ypos)
{
	if (inCar || introMode)
		return;

	if (firstMouse) {
		lastX = (float)xpos;
		lastY = (float)ypos;
		firstMouse = false;
	}

	float xoffset = (float)xpos - lastX;
	float yoffset = lastY - (float)ypos; 
	lastX = (float)xpos;
	lastY = (float)ypos;

	xoffset *= mouseSensitivity;
	yoffset *= mouseSensitivity;

	yaw += xoffset;
	pitch += yoffset;

	if (pitch > 89.0f) pitch = 89.0f;
	if (pitch < -89.0f) pitch = -89.0f;

	myCamera.rotate(pitch, yaw);   
	view = myCamera.getViewMatrix();
	glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));

	normalMatrix = glm::mat3(glm::inverseTranspose(view * model));
	glUniformMatrix3fv(normalMatrixLoc, 1, GL_FALSE, glm::value_ptr(normalMatrix));

	glUniform3fv(lightDirLoc, 1, glm::value_ptr(glm::inverseTranspose(glm::mat3(view)) * lightDir));
}


void processMovement()
{
	if (introMode) return;
	if (pressedKeys[GLFW_KEY_W]) {
		myCamera.move(gps::MOVE_FORWARD, cameraSpeed);
		view = myCamera.getViewMatrix();
		glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
		normalMatrix = glm::mat3(glm::inverseTranspose(view * model));
		glUniformMatrix3fv(normalMatrixLoc, 1, GL_FALSE, glm::value_ptr(normalMatrix));
		glUniform3fv(lightDirLoc, 1, glm::value_ptr(glm::inverseTranspose(glm::mat3(view)) * lightDir));
	}

	if (pressedKeys[GLFW_KEY_S]) {
		myCamera.move(gps::MOVE_BACKWARD, cameraSpeed);
		view = myCamera.getViewMatrix();
		glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
		normalMatrix = glm::mat3(glm::inverseTranspose(view * model));
		glUniformMatrix3fv(normalMatrixLoc, 1, GL_FALSE, glm::value_ptr(normalMatrix));
		glUniform3fv(lightDirLoc, 1, glm::value_ptr(glm::inverseTranspose(glm::mat3(view)) * lightDir));
	}

	if (pressedKeys[GLFW_KEY_A]) {
		myCamera.move(gps::MOVE_LEFT, cameraSpeed);
		view = myCamera.getViewMatrix();
		glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
		normalMatrix = glm::mat3(glm::inverseTranspose(view * model));
		glUniformMatrix3fv(normalMatrixLoc, 1, GL_FALSE, glm::value_ptr(normalMatrix));
		glUniform3fv(lightDirLoc, 1, glm::value_ptr(glm::inverseTranspose(glm::mat3(view)) * lightDir));
	}

	if (pressedKeys[GLFW_KEY_D]) {
		myCamera.move(gps::MOVE_RIGHT, cameraSpeed);
		view = myCamera.getViewMatrix();
		glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
		normalMatrix = glm::mat3(glm::inverseTranspose(view * model));
		glUniformMatrix3fv(normalMatrixLoc, 1, GL_FALSE, glm::value_ptr(normalMatrix));
		glUniform3fv(lightDirLoc, 1, glm::value_ptr(glm::inverseTranspose(glm::mat3(view)) * lightDir));
	}
}

bool initOpenGLWindow()
{
	if (!glfwInit()) {
		fprintf(stderr, "ERROR: could not start GLFW3\n");
		return false;
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	
	//window scaling for HiDPI displays
	glfwWindowHint(GLFW_SCALE_TO_MONITOR, GLFW_TRUE);

	//for sRBG framebuffer
	glfwWindowHint(GLFW_SRGB_CAPABLE, GLFW_TRUE);

	//for antialising
	glfwWindowHint(GLFW_SAMPLES, 4);

	glWindow = glfwCreateWindow(glWindowWidth, glWindowHeight, "OpenGL Shader Example", NULL, NULL);
	if (!glWindow) {
		fprintf(stderr, "ERROR: could not open window with GLFW3\n");
		glfwTerminate();
		return false;
	}

	glfwSetWindowSizeCallback(glWindow, windowResizeCallback);
	glfwSetKeyCallback(glWindow, keyboardCallback);
	glfwSetCursorPosCallback(glWindow, mouseCallback);
	glfwSetInputMode(glWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	
	glfwMakeContextCurrent(glWindow);

	glfwSwapInterval(1);

#if not defined (__APPLE__)
	// start GLEW extension handler
	glewExperimental = GL_TRUE;
	glewInit();
#endif

	// get version info
	const GLubyte* renderer = glGetString(GL_RENDERER); // get renderer string
	const GLubyte* version = glGetString(GL_VERSION); // version as a string
	printf("Renderer: %s\n", renderer);
	printf("OpenGL version supported %s\n", version);

	//for RETINA display
	glfwGetFramebufferSize(glWindow, &retina_width, &retina_height);

	return true;
}

void initOpenGLState()
{
	glClearColor(0.3f, 0.3f, 0.3f, 1.0);
	glViewport(0, 0, retina_width, retina_height);

	glEnable(GL_DEPTH_TEST); // enable depth-testing
	glDepthFunc(GL_LESS); // depth-testing interprets a smaller value as "closer"
	glEnable(GL_CULL_FACE); // cull face
	glCullFace(GL_BACK); // cull back face
	glFrontFace(GL_CCW); // GL_CCW for counter clock-wise

	glEnable(GL_FRAMEBUFFER_SRGB);
}

void initObjects() {
	myModel.LoadModel("objects/drum/city.obj", "objects/drum/");	
	carModel.LoadModel("objects/car3/lambo.obj", "objects/car3/");
}

void initShaders() {
	myCustomShader.loadShader("shaders/shaderStart.vert", "shaders/shaderStart.frag");
	shadowShader.loadShader("shaders/shadow.vert", "shaders/shadow.frag");
	myCustomShader.useShaderProgram();
}

void initUniforms() {
	GLuint shadingModeLoc = glGetUniformLocation(myCustomShader.shaderProgram, "shadingMode");
	glUniform1i(shadingModeLoc, 1);

	model = glm::mat4(1.0f);
	modelLoc = glGetUniformLocation(myCustomShader.shaderProgram, "model");
	glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

	view = myCamera.getViewMatrix();
	viewLoc = glGetUniformLocation(myCustomShader.shaderProgram, "view");
	glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
	
	normalMatrix = glm::mat3(glm::inverseTranspose(view*model));
	normalMatrixLoc = glGetUniformLocation(myCustomShader.shaderProgram, "normalMatrix");
	glUniformMatrix3fv(normalMatrixLoc, 1, GL_FALSE, glm::value_ptr(normalMatrix));
	
	projection = glm::perspective(glm::radians(45.0f), (float)retina_width / (float)retina_height, 0.1f, 10000.0f);
	projectionLoc = glGetUniformLocation(myCustomShader.shaderProgram, "projection");
	glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));

	//set the light direction (direction towards the light)
	lightDir = glm::normalize(glm::vec3(0.4f, 0.8f, -0.4f));
	lightDirLoc = glGetUniformLocation(myCustomShader.shaderProgram, "lightDir");
	glUniform3fv(lightDirLoc, 1, glm::value_ptr(glm::inverseTranspose(glm::mat3(view)) * lightDir));

	//set light color
	lightColor = glm::vec3(0.15f, 0.18f, 0.25f); // albastru rece
	lightColorLoc = glGetUniformLocation(myCustomShader.shaderProgram, "lightColor");
	glUniform3fv(lightColorLoc, 1, glm::value_ptr(lightColor));

	//textura
	GLint diffuseTextureLoc = glGetUniformLocation(myCustomShader.shaderProgram, "diffuseTexture");
	glUniform1i(diffuseTextureLoc, 0);

}
void initShadowMap()
{
	glGenFramebuffers(1, &shadowFBO);

	glGenTextures(1, &shadowMap);
	glBindTexture(GL_TEXTURE_2D, shadowMap);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT,
		SHADOW_WIDTH, SHADOW_HEIGHT, 0,
		GL_DEPTH_COMPONENT, GL_FLOAT, NULL);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);

	float borderColor[] = { 1.0, 1.0, 1.0, 1.0 };
	glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

	glBindFramebuffer(GL_FRAMEBUFFER, shadowFBO);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT,
		GL_TEXTURE_2D, shadowMap, 0);
	glDrawBuffer(GL_NONE);
	glReadBuffer(GL_NONE);
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
	{
		std::cout << "Shadow FBO NOT complete!" << std::endl;
	}
}
float easeInOutCubic(float t) {
	if (t < 0.5f) {
		return 4.0f * t * t * t;
	}
	else {
		float f = (2.0f * t - 2.0f);
		return 0.5f * f * f * f + 1.0f;
	}
}
glm::vec3 lerp(glm::vec3 a, glm::vec3 b, float t) {
	return a + (b - a) * t;
}

void updateIntroCamera(float deltaTime) {
	if (!introMode) return;

	introTime += deltaTime;

	// normalizam timpul la [0, 1]
	float t = introTime / introDuration;

	if (t >= 1.0f) {
		// intro s a terminat
		introMode = false;
		t = 1.0f;
	}

	// aplicam easing pentru miscare mai cinematica
	float easedT = easeInOutCubic(t);

	// gasim intre care keyframe-uri suntem
	int currentKeyframe = 0;
	for (int i = 0; i < cameraPath.size() - 1; i++) {
		if (easedT >= cameraPath[i].timePoint && easedT <= cameraPath[i + 1].timePoint) {
			currentKeyframe = i;
			break;
		}
	}

	// calculam t local intre cele doua keyframe-uri
	CameraKeyframe& key1 = cameraPath[currentKeyframe];
	CameraKeyframe& key2 = cameraPath[currentKeyframe + 1];

	float localT = (easedT - key1.timePoint) / (key2.timePoint - key1.timePoint);
	localT = glm::clamp(localT, 0.0f, 1.0f);

	// interpolam pozitia si target-ul
	glm::vec3 cameraPos = lerp(key1.position, key2.position, localT);
	glm::vec3 cameraTarget = lerp(key1.target, key2.target, localT);

	// setam camera
	myCamera.setPosition(cameraPos);
	myCamera.setTarget(cameraTarget);
}

float computeDeltaTime()
{
	static float lastTime = glfwGetTime();
	float currentTime = glfwGetTime();
	float deltaTime = currentTime - lastTime;
	lastTime = currentTime;
	return deltaTime;
}
bool carBlocked(glm::vec3 carPos, float rotY)
{
	glm::vec3 forward(sin(glm::radians(rotY)),0.0f,cos(glm::radians(rotY)));
	glm::vec3 right(forward.z,0.0f,-forward.x);

	float frontDist = 45.0f;  
	float sideDist = 10.0f;  

	glm::vec3 front = carPos + forward * frontDist;
	glm::vec3 back = carPos - forward * frontDist;
	glm::vec3 left = carPos - right * sideDist;
	glm::vec3 rightP = carPos + right * sideDist;

	// verificam grid-ul in TOATE
	return isBlocked(front.x, front.z) || isBlocked(back.x, back.z) ||
		isBlocked(left.x, left.z) || isBlocked(rightP.x, rightP.z);
}

void drive(float time) {
	
	glm::vec3 oldCarPos = carPosition;
	glm::vec3 forward = glm::vec3(sin(glm::radians(carRotationY)), 0.0f, cos(glm::radians(carRotationY)));
	glm::vec3 left(-forward.z,0.0f,forward.x);

	if (pressedKeys[GLFW_KEY_UP])
		carPosition += forward * carSpeed * time;

	if (pressedKeys[GLFW_KEY_DOWN])
		carPosition -= forward * carSpeed * time;

	if (pressedKeys[GLFW_KEY_LEFT])
		carRotationY += 90.0f * time;

	if (pressedKeys[GLFW_KEY_RIGHT])
		carRotationY -= 90.0f * time;
			   
	if (carPosition.x <= -3900.0f || carPosition.x >= 1700.0f || carPosition.z <= -2200.0f || carPosition.z >= 6.0f || carBlocked(carPosition, carRotationY))
		carPosition = oldCarPos;

	glm::vec3 cameraPos =
		carPosition
		+ left * -6.f        // spre sofer
		+ forward * -6.f     // spre parbriz
		+ glm::vec3(0.0f, 19.0f, 0.0f); 

	glm::vec3 lookDir = glm::normalize(forward  + left * 0.2f);
	glm::vec3 cameraTarget = cameraPos + lookDir* 10.0f;

	myCamera.setPosition(cameraPos);
	myCamera.setTarget(cameraTarget);
}

void updateCameraAfterCarExit()
{	static bool lastInCar = false;
	if (lastInCar && !inCar){

		myCamera.setPosition(carPosition + glm::vec3(30.0f, 20.0f, 30.0f));
		myCamera.setTarget(carPosition);
		view = myCamera.getViewMatrix();
	}
	lastInCar = inCar;
}

void renderScene()
{
	glm::vec3 lightDirWorld = glm::normalize(glm::vec3(0.4f, -0.8f, -0.4f)); // in jos si diagonal
	glm::vec3 sceneCenter = glm::vec3(-1500.0f, 0.0f, -700.0f);
	glm::vec3 lightPos = sceneCenter - lightDirWorld * 800.0f;
	glm::mat4 lightView = glm::lookAt(lightPos,sceneCenter,glm::vec3(0.0f, 1.0f, 0.0f));

	float orthoSize = 1000.0f; // acopera tot orasul
	glm::mat4 lightProjection = glm::ortho(
		-orthoSize, orthoSize,
		-orthoSize, orthoSize,
		100.0f, 2000.0f 
	);

	lightSpaceMatrix = lightProjection * lightView;


	// GENERARE SHADOW MAP
	glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
	glBindFramebuffer(GL_FRAMEBUFFER, shadowFBO);
	glClear(GL_DEPTH_BUFFER_BIT);
	glCullFace(GL_FRONT);

	shadowShader.useShaderProgram();

	glUniformMatrix4fv( glGetUniformLocation(shadowShader.shaderProgram, "lightSpaceMatrix"),1, GL_FALSE, glm::value_ptr(lightSpaceMatrix));

	// orasul in shadow map
	glm::mat4 cityModelMatrix = glm::mat4(1.0f);
	cityModelMatrix = glm::translate(cityModelMatrix, glm::vec3(0.0f, -10.0f, 0.0f));
	cityModelMatrix = glm::scale(cityModelMatrix, glm::vec3(0.1f));
	glUniformMatrix4fv(glGetUniformLocation(shadowShader.shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(cityModelMatrix));
	myModel.Draw(shadowShader);

	// masina in shadow map
	glm::mat4 carModelMatrix = glm::mat4(1.0f);
	carModelMatrix = glm::translate(carModelMatrix, carPosition);
	carModelMatrix = glm::rotate(carModelMatrix, glm::radians(carRotationY), glm::vec3(0.0f, 1.0f, 0.0f));
	carModelMatrix = glm::scale(carModelMatrix, glm::vec3(carScale));
	glUniformMatrix4fv(glGetUniformLocation(shadowShader.shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(carModelMatrix));
	carModel.Draw(shadowShader);

	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	glCullFace(GL_BACK);

	// RENDER NORMAL CU UMBRE
	glViewport(0, 0, retina_width, retina_height);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	myCustomShader.useShaderProgram();
	glUniform1i(glGetUniformLocation(myCustomShader.shaderProgram, "shadingMode"), shadingMode);

	// trimitem matricea de umbra si activam textura
	glUniformMatrix4fv(glGetUniformLocation(myCustomShader.shaderProgram, "lightSpaceMatrix"), 1, GL_FALSE, glm::value_ptr(lightSpaceMatrix));

	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, shadowMap);
	glUniform1i(glGetUniformLocation(myCustomShader.shaderProgram, "shadowMap"), 1);

	view = myCamera.getViewMatrix();
	glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));

	// lumina globala in view pace
	glUniform3fv(lightDirLoc, 1, glm::value_ptr(glm::inverseTranspose(glm::mat3(view)) * lightDir));

	// city render final
	model = cityModelMatrix;
	glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
	normalMatrix = glm::mat3(glm::inverseTranspose(view * model));
	glUniformMatrix3fv(normalMatrixLoc, 1, GL_FALSE, glm::value_ptr(normalMatrix));

	// stalpi iluminati
	int numLights = (int)chandelierPositions.size();
	if (numLights > 100) numLights = 100;

	glUniform1i(glGetUniformLocation(myCustomShader.shaderProgram, "numStreetLights"), numLights);

	for (int i = 0; i < numLights; i++) {
		glm::vec3 posView = glm::vec3(view * glm::vec4(chandelierPositions[i], 1.0f));
		glm::vec3 dirView = glm::mat3(view) * glm::vec3(0.0f, -1.0f, 0.0f); // in jos

		std::string posName = "streetLightPos[" + std::to_string(i) + "]";
		std::string dirName = "streetLightDir[" + std::to_string(i) + "]";

		glUniform3fv(glGetUniformLocation(myCustomShader.shaderProgram, posName.c_str()), 1, glm::value_ptr(posView));
		glUniform3fv(glGetUniformLocation(myCustomShader.shaderProgram, dirName.c_str()), 1, glm::value_ptr(dirView));
	}

	glUniform1f(glGetUniformLocation(myCustomShader.shaderProgram, "streetLightRadius"), 200.0f);
	glUniform1f(glGetUniformLocation(myCustomShader.shaderProgram, "streetLightIntensity"), 60.0f);


	myModel.Draw(myCustomShader);

	// car render final
	model = carModelMatrix;
	glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
	glm::mat3 carNormalMatrix = glm::mat3(glm::inverseTranspose(view * model));
	glUniformMatrix3fv(normalMatrixLoc, 1, GL_FALSE, glm::value_ptr(carNormalMatrix));

	carModel.Draw(myCustomShader);

	// faruri masina
	if (headlightsOn) {
		glm::vec3 forward = glm::normalize(glm::vec3(sin(glm::radians(carRotationY)), -0.2f, cos(glm::radians(carRotationY))));
		glm::vec3 leftHPos = glm::vec3(carModelMatrix * glm::vec4(-0.8f, 0.5f, 2.1f, 1.0f));
		glm::vec3 rightHPos = glm::vec3(carModelMatrix * glm::vec4(0.8f, 0.5f, 2.1f, 1.0f));

		glUniform1i(glGetUniformLocation(myCustomShader.shaderProgram, "headlightsOn"), 1);
		glUniform3fv(glGetUniformLocation(myCustomShader.shaderProgram, "headlightPos[0]"), 1, glm::value_ptr(glm::vec3(view * glm::vec4(leftHPos, 1.0f))));
		glUniform3fv(glGetUniformLocation(myCustomShader.shaderProgram, "headlightPos[1]"), 1, glm::value_ptr(glm::vec3(view * glm::vec4(rightHPos, 1.0f))));
		glUniform3fv(glGetUniformLocation(myCustomShader.shaderProgram, "headlightDir"), 1, glm::value_ptr(glm::normalize(glm::mat3(view) * forward)));
	}
	else {
		glUniform1i(glGetUniformLocation(myCustomShader.shaderProgram, "headlightsOn"), 0);
	}

	// skybox
	glDepthFunc(GL_LEQUAL);
	skyboxShader.useShaderProgram();
	glm::mat4 skyView = glm::mat4(glm::mat3(myCamera.getViewMatrix()));
	glUniformMatrix4fv(glGetUniformLocation(skyboxShader.shaderProgram, "view"), 1, GL_FALSE, glm::value_ptr(skyView));
	glUniformMatrix4fv(glGetUniformLocation(skyboxShader.shaderProgram, "projection"), 1, GL_FALSE, glm::value_ptr(projection));

	glBindVertexArray(skyboxVAO);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_CUBE_MAP, cubemapTexture);
	glDrawArrays(GL_TRIANGLES, 0, 36);
	glDepthFunc(GL_LESS);
}


void cleanup() {

	glfwDestroyWindow(glWindow);
	//close GL context and any other GLFW resources
	glfwTerminate();
}

GLuint loadCubemap(std::vector<std::string> faces)
{
	GLuint textureID;
	glGenTextures(1, &textureID);
	glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);

	int width, height, nrChannels;
	for (unsigned int i = 0; i < faces.size(); i++)
	{
		unsigned char* data = stbi_load(faces[i].c_str(), &width, &height, &nrChannels, 0);
		if (data)
		{
			glTexImage2D( GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
			stbi_image_free(data);
		}
	}

	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

	return textureID;
}
void initSkybox()
{
	skyboxShader.loadShader("shaders/skybox.vert","shaders/skybox.frag");

	std::vector<std::string> faces = {
		"objects/skybox/nx.png",
		"objects/skybox/px.png",
		"objects/skybox/ny.png",
		"objects/skybox/py.png",
		"objects/skybox/pz.png",
		"objects/skybox/nz.png"
	};

	cubemapTexture = loadCubemap(faces);

	// VAO + VBO
	glGenVertexArrays(1, &skyboxVAO);
	glGenBuffers(1, &skyboxVBO);

	glBindVertexArray(skyboxVAO);
	glBindBuffer(GL_ARRAY_BUFFER, skyboxVBO);
	glBufferData(GL_ARRAY_BUFFER,sizeof(skyboxVertices),skyboxVertices,GL_STATIC_DRAW);

	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE,3 * sizeof(float),(void*)0);

	skyboxShader.useShaderProgram();
	glUniform1i(glGetUniformLocation(skyboxShader.shaderProgram, "skybox"),0);
	glUniform1f(glGetUniformLocation(skyboxShader.shaderProgram, "skyDarkness"),0.35f );
	glUniform1f(glGetUniformLocation(skyboxShader.shaderProgram, "skyFogStrength"),0.2f);
}


int main(int argc, const char * argv[]) {

	if (!initOpenGLWindow()) {
		glfwTerminate();
		return 1;
	}

	initOpenGLState();
	initObjects();
	initShaders();
	initUniforms();
	initShadowMap();
	initCityGrid();
	initSkybox();
	

	while (!glfwWindowShouldClose(glWindow)) {
		float deltaTime = computeDeltaTime();

		if (introMode) {
			updateIntroCamera(deltaTime);
		}
		else {
			if (inCar) {
				drive(deltaTime);
			}
			else {
				processMovement();
			}
			updateCameraAfterCarExit();
		}
		renderScene();

		glfwPollEvents();
		glfwSwapBuffers(glWindow);
	}

	cleanup();

	return 0;
}
