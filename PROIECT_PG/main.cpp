#if defined (__APPLE__)
    #define GLFW_INCLUDE_GLCOREARB
    #define GL_SILENCE_DEPRECATION
#else
    #define GLEW_STATIC
    #include <GL/glew.h>
#endif

#include <GLFW/glfw3.h>

#include <glm/glm.hpp> //core glm functionality
#include <glm/gtc/matrix_transform.hpp> //glm extension for generating common transformation matrices
#include <glm/gtc/matrix_inverse.hpp> //glm extension for computing inverse matrices
#include <glm/gtc/type_ptr.hpp> //glm extension for accessing the internal data structure of glm types
#include <glm/gtc/quaternion.hpp> //cuaternioni (pentru rotatia lina a camerei in turul de prezentare)

#include "Window.h"
#include "Shader.hpp"
#include "Camera.hpp"
#include "Model3D.hpp"
#include "SceneData.hpp"
#include "stb_image.h"  // ca sa citeasca poze 

#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <cstdlib>

 
gps::Window myWindow;
int fbWidth = 1280, fbHeight = 720;   

 
glm::mat4 view;
glm::mat4 projection;

//lumini
bool isNight = false;    
// lumina globale
glm::vec3 lightDir;       
glm::vec3 lightColor;
glm::vec3 ambientColor;

glm::vec3 fogColor;      // culoarea cetii 
float fogDensity;

// lumini locale 
const int MAX_POINT_LIGHTS = 32;                     
const float LANTERN_INTENSITY = 3.0f; //felinar
const float TORCH_INTENSITY = 3.5f;  //TORTE 

// lumina spot reflector 
const glm::vec3 SPOT_POSITION = glm::vec3(0.0f, 8.5f, 26.5f);
const glm::vec3 SPOT_DIRECTION = glm::vec3(0.0f, -0.45f, 1.0f);
const glm::vec3 SPOT_COLOR = glm::vec3(1.0f, 0.85f, 0.6f) * 6.0f;

// camera
// pornim de pe drum, privind spre poarta castelului
gps::Camera myCamera(
    glm::vec3(5.5f, 2.5f, 64.0f),
    glm::vec3(0.5f, 6.5f, 20.0f),
    glm::vec3(0.0f, 1.0f, 0.0f));

const float cameraSpeed = 8.0f;        // metri pe secunda
const float mouseSensitivity = 0.1f;   // grade pe pixel
float deltaTime = 0.0f;                // timpul dintre doua cadre  

GLboolean pressedKeys[1024];


//  moduri de vizualizare
int viewMode = 1;


//   umbre  
const unsigned int SHADOW_SIZE = 4096;   // rezolutia hartii de umbre 
GLuint shadowMapFBO;                     // desenez scena vazuta din soare
GLuint depthMapTexture;                  //  salveaza adancimile
bool shadowsOn = true;   



//vant 
bool windOn = true;
float windStrength = 0.0f;
bool fogOn = false;


// ============================================================ skybox (cerul)
GLuint skyboxVAO, skyboxVBO;
GLuint skyboxDay = 0;     // textura cubemap a cerului de zi
GLuint skyboxNight = 0;   // textura cubemap a cerului de noapte (0 = nu exista inca)


// TUR DE PREZENTARE 
 
struct CameraKeyframe {
    glm::vec3 position; //unde sta camera
    glm::vec3 target; //spre ce se uita
    float seconds; //cat ii ia sa ajunga acolo 
};
std::vector<CameraKeyframe> cameraKeyframes = {
    { glm::vec3( 45.0f, 30.0f, 100.0f), glm::vec3(  0.0f, 5.0f,  10.0f), 5.0f },   // de sus, tot castelul
    { glm::vec3( 14.0f,  6.0f,  62.0f), glm::vec3(  0.0f, 5.0f,  20.0f), 4.0f },   // coboram spre drum
    { glm::vec3( -3.0f,  2.5f,  45.0f), glm::vec3(-10.0f, 0.5f,  37.0f), 4.0f },   // pe langa focul de tabara
    { glm::vec3(  0.0f,  2.5f,  32.0f), glm::vec3(  0.0f, 3.0f,  15.0f), 3.5f },   // in fata portii (se deschide singura)
    { glm::vec3(  0.0f,  2.5f,  15.0f), glm::vec3(  1.5f, 1.5f,   7.0f), 4.0f },   // prin poarta, spre fantana
    { glm::vec3(  9.0f,  3.0f,  13.0f), glm::vec3(-10.0f, 6.0f, -10.0f), 4.0f },   // in curte, spre donjon
    { glm::vec3( 14.0f, 14.0f,  14.0f), glm::vec3(-12.0f, 4.0f, -12.0f), 5.0f },   // ne ridicam deasupra curtii
    { glm::vec3(-30.0f, 40.0f,  70.0f), glm::vec3(  0.0f, 0.0f,   0.0f), 5.0f },   // vedere de ansamblu, apoi o luam de la capat
};

//tur prezentare
bool tourActive = false;    
int currentSegment = 0;          
float segmentProgress = 0.0f;        



//  tunul controlat din tastatura
 
const glm::vec3 TUN_START_POS = glm::vec3(-5.852f, 0.0f, 31.6f);
const float TUN_START_ROT = 180.0f;    // grade: cu teava spre drum
const float TUN_START_SCALE = 1.2f;
glm::vec3 tunPos = TUN_START_POS;      
float tunRotY = TUN_START_ROT;          
float tunScale = TUN_START_SCALE;       


//   coliziuni
// camera e un corp de om 
const float BODY_RADIUS = 0.35f;
const float EYE_HEIGHT = 1.7f;
const float HEAD_ROOM = 0.2f;
bool collisionsEnabled = true;     // tasta C: camera libera  

//grilaj
float portcullisOffset = -2.25f;    
float portcullisTarget = -2.25f;    
const float PORTCULLIS_CLOSED = -2.25f;
const float PORTCULLIS_OPEN = 2.0f; 
const float PORTCULLIS_SPEED = 1.2f;   // metri pe secunda



//   modele
gps::Model3D teren;          // iarba, curtea pavata, drumul
gps::Model3D ziduri;         // zidurile de incinta, turnurile si poarta
gps::Model3D donjon;         // turnul principal (donjonul) cu ferestrele si usa
gps::Model3D casa;           // casa mare din curte
gps::Model3D fantana;        // fantana din curte
gps::Model3D copaci;         // copacii si trunchiul cazut
gps::Model3D stanci;         // stancile si bolovanii
gps::Model3D obiecteCurte;   // butoaie, roti de car, garduri
gps::Model3D copacFrunze;    // copac cu frunze (Poly Haven - Island Tree 01), desenat in mai multe locuri
gps::Model3D leu;            // cap de leu sculptat (Poly Haven - Lion Head), la intrari
gps::Model3D cufar;          // cufarul cu comoara (Poly Haven - Treasure Chest)
gps::Model3D cufarCapac;     // capacul cufarului: model separat, ca sa se poata deschide
gps::Model3D pod;            // o bucata de pod de lemn (Poly Haven - Modular Wooden Pier), repetata
gps::Model3D apa;            // lacul de sub pod (un simplu dreptunghi)

// decorul (Poly Haven, CC0): fiecare model in folderul lui, pozitiile sunt in SceneData.hpp
gps::Model3D usaDonjon;      // usa noua a donjonului
gps::Model3D scut;           // scut (desenat de 4 ori)
gps::Model3D butoaie;        // grup de butoaie
gps::Model3D butoiVin;       // butoi de vin (desenat de 2 ori)
gps::Model3D lada;           // lada mica (desenata de 3 ori)
gps::Model3D ladaMare;       // lada mare
gps::Model3D banca;          // banca
gps::Model3D masa;           // masa de lemn
gps::Model3D galeata;        // galeata (desenata de 3 ori)
gps::Model3D buturuga;       // buturuga
gps::Model3D topor;          // toporul infipt in buturuga

// plantele de pe iarba
gps::Model3D floareGalbena;
gps::Model3D floarePortocalie;
gps::Model3D macris;
gps::Model3D feriga;
gps::Model3D tufis;
// sala de banchet
gps::Model3D sala;           // facuta de mine in Blender (podea, stalpi, grinzi, acoperis)
gps::Model3D masaMica;       // o bucata de masa; masa lunga = 4 bucati
gps::Model3D scaun;          // scaun gotic cu spatar inalt
gps::Model3D canapea;        // canapea chinezeasca
gps::Model3D candelabru;
gps::Model3D pocal;
gps::Model3D policandru;
gps::Model3D farfurie;
gps::Model3D mar;
gps::Model3D ceapa;
gps::Model3D cartof;
gps::Model3D castron;
gps::Model3D tocator;
gps::Model3D cutieBranza;
gps::Model3D cana;
// afara
gps::Model3D gradina;        // gardul si straturile (facute de mine)
gps::Model3D varza;          // facuta de mine in Blender
gps::Model3D salata;         // facuta de mine in Blender
gps::Model3D cosMere;        // cos cu mere ("cos" singur e deja functia cosinus din C++)
gps::Model3D lac;            // o elipsa de apa, refolosita pentru toate lacurile
// curtea de antrenament (Quaternius, CC0)
gps::Model3D rastel, scutRotund, manechin, armura, armuraPiele, tinta, sabie, sulita;
// ferma (Quaternius, CC0)
gps::Model3D hambar, caruta, carutaPiata, cotet, snop, gard;
// brazi (Quaternius, CC0)
gps::Model3D brad, brad2;
// biblioteca, verdeata, tron, poteca (Poly Haven, CC0)
gps::Model3D dragon;   // dragonul negru de pe stanca
bool hasDragon = false;
gps::Model3D raftCarti, carti, fotoliu, masaRotunda, bust, statuie, ghiveci, jardiniera, podium, poteca, sfesnic;
gps::Model3D felinare;       // felinarele si tortele // tot ce e static: ziduri, turnuri, donjon, casa, copaci, stanci, felinare
gps::Model3D grilaj;   // grilajul portii (va fi animat)
gps::Model3D tun;      // tunul (desenat de 3 ori, in pozitii diferite)
gps::Model3D steag;    // panza unui steag (desenata pe 5 turnuri)
gps::Model3D foc;      // vatra de piatra a focului de tabara (Poly Haven, Stone Fire Pit)



//   shadere
gps::Shader myBasicShader;
gps::Shader depthMapShader;   //  harta de umbre
gps::Shader particleShader;   // foc
gps::Shader skyboxShader;     //  cer


//   focul de tabara
 
// vatra are centrul la jumatatea inaltimii, deci o ridicam cu 0.19 m ca sa stea pe iarba
const glm::vec3 FIRE_POS = glm::vec3(-10.0f, 0.0f, 37.0f);
const float FIRE_PIT_LIFT = 0.19f; //desenez vatra
const glm::vec3 FIRE_LIGHT_COLOR = glm::vec3(1.0f, 0.5f, 0.15f) * 5.0f; //pentru lumins focului
const int FIRE_LIGHT_INDEX = scene::NUM_LANTERNS + scene::NUM_TORCHES;   // dupa felinare si torte


// lumina fantana 
const glm::vec3 WELL_LIGHT_POS = glm::vec3(1.5f, 2.6f, 7.0f);           
const glm::vec3 WELL_LIGHT_COLOR = glm::vec3(0.3f, 0.6f, 1.0f) * 4.0f;  
const int WELL_LIGHT_INDEX = FIRE_LIGHT_INDEX + 1;                       
bool wellLightOn = true;        //sting aprind cu L                                          

 
// copacii cu frunze 
struct LeafTree {
    glm::vec3 position;
    float rotationY;
    float scale;
};
const LeafTree LEAF_TREES[] = {
    { glm::vec3(-17.0f, -0.10f,  44.0f), 117.0f, 1.79f },   // langa focul de tabara
    { glm::vec3( 15.0f, -0.10f,  40.0f), 234.0f, 1.74f },   // de cealalta parte a drumului
    { glm::vec3(-20.0f,  0.36f,  62.0f), 193.0f, 1.92f },   // de-a lungul drumului
    { glm::vec3( 18.0f,  0.04f,  66.0f),  21.0f, 2.00f },
    { glm::vec3(-14.0f,  3.90f,  88.0f),  13.0f, 1.96f },
    { glm::vec3( 16.0f, -0.87f,  95.0f),  25.0f, 1.75f },
    { glm::vec3(-30.0f, -0.10f,  24.0f), 153.0f, 2.20f },   // in fata zidului de vest
    { glm::vec3( 28.0f, -0.10f,  34.0f),  45.0f, 1.83f },   // in fata zidului de est
    { glm::vec3(-24.0f,  8.44f, 104.0f), 226.0f, 2.27f },   // pe dealuri, departe
    { glm::vec3( 26.0f,  6.19f, 118.0f), 208.0f, 1.94f },
    { glm::vec3( 32.0f, -0.10f,  45.0f),  40.0f, 1.90f },   // langa lacul de est
    { glm::vec3( 47.0f,  0.12f,  46.0f), 160.0f, 2.00f },
    { glm::vec3(-50.0f, -0.06f,  28.0f),  80.0f, 1.85f },   // langa lacul de vest
    { glm::vec3(-36.0f, -0.10f,  34.0f), 300.0f, 2.10f },
    { glm::vec3( 70.0f,  1.67f,  66.0f), 130.0f, 2.05f },   // langa lacul departat
    { glm::vec3(-62.0f,  3.49f,  58.0f), 250.0f, 2.15f },   // pe dealuri
    { glm::vec3( 62.0f,  7.29f,  92.0f),  95.0f, 2.00f },
};
const int NUM_LEAF_TREES = sizeof(LEAF_TREES) / sizeof(LEAF_TREES[0]);

// capetele de leu: de o parte si de alta a portii si a usii donjonului
const glm::vec3 LIONS[] = {
    glm::vec3(-5.2f, 5.0f, 25.45f), glm::vec3(5.2f, 5.0f, 25.45f),    // poarta, spre drum
    glm::vec3(-12.6f, 2.6f, -3.77f), glm::vec3(-7.4f, 2.6f, -3.77f),  // usa donjonului, lipiti de zid (peretele e la z = -4)
};
const int NUM_LIONS = sizeof(LIONS) / sizeof(LIONS[0]);
const float LION_SCALE = 2.5f;

// cufarul cu comoara, in curte, in fata cazarmei
const glm::vec3 CHEST_POS = glm::vec3(9.0f, 0.0f, -4.6f);
const float CHEST_ROT = 0.0f;                                   // cu fata (si lacatul) spre curte
const float CHEST_SCALE = 1.3f;
const glm::vec3 CHEST_HINGE = glm::vec3(0.0f, 0.42f, -0.24f);   // balamaua capacului (spate, sus), in coordonatele cufarului
const float CHEST_OPEN_ANGLE = 105.0f;
float chestAngle = 0.0f;     // cat de deschis e capacul acum (grade)
float chestTarget = 0.0f;    // unde vrem sa ajunga (tasta O)

// podul de lemn: traverseaza albia seaca din vest, in fundal
const glm::vec3 BRIDGE_START = glm::vec3(-126.0f, 2.0f, 62.5f);   // inceputul podului (nivelul podelei)
const float BRIDGE_SEGMENT_LENGTH = 3.39f;
const int BRIDGE_SEGMENTS = 15;

// foc particula
struct Particle {
    glm::vec3 position;
    glm::vec3 velocity;
    float age;        // de cat timp traieste 
    float lifetime;   // cat traieste in total
    float size;       // marimea la nastere
    bool spark;       // scanteie sau flacara
};
std::vector<Particle> particles;
const int MAX_PARTICLES = 800;
const float FLAME_RATE = 140.0f;   // flacari noi pe secunda
const float SPARK_RATE = 10.0f;    // scantei noi pe secunda
GLuint particleVAO, particleQuadVBO, particleInstanceVBO;

GLenum glCheckError_(const char *file, int line)
{
	GLenum errorCode;
	while ((errorCode = glGetError()) != GL_NO_ERROR) {
		std::string error;
		switch (errorCode) {
            case GL_INVALID_ENUM:
                error = "INVALID_ENUM";
                break;
            case GL_INVALID_VALUE:
                error = "INVALID_VALUE";
                break;
            case GL_INVALID_OPERATION:
                error = "INVALID_OPERATION";
                break;
            case GL_OUT_OF_MEMORY:
                error = "OUT_OF_MEMORY";
                break;
            case GL_INVALID_FRAMEBUFFER_OPERATION:
                error = "INVALID_FRAMEBUFFER_OPERATION";
                break;
        }
		std::cout << error << " | " << file << " (" << line << ")" << std::endl;
	}
	return errorCode;
}
#define glCheckError() glCheckError_(__FILE__, __LINE__)

void applyDayNight();    

// ============================================================ callback-uri (Lab 5)
void updateProjection() {
    if (fbHeight == 0) return;   // fereastra minimizata
    projection = glm::perspective(glm::radians(60.0f), (float)fbWidth / (float)fbHeight, 0.1f, 600.0f);
    myBasicShader.useShaderProgram();
    glUniformMatrix4fv(glGetUniformLocation(myBasicShader.shaderProgram, "projection"), 1, GL_FALSE,
                       glm::value_ptr(projection));
    particleShader.useShaderProgram();
    glUniformMatrix4fv(glGetUniformLocation(particleShader.shaderProgram, "projection"), 1, GL_FALSE,
                       glm::value_ptr(projection));
    // cerul: si el are nevoie de proiectie noua cand fereastra isi schimba marimea
    skyboxShader.useShaderProgram();
    glUniformMatrix4fv(glGetUniformLocation(skyboxShader.shaderProgram, "projection"), 1, GL_FALSE,
                       glm::value_ptr(projection));
}

void windowResizeCallback(GLFWwindow* window, int width, int height) {
    // pe ecrane HiDPI dimensiunea in pixeli difera de cea a ferestrei
    glfwGetFramebufferSize(window, &fbWidth, &fbHeight);
    glViewport(0, 0, fbWidth, fbHeight);
    updateProjection();
}

//CE FAC TASTELE
void keyboardCallback(GLFWwindow* window, int key, int scancode, int action, int mode) {
	if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GL_TRUE);
    }

    // E: deschide inchide poarta daca suntem aproape de ea
    if (key == GLFW_KEY_E && action == GLFW_PRESS) {
        glm::vec3 gate = scene::PORTCULLIS_POSITION;
        glm::vec3 cam = myCamera.getPosition();
        if (glm::length(glm::vec2(cam.x - gate.x, cam.z - gate.z)) < 15.0f) {
            portcullisTarget = (portcullisTarget == PORTCULLIS_CLOSED) ? PORTCULLIS_OPEN : PORTCULLIS_CLOSED;
            std::cout << (portcullisTarget == PORTCULLIS_OPEN ? "Poarta se deschide" : "Poarta se inchide") << std::endl;
        }
    }
    // V: vant on / off
    if (key == GLFW_KEY_V && action == GLFW_PRESS) {
        windOn = !windOn;
        std::cout << "Vant: " << (windOn ? "pornit" : "oprit") << std::endl;
    }
    // L: aprinde / stinge lumina de la fantana
    if (key == GLFW_KEY_L && action == GLFW_PRESS) {
        wellLightOn = !wellLightOn;
        applyDayNight();   // recalculeaza cate lumini sunt aprinse
    }
    // 1 - 4: modul de vizualizare
    if (action == GLFW_PRESS && key >= GLFW_KEY_1 && key <= GLFW_KEY_4) {
        viewMode = key - GLFW_KEY_1 + 1;   //ELE SUNT DE LA 49 LA 52, le face din 1 la 4
        const char* names[] = { "", "solid (smooth)", "wireframe", "poligonal (flat)", "puncte" };
        std::cout << "Mod de vizualizare: " << names[viewMode] << std::endl;
    }//le desenez in renderScene

    // U: umbre on / off
    if (key == GLFW_KEY_U && action == GLFW_PRESS) {
        shadowsOn = !shadowsOn;
        std::cout << "Umbre: " << (shadowsOn ? "pornite" : "oprite") << std::endl;
    }
    // T: porneste / opreste turul de prezentare
    if (key == GLFW_KEY_T && action == GLFW_PRESS) {
        tourActive = !tourActive;
        currentSegment = 0;
        segmentProgress = 0.0f;
        if (tourActive) portcullisTarget = PORTCULLIS_OPEN;   // deschidem poarta, ca sa putem trece prin ea
        std::cout << (tourActive ? "Tur de prezentare pornit" : "Tur de prezentare oprit") << std::endl;
    }
    // K: afiseaza pozitia camerei (ca sa alegem punctele turului)
    if (key == GLFW_KEY_K && action == GLFW_PRESS) {
        glm::vec3 pos = myCamera.getPosition();
        glm::vec3 target = pos + myCamera.getFrontDirection() * 10.0f;
        std::cout << "{ glm::vec3(" << pos.x << "f, " << pos.y << "f, " << pos.z << "f), glm::vec3("
                  << target.x << "f, " << target.y << "f, " << target.z << "f), 4.0f }," << std::endl;
    }
    // F: ceata on / off
    if (key == GLFW_KEY_F && action == GLFW_PRESS) {
        fogOn = !fogOn;
        applyDayNight();   // ceata schimba si culoarea cerului
        std::cout << "Ceata: " << (fogOn ? "pornita" : "oprita") << std::endl;
    }
    // O: deschide / inchide cufarul, daca suntem aproape de el
    if (key == GLFW_KEY_O && action == GLFW_PRESS) {
        glm::vec3 cam = myCamera.getPosition();
        if (glm::length(glm::vec2(cam.x - CHEST_POS.x, cam.z - CHEST_POS.z)) < 5.0f) {
            chestTarget = (chestTarget == 0.0f) ? CHEST_OPEN_ANGLE : 0.0f;
            std::cout << (chestTarget > 0.0f ? "Cufarul se deschide" : "Cufarul se inchide") << std::endl;
        }
    }
    // N: zi <-> noapte
    if (key == GLFW_KEY_N && action == GLFW_PRESS) {
        isNight = !isNight;
        applyDayNight();
    }
    // 0: tunul revine la pozitia, rotatia si marimea initiala
    if (key == GLFW_KEY_0 && action == GLFW_PRESS) {
        tunPos = TUN_START_POS;
        tunRotY = TUN_START_ROT;
        tunScale = TUN_START_SCALE;
    }
    // C: porneste / opreste coliziunile
    if (key == GLFW_KEY_C && action == GLFW_PRESS) {
        collisionsEnabled = !collisionsEnabled;
        std::cout << "Coliziuni: " << (collisionsEnabled ? "pornite" : "oprite (camera libera)") << std::endl;
    }

	if (key >= 0 && key < 1024) {
        if (action == GLFW_PRESS) {
            pressedKeys[key] = true;
        } else if (action == GLFW_RELEASE) {
            pressedKeys[key] = false;
        }
    }
}

void mouseCallback(GLFWwindow* window, double xpos, double ypos) {
    static double lastX = 0.0, lastY = 0.0;
    static bool firstMouse = true;
    if (firstMouse) {           // la prima miscare doar memoram pozitia, altfel camera "sare"
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }
    if (tourActive) {           // in timpul turului camera e condusa de animatie, nu de mouse
        lastX = xpos;
        lastY = ypos;
        return;
    }
    float xoffset = (float)(xpos - lastX) * mouseSensitivity;
    float yoffset = (float)(lastY - ypos) * mouseSensitivity;   // pe ecran y creste in jos
    lastX = xpos;
    lastY = ypos;
    myCamera.rotate(yoffset, xoffset);
}

//  detectia coliziunilor
 
bool bodyIntersectsBox(glm::vec3 eye, glm::vec3 boxMin, glm::vec3 boxMax) {  //verific daca corpul meu se intersecteaza de vreo cutie 
    return eye.x + BODY_RADIUS > boxMin.x && eye.x - BODY_RADIUS < boxMax.x &&
           eye.z + BODY_RADIUS > boxMin.z && eye.z - BODY_RADIUS < boxMax.z &&
           eye.y + HEAD_ROOM > boxMin.y && eye.y - EYE_HEIGHT < boxMax.y;
}

bool collides(glm::vec3 eye) {
    // obiectele fixe din scena  
    for (int i = 0; i < scene::NUM_COLLIDERS; i++)
        if (bodyIntersectsBox(eye, scene::COLLIDERS[i].min, scene::COLLIDERS[i].max))
            return true;
    // blocul de piatra de deasupra portii
    if (bodyIntersectsBox(eye, glm::vec3(-3.0f, 6.2f, 18.8f), glm::vec3(3.0f, 11.2f, 25.2f)))
        return true;
    // tunul controlat cutia se muta si se mareste odata cu el
     
    float r = 1.5f * tunScale;
    if (bodyIntersectsBox(eye, tunPos - glm::vec3(r, 0.0f, r), tunPos + glm::vec3(r, 1.0f * tunScale, r)))
        return true;

    // vatra focului  
    if (bodyIntersectsBox(eye, FIRE_POS - glm::vec3(0.75f, 0.0f, 0.75f), FIRE_POS + glm::vec3(0.75f, 1.5f, 0.75f)))
        return true;

    // grilajul portii  
    glm::vec3 p = scene::PORTCULLIS_POSITION;
    float bottom = p.y + portcullisOffset;
    if (bodyIntersectsBox(eye, glm::vec3(p.x - 3.0f, bottom, p.z - 0.3f),
                               glm::vec3(p.x + 3.0f, bottom + scene::PORTCULLIS_HEIGHT, p.z + 0.3f)))
        return true;

    // copacii cu frunze 
    for (int i = 0; i < NUM_LEAF_TREES; i++) {
        float r = 0.45f * LEAF_TREES[i].scale;
        glm::vec3 t = LEAF_TREES[i].position;
        if (bodyIntersectsBox(eye, t - glm::vec3(r, 0.0f, r), t + glm::vec3(r, 6.0f * LEAF_TREES[i].scale, r)))
            return true;
    }
    // brazii 
    for (int i = 0; i < scene::NUM_BRAZI + scene::NUM_BRAZI2; i++) {
        const scene::Placement& b = (i < scene::NUM_BRAZI) ? scene::BRAZI[i] : scene::BRAZI2[i - scene::NUM_BRAZI];
        float rb = 0.4f * b.scale;
        if (bodyIntersectsBox(eye, b.position - glm::vec3(rb, 0.0f, rb), b.position + glm::vec3(rb, 8.0f * b.scale, rb)))
            return true;
    }
    // cufarul
    float c = 0.65f * CHEST_SCALE;
    if (bodyIntersectsBox(eye, CHEST_POS - glm::vec3(c, 0.0f, c), CHEST_POS + glm::vec3(c, 0.8f * CHEST_SCALE, c)))
        return true;
    return false;
}

//   miscarea camerei
void processMovement() {
    glm::vec3 oldPos = myCamera.getPosition();

    //daca apas shift alearga
    float speed = cameraSpeed * deltaTime;
    if (pressedKeys[GLFW_KEY_LEFT_SHIFT])
        speed *= 3.0f;          

	if (pressedKeys[GLFW_KEY_W]) myCamera.move(gps::MOVE_FORWARD, speed);
	if (pressedKeys[GLFW_KEY_S]) myCamera.move(gps::MOVE_BACKWARD, speed);
	if (pressedKeys[GLFW_KEY_A]) myCamera.move(gps::MOVE_LEFT, speed);
	if (pressedKeys[GLFW_KEY_D]) myCamera.move(gps::MOVE_RIGHT, speed);
	if (pressedKeys[GLFW_KEY_SPACE]) myCamera.move(gps::MOVE_UP, speed);
	if (pressedKeys[GLFW_KEY_LEFT_CONTROL]) myCamera.move(gps::MOVE_DOWN, speed);

    glm::vec3 newPos = myCamera.getPosition();
    // nu coboram sub nivelul solului
    if (newPos.y < EYE_HEIGHT) newPos.y = EYE_HEIGHT;

    // daca deja eram intr-un obiect las camera sa iasa 
    if (collisionsEnabled && !collides(oldPos)) {
        // verificam fiecare axa separat: asa camera "aluneca" de-a lungul zidului
        glm::vec3 p = oldPos;
        p.x = newPos.x; if (collides(p)) p.x = oldPos.x;
        p.z = newPos.z; if (collides(p)) p.z = oldPos.z;
        p.y = newPos.y; if (collides(p)) p.y = oldPos.y;
        newPos = p;
    }
    myCamera.setPosition(newPos);
}

// transformarile tunului de la taste
void processCannonControls() {
    float move = 3.0f * deltaTime;      
    float turn = 90.0f * deltaTime;      
    float grow = 1.0f + 0.8f * deltaTime;    

     //diferenta e ca aici trebuie sa tin apasat
    if (pressedKeys[GLFW_KEY_UP])        tunPos.z -= move;
    if (pressedKeys[GLFW_KEY_DOWN])      tunPos.z += move;
    if (pressedKeys[GLFW_KEY_LEFT])      tunPos.x -= move;
    if (pressedKeys[GLFW_KEY_RIGHT])     tunPos.x += move;
    if (pressedKeys[GLFW_KEY_PAGE_UP])   tunPos.y += move;
    if (pressedKeys[GLFW_KEY_PAGE_DOWN]) tunPos.y = glm::max(tunPos.y - move, 0.0f);

    // rotatie q r   
    if (pressedKeys[GLFW_KEY_Q]) tunRotY += turn;
    if (pressedKeys[GLFW_KEY_R]) tunRotY -= turn;

    // scalare 
    if (pressedKeys[GLFW_KEY_EQUAL] || pressedKeys[GLFW_KEY_KP_ADD])
        tunScale = glm::min(tunScale * grow, 4.0f);
    if (pressedKeys[GLFW_KEY_MINUS] || pressedKeys[GLFW_KEY_KP_SUBTRACT])
        tunScale = glm::max(tunScale / grow, 0.3f);
}

//   animatii
void updateAnimations() {
     
    //grilaj
    float step = PORTCULLIS_SPEED * deltaTime;
    if (portcullisOffset < portcullisTarget) portcullisOffset = glm::min(portcullisOffset + step, portcullisTarget);
    if (portcullisOffset > portcullisTarget) portcullisOffset = glm::max(portcullisOffset - step, portcullisTarget); //inseamna ca vreau s o inchid

    // capacul cufarului  
    float turn = 90.0f * deltaTime; //se apropie de tinta cu 90 de grade pe sec
    if (chestAngle < chestTarget) chestAngle = glm::min(chestAngle + turn, chestTarget);
    if (chestAngle > chestTarget) chestAngle = glm::max(chestAngle - turn, chestTarget);
}

//  turul de prezentare
 
glm::vec3 catmullRom(glm::vec3 p0, glm::vec3 p1, glm::vec3 p2, glm::vec3 p3, float t) {
    float t2 = t * t, t3 = t2 * t;
    return 0.5f * ((2.0f * p1) +
                   (-p0 + p2) * t +
                   (2.0f * p0 - 5.0f * p1 + 4.0f * p2 - p3) * t2 +
                   (-p0 + 3.0f * p1 - 3.0f * p2 + p3) * t3);
}

// orientarea camerei  
glm::quat lookRotation(glm::vec3 position, glm::vec3 target) {
    // lookAt da matricea view  
    glm::mat4 camToWorld = glm::inverse(glm::lookAt(position, target, glm::vec3(0.0f, 1.0f, 0.0f)));
    return glm::quat_cast(glm::mat3(camToWorld));
}

//tur camera prezentare 
void updateCameraTour() {
    int n = (int)cameraKeyframes.size(); //8 
    //forma de patrat, camera merge din punct in punct 
    const CameraKeyframe& a = cameraKeyframes[(currentSegment - 1 + n) % n];
    const CameraKeyframe& b = cameraKeyframes[currentSegment];
    const CameraKeyframe& c = cameraKeyframes[(currentSegment + 1) % n];
    const CameraKeyframe& d = cameraKeyframes[(currentSegment + 2) % n];

    // avansam in segment in functie de timp  
    segmentProgress += deltaTime / b.seconds; 
    if (segmentProgress >= 1.0f) {        // am ajuns la urmatorul punct cheie
        segmentProgress -= 1.0f; //bara e plina
        currentSegment = (currentSegment + 1) % n;  //forma de patrat, dupa 7 merg iar in 0
        return;
    }

    
    glm::vec3 pos = catmullRom(a.position, b.position, c.position, d.position, segmentProgress);

    //cuaternioni
    float s = segmentProgress * segmentProgress * (3.0f - 2.0f * segmentProgress);
    glm::quat q = glm::slerp(lookRotation(b.position, b.target), lookRotation(c.position, c.target), s); //amestec lin cele 2 rotatii
    glm::vec3 front = q * glm::vec3(0.0f, 0.0f, -1.0f);    

    myCamera.setPositionAndTarget(pos, pos + front); //spre ce punct muta
}



//   initializari
void initOpenGLWindow() {
    myWindow.Create(1280, 720, "Castel - Proiect PG");
    glfwGetFramebufferSize(myWindow.getWindow(), &fbWidth, &fbHeight);
}

void setWindowCallbacks() {
	glfwSetWindowSizeCallback(myWindow.getWindow(), windowResizeCallback);
    glfwSetKeyCallback(myWindow.getWindow(), keyboardCallback);
    glfwSetCursorPosCallback(myWindow.getWindow(), mouseCallback);
    // cursorul e ascuns si "prins" in fereastra, ca la un joc
    glfwSetInputMode(myWindow.getWindow(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);
}

void initOpenGLState() {
	glViewport(0, 0, fbWidth, fbHeight);
    glEnable(GL_FRAMEBUFFER_SRGB);
	glEnable(GL_DEPTH_TEST); // enable depth-testing
	glDepthFunc(GL_LESS); // depth-testing interprets a smaller value as "closer"
	glEnable(GL_CULL_FACE); // cull face
	glCullFace(GL_BACK); // cull back face
	glFrontFace(GL_CCW); // GL_CCW for counter clock-wise
}

void initModels() {
    // la prima rulare incarcarea dureaza cateva secunde (castelul are ~500.000 de triunghiuri)
    teren.LoadModel("models/teren/teren.obj");
    ziduri.LoadModel("models/ziduri/ziduri.obj");
    donjon.LoadModel("models/donjon/donjon.obj");
    casa.LoadModel("models/casa/casa.obj");
    fantana.LoadModel("models/fantana/fantana.obj");
    copaci.LoadModel("models/copaci/copaci.obj");
    stanci.LoadModel("models/stanci/stanci.obj");
    obiecteCurte.LoadModel("models/obiecte_curte/obiecte_curte.obj");
    felinare.LoadModel("models/felinare/felinare.obj");
    copacFrunze.LoadModel("models/copaci_frunze/copac_frunze.obj");
    leu.LoadModel("models/lion_head/leu.obj");
    cufar.LoadModel("models/comoara/cufar.obj");
    cufarCapac.LoadModel("models/comoara/cufar_capac.obj");
    pod.LoadModel("models/pod/pod.obj");
    apa.LoadModel("models/apa/apa.obj");
    usaDonjon.LoadModel("models/decor/usa_donjon/usa_donjon.obj");
    scut.LoadModel("models/decor/scut/scut.obj");
    butoaie.LoadModel("models/decor/butoaie/butoaie.obj");
    butoiVin.LoadModel("models/decor/butoi_vin/butoi_vin.obj");
    lada.LoadModel("models/decor/lada/lada.obj");
    ladaMare.LoadModel("models/decor/lada_mare/lada_mare.obj");
    banca.LoadModel("models/decor/banca/banca.obj");
    masa.LoadModel("models/decor/masa/masa.obj");
    galeata.LoadModel("models/decor/galeata/galeata.obj");
    buturuga.LoadModel("models/decor/buturuga/buturuga.obj");
    topor.LoadModel("models/decor/topor/topor.obj");
    floareGalbena.LoadModel("models/plante/floare_galbena/floare_galbena.obj");
    floarePortocalie.LoadModel("models/plante/floare_portocalie/floare_portocalie.obj");
    macris.LoadModel("models/plante/macris/macris.obj");
    feriga.LoadModel("models/plante/feriga/feriga.obj");
    tufis.LoadModel("models/plante/tufis/tufis.obj");
    sala.LoadModel("models/sala/sala/sala.obj");
    masaMica.LoadModel("models/sala/masa_mica/masa_mica.obj");
    scaun.LoadModel("models/sala/scaun/scaun.obj");
    canapea.LoadModel("models/sala/canapea/canapea.obj");
    candelabru.LoadModel("models/sala/candelabru/candelabru.obj");
    pocal.LoadModel("models/sala/pocal/pocal.obj");
    policandru.LoadModel("models/sala/policandru/policandru.obj");
    farfurie.LoadModel("models/sala/farfurie/farfurie.obj");
    mar.LoadModel("models/sala/mar/mar.obj");
    ceapa.LoadModel("models/sala/ceapa/ceapa.obj");
    cartof.LoadModel("models/sala/cartof/cartof.obj");
    castron.LoadModel("models/sala/castron/castron.obj");
    tocator.LoadModel("models/sala/tocator/tocator.obj");
    cutieBranza.LoadModel("models/sala/cutie_branza/cutie_branza.obj");
    cana.LoadModel("models/sala/cana/cana.obj");
    gradina.LoadModel("models/gradina/gradina/gradina.obj");
    varza.LoadModel("models/gradina/varza/varza.obj");
    salata.LoadModel("models/gradina/salata/salata.obj");
    cosMere.LoadModel("models/gradina/cos/cos.obj");
    lac.LoadModel("models/lac/lac/lac.obj");
    rastel.LoadModel("models/antrenament/rastel/rastel.obj");
    scutRotund.LoadModel("models/antrenament/scut_rotund/scut_rotund.obj");
    manechin.LoadModel("models/antrenament/manechin/manechin.obj");
    armura.LoadModel("models/antrenament/armura/armura.obj");
    armuraPiele.LoadModel("models/antrenament/armura_piele/armura_piele.obj");
    tinta.LoadModel("models/antrenament/tinta/tinta.obj");
    sabie.LoadModel("models/antrenament/sabie/sabie.obj");
    sulita.LoadModel("models/antrenament/sulita/sulita.obj");
    hambar.LoadModel("models/ferma/hambar/hambar.obj");
    caruta.LoadModel("models/ferma/caruta/caruta.obj");
    carutaPiata.LoadModel("models/ferma/caruta_piata/caruta_piata.obj");
    cotet.LoadModel("models/ferma/cotet/cotet.obj");
    snop.LoadModel("models/ferma/snop/snop.obj");
    gard.LoadModel("models/ferma/gard/gard.obj");
    brad.LoadModel("models/brazi/brad1/brad1.obj");
    brad2.LoadModel("models/brazi/brad2/brad2.obj");
    raftCarti.LoadModel("models/biblioteca/raft_carti/raft_carti.obj");
    carti.LoadModel("models/biblioteca/carti/carti.obj");
    fotoliu.LoadModel("models/biblioteca/fotoliu/fotoliu.obj");
    masaRotunda.LoadModel("models/biblioteca/masa_rotunda/masa_rotunda.obj");
    bust.LoadModel("models/biblioteca/bust/bust.obj");
    sfesnic.LoadModel("models/biblioteca/sfesnic/sfesnic.obj");
    statuie.LoadModel("models/curte/statuie/statuie.obj");
    ghiveci.LoadModel("models/curte/ghiveci/ghiveci.obj");
    jardiniera.LoadModel("models/curte/jardiniera/jardiniera.obj");
    poteca.LoadModel("models/curte/poteca/poteca.obj");
    // dragonul (free3d, licenta Personal Use) nu e inclus in repository: il incarcam doar daca exista
    hasDragon = std::ifstream("models/dragon/dragon/dragon.obj").good();
    if (hasDragon) dragon.LoadModel("models/dragon/dragon/dragon.obj");
    podium.LoadModel("models/sala/podium/podium.obj");
    grilaj.LoadModel("models/castel/grilaj.obj");
    tun.LoadModel("models/castel/tun.obj");
    steag.LoadModel("models/castel/steag.obj");
    foc.LoadModel("models/foc/foc.obj");
}

void initShaders() {
	myBasicShader.loadShader(
        "shaders/basic.vert",
        "shaders/basic.frag");
    depthMapShader.loadShader(
        "shaders/shadow.vert",
        "shaders/shadow.frag");
    skyboxShader.loadShader(
        "shaders/skybox.vert",
        "shaders/skybox.frag");
    particleShader.loadShader(
        "shaders/particle.vert",
        "shaders/particle.frag");
}

// trimite la shader pozitia si culoarea luminii punctiforme cu numarul i
void setPointLight(int i, glm::vec3 position, glm::vec3 color) {
    myBasicShader.useShaderProgram();    
    GLuint p = myBasicShader.shaderProgram;
    std::string name = "pointLights[" + std::to_string(i) + "]";
    glUniform3fv(glGetUniformLocation(p, (name + ".position").c_str()), 1, glm::value_ptr(position));
    glUniform3fv(glGetUniformLocation(p, (name + ".color").c_str()), 1, glm::value_ptr(color));
}

// seteaza toate luminile pentru zi sau pentru noapte
void applyDayNight() {
    myBasicShader.useShaderProgram(); //scriu in shaderul de baza 
    GLuint p = myBasicShader.shaderProgram;

    if (!isNight) {
        lightDir = glm::normalize(glm::vec3(0.75f, 0.50f, 0.45f));    
        lightColor = glm::vec3(1.0f, 0.95f, 0.85f);
        ambientColor = glm::vec3(0.28f, 0.31f, 0.36f);
        glClearColor(0.53f, 0.64f, 0.78f, 1.0f); // cer albastru
        fogColor = glm::vec3(0.62f, 0.66f, 0.72f);  //gri albastrui ish                    // ceata ziua: gri-albastruie
        fogDensity = 0.018f;
    } else {
        lightDir = glm::normalize(glm::vec3(-0.35f, 0.6f, -0.7f));   // luna
        lightColor = glm::vec3(0.10f, 0.13f, 0.22f);                  // lumina rece, slaba
        ambientColor = glm::vec3(0.035f, 0.045f, 0.07f);
        glClearColor(0.02f, 0.03f, 0.06f, 1.0f); 
        fogColor = glm::vec3(0.025f, 0.03f, 0.045f);                   // ceata noaptea: aproape neagra
        fogDensity = 0.03f;// cer de noapte
    }
    // cu ceata cerul are culoarea cetii
    if (fogOn)
        glClearColor(fogColor.r, fogColor.g, fogColor.b, 1.0f);

    glUniform1i(glGetUniformLocation(p, "fogOn"), fogOn ? 1 : 0);
    glUniform1f(glGetUniformLocation(p, "fogDensity"), fogDensity);
    glUniform3fv(glGetUniformLocation(p, "fogColor"), 1, glm::value_ptr(fogColor));
    
    //trimit lumina globala in shader 
    glUniform3fv(glGetUniformLocation(p, "lightDir"), 1, glm::value_ptr(lightDir));
    glUniform3fv(glGetUniformLocation(p, "lightColor"), 1, glm::value_ptr(lightColor));
    glUniform3fv(glGetUniformLocation(p, "ambientColor"), 1, glm::value_ptr(ambientColor));

    // ce se aprinde doar noaptea, numlights spune shaderului cate lumini fol
    int numLights = isNight ? scene::NUM_LANTERNS + scene::NUM_TORCHES + 1 + (wellLightOn ? 1 : 0) : 0;
    glUniform1i(glGetUniformLocation(p, "numPointLights"), numLights);
    glUniform1i(glGetUniformLocation(p, "spotOn"), isNight ? 1 : 0);
    
    glUniform1f(glGetUniformLocation(p, "emissionStrength"), isNight ? 2.0f : 0.6f); //daca e noapte stralucesc mai tare felinarele
}

void initUniforms() {
    updateProjection();                  
	myBasicShader.useShaderProgram();    
    GLuint p = myBasicShader.shaderProgram;


    //felinarele
    for (int i = 0; i < scene::NUM_LANTERNS; i++)
        setPointLight(i, scene::LANTERNS[i].position, scene::LANTERNS[i].color * LANTERN_INTENSITY);
    for (int i = 0; i < scene::NUM_TORCHES; i++)
        setPointLight(scene::NUM_LANTERNS + i, scene::TORCHES[i].position, scene::TORCHES[i].color * TORCH_INTENSITY);
    // lumina focului de tabara, pun cu 0.8 deasupra la vatra 
    setPointLight(FIRE_LIGHT_INDEX, FIRE_POS + glm::vec3(0.0f, 0.8f, 0.0f), FIRE_LIGHT_COLOR);
    // lumina fantana
    setPointLight(WELL_LIGHT_INDEX, WELL_LIGHT_POS, WELL_LIGHT_COLOR);
    // spotul 
    glUniform3fv(glGetUniformLocation(p, "spotPosition"), 1, glm::value_ptr(SPOT_POSITION));
    glm::vec3 spotDir = glm::normalize(SPOT_DIRECTION);
    glUniform3fv(glGetUniformLocation(p, "spotDirection"), 1, glm::value_ptr(spotDir));
    glUniform3fv(glGetUniformLocation(p, "spotColor"), 1, glm::value_ptr(SPOT_COLOR));
    glUniform1f(glGetUniformLocation(p, "spotInnerCos"), glm::cos(glm::radians(15.0f)));
    glUniform1f(glGetUniformLocation(p, "spotOuterCos"), glm::cos(glm::radians(25.0f)));

    applyDayNight();
}

// tortele palpaie: intensitatea variaza putin in timp (sinusuri cu frecvente diferite)
void updateTorchFlicker(float time) {
    if (!isNight) return;
    myBasicShader.useShaderProgram();
    for (int i = 0; i < scene::NUM_TORCHES; i++) {
        float flicker = 0.85f + 0.10f * sin(time * 9.0f + i * 1.7f) + 0.05f * sin(time * 23.0f + i * 3.1f);
        setPointLight(scene::NUM_LANTERNS + i, scene::TORCHES[i].position,
                      scene::TORCHES[i].color * TORCH_INTENSITY * flicker);
    }
    // focul de tabara palpaie mai tare si isi misca putin lumina (flacarile se misca)
    float f = 0.75f + 0.15f * sin(time * 7.0f) + 0.10f * sin(time * 17.3f);
    glm::vec3 jitter = glm::vec3(0.08f * sin(time * 5.1f), 0.8f + 0.1f * sin(time * 6.7f), 0.08f * cos(time * 4.3f));
    setPointLight(FIRE_LIGHT_INDEX, FIRE_POS + jitter, FIRE_LIGHT_COLOR * f);
}

// ============================================================ sistemul de particule (focul)
float randf(float a, float b) {   // numar aleator intre a si b
    return a + (b - a) * (float)rand() / (float)RAND_MAX;
}

//nastere particula foc
void spawnParticle(bool spark) {
    if ((int)particles.size() >= MAX_PARTICLES) return;
    Particle p;
    float ang = randf(0.0f, 6.2832f);  //unghi random
    float rad = randf(0.0f, spark ? 0.2f : 0.35f);  //distanta aleatoare
    p.position = FIRE_POS + glm::vec3(cos(ang) * rad, 0.25f, sin(ang) * rad);   //punct aleator intre disc si vatra 
    p.age = 0.0f;
    p.spark = spark;   //ne zice daca flacara sau scanteie
    if (spark) {
        p.velocity = glm::vec3(randf(-0.6f, 0.6f), randf(2.0f, 3.2f), randf(-0.6f, 0.6f));
        p.lifetime = randf(1.2f, 2.2f);
        p.size = randf(0.04f, 0.07f);
    } else {
        // flacarile urca si s strang in centru 
        p.velocity = glm::vec3(-cos(ang) * rad * 0.8f, randf(1.0f, 1.7f), -sin(ang) * rad * 0.8f);
        p.lifetime = randf(0.5f, 1.0f);
        p.size = randf(0.35f, 0.55f);
    }
    particles.push_back(p);
}

void updateParticles(float dt) {
    // particule noi in functie de delta time
    static float flameAcc = 0.0f, sparkAcc = 0.0f;
    flameAcc += FLAME_RATE * dt;
    sparkAcc += SPARK_RATE * dt;
    while (flameAcc >= 1.0f) { spawnParticle(false); flameAcc -= 1.0f; }
    while (sparkAcc >= 1.0f) { spawnParticle(true);  sparkAcc -= 1.0f; }

    // le sterge pe cele moarte
    for (size_t i = 0; i < particles.size(); ) {
        Particle& p = particles[i];
        p.age += dt;
        if (p.age >= p.lifetime) {
            particles[i] = particles.back();   // stergere si o inlocuim cu ultima
            particles.pop_back();
            continue;
        }
        if (p.spark)
            p.velocity += glm::vec3(randf(-1.5f, 1.5f), -0.6f, randf(-1.5f, 1.5f)) * dt;   // scanteile zboara haotic
        p.position += p.velocity * dt;  //aici misca particulele 
        i++;
    }
}

void initParticles() {
    // patratul de baza (doua triunghiuri), acelasi pentru toate particulele
    float quad[] = { -0.5f, -0.5f,   0.5f, -0.5f,   0.5f, 0.5f,
                     -0.5f, -0.5f,   0.5f,  0.5f,  -0.5f, 0.5f };
    glGenVertexArrays(1, &particleVAO);
    glBindVertexArray(particleVAO);

    glGenBuffers(1, &particleQuadVBO);
    glBindBuffer(GL_ARRAY_BUFFER, particleQuadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quad), quad, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);

    // datele fiecarei particule  
    glGenBuffers(1, &particleInstanceVBO);
    glBindBuffer(GL_ARRAY_BUFFER, particleInstanceVBO);
    glBufferData(GL_ARRAY_BUFFER, MAX_PARTICLES * 8 * sizeof(float), nullptr, GL_STREAM_DRAW);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glVertexAttribDivisor(1, 1);   // un set de date pe particula, nu pe varf
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(4 * sizeof(float)));
    glVertexAttribDivisor(2, 1);

    glBindVertexArray(0);
}
//desenare particule 
void drawParticles() {
    if (particles.empty()) return;
    // culoarea fiecarei particule depinde de varsta ei 
    std::vector<float> data;
    data.reserve(particles.size() * 8);
    for (const Particle& p : particles) {
        float t = p.age / p.lifetime;   // 0 = abia nascuta 1 = pe moarte
        glm::vec3 color;
        float alpha, size;
        if (p.spark) {
            color = glm::vec3(1.0f, 0.6f, 0.2f);
            alpha = 1.0f - t;
            size = p.size;
        } else {
            glm::vec3 yellow(1.0f, 0.85f, 0.35f), orange(1.0f, 0.45f, 0.1f), red(0.5f, 0.08f, 0.02f);
            color = (t < 0.5f) ? glm::mix(yellow, orange, t * 2.0f) : glm::mix(orange, red, (t - 0.5f) * 2.0f);
            alpha = (1.0f - t) * glm::min(t * 6.0f, 1.0f);   // apare repede se stinge treptat
            size = p.size * (1.0f - 0.7f * t);               // se micsoreaza pe masura ce urca
        }
        data.insert(data.end(), { p.position.x, p.position.y, p.position.z, size, color.r, color.g, color.b, alpha });
    }
    glBindBuffer(GL_ARRAY_BUFFER, particleInstanceVBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, data.size() * sizeof(float), data.data());

    //pregatire shader 
    particleShader.useShaderProgram();
    glUniformMatrix4fv(glGetUniformLocation(particleShader.shaderProgram, "view"), 1, GL_FALSE, glm::value_ptr(view));

    // amestec 
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glDepthMask(GL_FALSE);   // particulele nu ascund ce e in spatele lor
    glDisable(GL_CULL_FACE);
    glBindVertexArray(particleVAO);
    glDrawArraysInstanced(GL_TRIANGLES, 0, 6, (GLsizei)particles.size());
    glBindVertexArray(0);
    glEnable(GL_CULL_FACE);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}


 // umbre
// creeaza framebuffer-ul si textura de adancime pentru harta de umbre  
void initFBO() {
    //  textura in care OpenGL va scrie adancimea (distanta fata de soare) a fiecarui pixel
    glGenTextures(1, &depthMapTexture);
    glBindTexture(GL_TEXTURE_2D, depthMapTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24, SHADOW_SIZE, SHADOW_SIZE, 0,
        GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    // in afara hartii: adancime maxima (1.0) acolo nu e umbra
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    float borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

    // framebuffer-ul: in loc de ecran, desenam in textura de mai sus
    glGenFramebuffers(1, &shadowMapFBO);
    glBindFramebuffer(GL_FRAMEBUFFER, shadowMapFBO);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthMapTexture, 0);
    glDrawBuffer(GL_NONE);   // nu avem culoare, doar adancime
    glReadBuffer(GL_NONE);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);   // revenim la ecran
}

// matricea care transforma un punct din lume in spatiul soarelui
glm::mat4 computeLightSpaceTrMatrix() {
    const glm::vec3 center = glm::vec3(0.0f, 0.0f, 10.0f);   // mijlocul zonei cu umbre
    // "camera" soarelui: asezata departe, pe directia luminii, si priveste spre centru
    glm::mat4 lightView = glm::lookAt(center + lightDir * 80.0f, center, glm::vec3(0.0f, 1.0f, 0.0f));
    // soarele e foarte departe => razele sunt paralele => proiectie ORTOGRAFICA
    // cutia acopera 140 x 140 m in jurul castelului si 1..180 m in adancime
    glm::mat4 lightProjection = glm::ortho(-70.0f, 70.0f, -70.0f, 70.0f, 1.0f, 180.0f);
    return lightProjection * lightView;


}
//   skybox
 
GLuint loadCubemap(std::string folder) {
    const char* faces[6] = { "px.png", "nx.png", "py.png", "ny.png", "pz.png", "nz.png" };
    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_CUBE_MAP, texture);
    for (int i = 0; i < 6; i++) {
        std::string path = folder + "/" + faces[i];
        int width, height, channels;
        unsigned char* data = stbi_load(path.c_str(), &width, &height, &channels, 3);
        if (!data) {
            std::cout << "Nu am gasit poza cerului: " << path << std::endl;
            glDeleteTextures(1, &texture);
            return 0;
        }
        // ia fata cu numarul 1
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_SRGB, width, height, 0,
            GL_RGB, GL_UNSIGNED_BYTE, data);
        stbi_image_free(data);
    }
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    // clamp to edge: fara linii vizibile la incaracrea fetelor 
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    return texture;
}

void initSkybox() {
    // un cub cu latura 2 centrat in camera: 6 fete x 2 triunghiuri x 3 varfuri = 36 de varfuri
    float v[] = {
        -1, 1,-1,  -1,-1,-1,   1,-1,-1,   1,-1,-1,   1, 1,-1,  -1, 1,-1,   // spate  (-Z)
        -1,-1, 1,  -1,-1,-1,  -1, 1,-1,  -1, 1,-1,  -1, 1, 1,  -1,-1, 1,   // stanga (-X)
         1,-1,-1,   1,-1, 1,   1, 1, 1,   1, 1, 1,   1, 1,-1,   1,-1,-1,   // dreapta (+X)
        -1,-1, 1,  -1, 1, 1,   1, 1, 1,   1, 1, 1,   1,-1, 1,  -1,-1, 1,   // fata   (+Z)
        -1, 1,-1,   1, 1,-1,   1, 1, 1,   1, 1, 1,  -1, 1, 1,  -1, 1,-1,   // sus    (+Y)
        -1,-1,-1,  -1,-1, 1,   1,-1,-1,   1,-1,-1,  -1,-1, 1,   1,-1, 1    // jos    (-Y)
    };
    glGenVertexArrays(1, &skyboxVAO);
    glGenBuffers(1, &skyboxVBO);
    glBindVertexArray(skyboxVAO);
    glBindBuffer(GL_ARRAY_BUFFER, skyboxVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(v), v, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glBindVertexArray(0);

    skyboxDay = loadCubemap("models/skybox/day");
    skyboxNight = loadCubemap("models/skybox/night");
}

void drawSkybox() {
    GLuint sky = isNight ? skyboxNight : skyboxDay;
    if (sky == 0) return;    

    skyboxShader.useShaderProgram();
    // scot translatia ca cereul sa se roteasca atunci cand intorc camera 
    glm::mat4 skyView = glm::mat4(glm::mat3(view));
    glUniformMatrix4fv(glGetUniformLocation(skyboxShader.shaderProgram, "view"), 1, GL_FALSE, glm::value_ptr(skyView)); //scoate translatie din view 

    glUniform1i(glGetUniformLocation(skyboxShader.shaderProgram, "fogOn"), fogOn ? 1 : 0);
    glUniform3fv(glGetUniformLocation(skyboxShader.shaderProgram, "fogColor"), 1, glm::value_ptr(fogColor)); //estompez orizontul in functie de ceata 

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_CUBE_MAP, sky);
    glUniform1i(glGetUniformLocation(skyboxShader.shaderProgram, "skybox"), 0);

    //textura cer 
    glDepthFunc(GL_LEQUAL);       
    glDisable(GL_CULL_FACE);      
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    //desenare 
    glBindVertexArray(skyboxVAO);
    glDrawArrays(GL_TRIANGLES, 0, 36); //vertex shader
    glBindVertexArray(0);

    //nu desenez fetele care sunt intoarse cu spatele la camera 
    glEnable(GL_CULL_FACE);

    //decid daca un pixel nou trece in fata celui existent 
    glDepthFunc(GL_LESS);
}


//  desenare
// trimite matricea model si normala si deseneaza
void drawModel(gps::Model3D& m, const glm::mat4& model, gps::Shader& shader) {
    shader.useShaderProgram();
    glm::mat3 normalMatrix = glm::mat3(glm::inverseTranspose(model));
    glUniformMatrix4fv(glGetUniformLocation(shader.shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(model));
    glUniformMatrix3fv(glGetUniformLocation(shader.shaderProgram, "normalMatrix"), 1, GL_FALSE, glm::value_ptr(normalMatrix));
    m.Draw(shader);
}

// construieste matricea model pentru un obiect  
 
glm::mat4 placementMatrix(const scene::Placement& p) {
    glm::mat4 model = glm::translate(glm::mat4(1.0f), p.position);
    model = glm::rotate(model, p.rotationY, glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::scale(model, glm::vec3(p.scale));
    return model;
}

// deseneaza acelasi model in toate pozitiile din  lista
void drawPlacements(gps::Model3D& m, const scene::Placement list[], int count, gps::Shader& shader) {
    for (int i = 0; i < count; i++)
        drawModel(m, placementMatrix(list[i]), shader);
}

//deseneaza obiectele cu shadee umbre+ecran
void drawObjects(gps::Shader& shader) {
    
    //obiecte statice id=model  
    glm::mat4 identity = glm::mat4(1.0f);
    drawModel(teren, identity, shader);  
    drawModel(ziduri, identity, shader);
    drawModel(donjon, identity, shader);
    drawModel(casa, identity, shader);
    drawModel(fantana, identity, shader);

    //copaci
    glUniform1i(glGetUniformLocation(shader.shaderProgram, "windObject"), 2);   // copacii se leagana in vant
    drawModel(copaci, identity, shader);
    glUniform1i(glGetUniformLocation(shader.shaderProgram, "windObject"), 0); //pun inapoi pe 0 ca zidurile sa stea pe loc 
     

    drawModel(stanci, identity, shader);
    drawModel(obiecteCurte, identity, shader);
    drawModel(felinare, identity, shader);

    // decorul 
    drawModel(usaDonjon, placementMatrix(scene::USA_DONJON), shader);
    drawPlacements(scut, scene::SCUTURI, scene::NUM_SCUTURI, shader);
    drawModel(butoaie, placementMatrix(scene::BUTOAIE), shader);
    drawPlacements(butoiVin, scene::BUTOAIE_VIN, scene::NUM_BUTOAIE_VIN, shader);
    drawPlacements(lada, scene::LAZI, scene::NUM_LAZI, shader);
    drawModel(ladaMare, placementMatrix(scene::LADA_MARE), shader);
    drawModel(banca, placementMatrix(scene::BANCA), shader);
    drawModel(masa, placementMatrix(scene::MASA), shader);
    drawPlacements(galeata, scene::GALETI, scene::NUM_GALETI, shader);
    drawModel(buturuga, placementMatrix(scene::BUTURUGA), shader);

    // toporul: T * R * S, plus o rotatie in jurul axei X ca sa stea inclinat, infipt in buturuga
    glm::mat4 toporModel = glm::translate(glm::mat4(1.0f), scene::TOPOR.position);
    toporModel = glm::rotate(toporModel, scene::TOPOR.rotationY, glm::vec3(0.0f, 1.0f, 0.0f));
    toporModel = glm::rotate(toporModel, scene::TOPOR_INCLINARE, glm::vec3(1.0f, 0.0f, 0.0f));
    toporModel = glm::scale(toporModel, glm::vec3(scene::TOPOR.scale));
    drawModel(topor, toporModel, shader);

    // plantele: frunzele se vad din ambele parti => fara culling
    glDisable(GL_CULL_FACE);
    drawPlacements(floareGalbena, scene::FLORI_GALBENE, scene::NUM_FLORI_GALBENE, shader);
    drawPlacements(floarePortocalie, scene::FLORI_PORTOCALII, scene::NUM_FLORI_PORTOCALII, shader);
    drawPlacements(macris, scene::MACRIS, scene::NUM_MACRIS, shader);
    drawPlacements(feriga, scene::FERIGI, scene::NUM_FERIGI, shader);
    drawPlacements(tufis, scene::TUFISURI, scene::NUM_TUFISURI, shader);
    glEnable(GL_CULL_FACE);

    //  sala de banchet
    glDisable(GL_CULL_FACE);   // acoperisul il vedem si de dedesubt (tavanul de scanduri)
    drawModel(sala, placementMatrix(scene::SALA), shader);
    glEnable(GL_CULL_FACE);
    drawPlacements(masaMica, scene::MESE, scene::NUM_MESE, shader);
    // locurile de la masa: pentru fiecare loc calculam pozitia scaunului, a farfuriei si a pocalului
    for (int i = 0; i < scene::LOCURI_PE_PARTE; i++) {
        float z = scene::PRIMUL_LOC_Z + i * scene::DISTANTA_LOCURI;
        for (int parte = -1; parte <= 1; parte += 2) {            // -1 = partea dinspre curte, +1 = partea dinspre zid
            float x = scene::MASA_X + parte * 0.95f;
            float rot = glm::radians(parte < 0 ? 90.0f : -90.0f);  // scaunul se uita spre masa
            drawModel(scaun, placementMatrix({ glm::vec3(x, scene::PODEA_Y, z), rot, scene::SCAUN_SCALA }), shader);
            drawModel(farfurie, placementMatrix({ glm::vec3(scene::MASA_X + parte * 0.3f, scene::MASA_Y, z), 0.0f, 1.0f }), shader);
            drawModel(pocal, placementMatrix({ glm::vec3(scene::MASA_X + parte * 0.35f, scene::MASA_Y, z + 0.25f), 0.0f, 1.0f }), shader);
        }
    }
    drawPlacements(scaun, scene::SCAUNE_CAP, scene::NUM_SCAUNE_CAP, shader);
    drawPlacements(farfurie, scene::FARFURII_CAP, scene::NUM_FARFURII_CAP, shader);
    drawModel(podium, placementMatrix(scene::PODIUM), shader);   // podiumul tronului
    drawPlacements(canapea, scene::CANAPELE, scene::NUM_CANAPELE, shader);
    drawPlacements(candelabru, scene::CANDELABRE, scene::NUM_CANDELABRE, shader);
    drawPlacements(castron, scene::CASTROANE, scene::NUM_CASTROANE, shader);
    drawPlacements(mar, scene::MERE, scene::NUM_MERE, shader);
    drawModel(ceapa, placementMatrix(scene::CEAPA), shader);
    drawModel(cartof, placementMatrix(scene::CARTOF), shader);
    drawModel(tocator, placementMatrix(scene::TOCATOR), shader);
    drawModel(cutieBranza, placementMatrix(scene::CUTIE_BRANZA), shader);
    drawPlacements(cana, scene::CANI, scene::NUM_CANI, shader);
    drawPlacements(policandru, scene::POLICANDRE, scene::NUM_POLICANDRE, shader);
    drawPlacements(scut, scene::SCUTURI_SALA, scene::NUM_SCUTURI_SALA, shader);

    // gradina de legume 
    //  model leguma = model gradina * T(pozitia in gradina) * R * S
    glDisable(GL_CULL_FACE);
    for (int g = 0; g < scene::NUM_GRADINI; g++) {
        glm::mat4 gradinaModel = placementMatrix(scene::GRADINI[g]);
        drawModel(gradina, gradinaModel, shader);
        for (int s = 0; s < scene::NUM_STRATURI; s++) {
            for (int rand = -1; rand <= 1; rand += 2) {               // doua randuri pe fiecare strat
                for (int i = 0; i < scene::PLANTE_PE_RAND; i++) {
                    glm::vec3 local = glm::vec3(scene::STRAT_X[s] + rand * 0.28f, scene::STRAT_Y, -2.45f + i * 0.7f);
                    glm::mat4 model = glm::translate(gradinaModel, local);
                    model = glm::rotate(model, glm::radians(i * 47.0f + s * 20.0f), glm::vec3(0.0f, 1.0f, 0.0f));
                    if (s == 0) {                                         // primul strat: varza
                        drawModel(varza, glm::scale(model, glm::vec3(1.1f)), shader);
                    } else if (s == 2) {                                  // al treilea strat: salata
                        drawModel(salata, glm::scale(model, glm::vec3(1.2f)), shader);
                    } else {                                              // straturile 2 si 4: ceapa, putin ingropata
                        model = glm::translate(model, glm::vec3(0.0f, -0.03f, 0.0f));
                        drawModel(ceapa, glm::scale(model, glm::vec3(2.2f)), shader);
                    }
                }
            }
        }
    }
    glEnable(GL_CULL_FACE);
    drawModel(cosMere, placementMatrix(scene::COS), shader);

    //   lacurile
    drawPlacements(lac, scene::LACURI, scene::NUM_LACURI, shader);

    //  curtea de antrenament
    drawPlacements(rastel, scene::RASTELE, scene::NUM_RASTELE, shader);
    drawPlacements(scutRotund, scene::SCUTURI_ROTUNDE, scene::NUM_SCUTURI_ROTUNDE, shader);
    drawPlacements(manechin, scene::MANECHINE, scene::NUM_MANECHINE, shader);
    drawModel(armura, placementMatrix(scene::ARMURA_METAL), shader);
    drawModel(armuraPiele, placementMatrix(scene::ARMURA_PIELE), shader);
    drawPlacements(tinta, scene::TINTE, scene::NUM_TINTE, shader);
    for (int i = 0; i < scene::NUM_SABII; i++) {                 // sabiile: intoarse cu varful in jos (180 de grade in jurul lui X)
        glm::mat4 model = placementMatrix(scene::SABII[i]);
        model = glm::rotate(model, glm::radians(180.0f + 8.0f), glm::vec3(1.0f, 0.0f, 0.0f));
        drawModel(sabie, model, shader);
    }
    for (int i = 0; i < scene::NUM_SULITE; i++) {                // sulitele: inclinate spre zidul donjonului
        glm::mat4 model = placementMatrix(scene::SULITE[i]);
        model = glm::rotate(model, glm::radians(scene::SULITA_INCLINARE), glm::vec3(1.0f, 0.0f, 0.0f));
        drawModel(sulita, model, shader);
    }

    //  ferma
    drawPlacements(hambar, scene::HAMBARE, scene::NUM_HAMBARE, shader);
    drawModel(caruta, placementMatrix(scene::CARUTA2), shader);
    drawModel(caruta, placementMatrix(scene::CARUTA), shader);
    drawModel(carutaPiata, placementMatrix(scene::CARUTA_PIATA), shader);
    drawModel(cotet, placementMatrix(scene::COTET), shader);
    drawPlacements(snop, scene::SNOPI, scene::NUM_SNOPI, shader);
    drawPlacements(gard, scene::GARDURI, scene::NUM_GARDURI, shader);

    //   dragonul de pe stanca
    glDisable(GL_CULL_FACE);   // aripile sunt subtiri, se vad din ambele parti
    if (hasDragon) drawModel(dragon, placementMatrix(scene::DRAGON), shader);
    glEnable(GL_CULL_FACE);

    //  biblioteca (vest)
    glDisable(GL_CULL_FACE);
    drawModel(sala, placementMatrix(scene::SALA_BIBLIOTECA), shader);   // aceeasi constructie ca sala de banchet
    glEnable(GL_CULL_FACE);
    drawPlacements(raftCarti, scene::RAFTURI, scene::NUM_RAFTURI, shader);
    drawPlacements(masaRotunda, scene::MESE_ROTUNDE, scene::NUM_MESE_ROTUNDE, shader);
    drawPlacements(fotoliu, scene::FOTOLII, scene::NUM_FOTOLII, shader);
    drawPlacements(carti, scene::CARTI_MASA, scene::NUM_CARTI_MASA, shader);
    drawPlacements(sfesnic, scene::SFESNICE_BIBLIOTECA, scene::NUM_SFESNICE_BIBLIOTECA, shader);
    drawModel(bust, placementMatrix(scene::BUST), shader);

    //   verdeata si statui in curte  poteca  
    drawPlacements(statuie, scene::STATUI, scene::NUM_STATUI, shader);
    drawPlacements(ghiveci, scene::GHIVECE, scene::NUM_GHIVECE, shader);
    drawPlacements(jardiniera, scene::JARDINIERE, scene::NUM_JARDINIERE, shader);
    drawModel(poteca, glm::mat4(1.0f), shader);                          // poteca e deja in coordonatele lumii
    glDisable(GL_CULL_FACE);
    for (int i = 0; i < scene::NUM_JARDINIERE; i++) {                  // flori in fiecare jardiniera, relativ la ea
        glm::mat4 jm = placementMatrix(scene::JARDINIERE[i]);
        for (int k = -1; k <= 1; k++) {
            glm::mat4 model = glm::translate(jm, glm::vec3(k * 0.28f, scene::JARDINIERA_Y / scene::JARDINIERE[i].scale, 0.0f));
            model = glm::rotate(model, glm::radians(k * 70.0f + i * 25.0f), glm::vec3(0.0f, 1.0f, 0.0f));
            model = glm::scale(model, glm::vec3(0.45f));
            drawModel((i + k) % 2 == 0 ? floareGalbena : floarePortocalie, model, shader);
        }
    }
    drawPlacements(ghiveci, scene::PLANTE_ZID, scene::NUM_PLANTE_ZID, shader);   // plante mari in ghiveci langa ziduri
    glEnable(GL_CULL_FACE);

    //   brazii  
    glDisable(GL_CULL_FACE);
    glUniform1i(glGetUniformLocation(shader.shaderProgram, "windObject"), 2);
    drawPlacements(brad, scene::BRAZI, scene::NUM_BRAZI, shader);
    drawPlacements(brad2, scene::BRAZI2, scene::NUM_BRAZI2, shader);
    glUniform1i(glGetUniformLocation(shader.shaderProgram, "windObject"), 0);
    glEnable(GL_CULL_FACE);

    // grilajul portii  
    glm::vec3 portcullisPos = scene::PORTCULLIS_POSITION + glm::vec3(0.0f, portcullisOffset, 0.0f);
    drawModel(grilaj, glm::translate(glm::mat4(1.0f), portcullisPos), shader);

    // tunurile din scena statice
    for (int i = 0; i < scene::NUM_CANNONS; i++) {
        const scene::Placement& c = scene::CANNONS[i];
        glm::mat4 model = glm::translate(glm::mat4(1.0f), c.position);
        model = glm::rotate(model, c.rotationY, glm::vec3(0.0f, 1.0f, 0.0f));
        model = glm::scale(model, glm::vec3(c.scale));
        drawModel(tun, model, shader);
    }

    //  tun dinamic
    glm::mat4 tunModel = glm::translate(glm::mat4(1.0f), tunPos);
    tunModel = glm::rotate(tunModel, glm::radians(tunRotY), glm::vec3(0.0f, 1.0f, 0.0f));
    tunModel = glm::scale(tunModel, glm::vec3(tunScale));
    drawModel(tun, tunModel, shader);

    //  vatra focului
    drawModel(foc, glm::translate(glm::mat4(1.0f), FIRE_POS + glm::vec3(0.0f, FIRE_PIT_LIFT, 0.0f)), shader);

    // copacii cu frunze 
    glDisable(GL_CULL_FACE);
    glUniform1i(glGetUniformLocation(shader.shaderProgram, "windObject"), 2);
    for (int i = 0; i < NUM_LEAF_TREES; i++) {
        const LeafTree& t = LEAF_TREES[i];
        glm::mat4 model = glm::translate(glm::mat4(1.0f), t.position);
        model = glm::rotate(model, glm::radians(t.rotationY), glm::vec3(0.0f, 1.0f, 0.0f));
        model = glm::scale(model, glm::vec3(t.scale));
        drawModel(copacFrunze, model, shader);
    }
    glUniform1i(glGetUniformLocation(shader.shaderProgram, "windObject"), 0);
    glEnable(GL_CULL_FACE);

    // capete de leu
    for (int i = 0; i < NUM_LIONS; i++) {
        glm::mat4 model = glm::translate(glm::mat4(1.0f), LIONS[i]);
        model = glm::scale(model, glm::vec3(LION_SCALE));
        drawModel(leu, model, shader);
    }

    // cufarul 
    glm::mat4 chestModel = glm::translate(glm::mat4(1.0f), CHEST_POS); //muta cufarul in curte
    chestModel = glm::rotate(chestModel, glm::radians(CHEST_ROT), glm::vec3(0.0f, 1.0f, 0.0f)); //se roteste in jurul lui y
    chestModel = glm::scale(chestModel, glm::vec3(CHEST_SCALE)); 
    drawModel(cufar, chestModel, shader); //deseneaza cufarul in curte
    //partea de capac
    glm::mat4 lidModel = glm::translate(chestModel, CHEST_HINGE);                             // mutam capacul la balama
    lidModel = glm::rotate(lidModel, glm::radians(-chestAngle), glm::vec3(1.0f, 0.0f, 0.0f));  // si il rotim in jurul ei
    drawModel(cufarCapac, lidModel, shader);

    // lacul si podul de lemn din fundal 
    drawModel(apa, glm::mat4(1.0f), shader);
    for (int i = 0; i < BRIDGE_SEGMENTS; i++) {
        glm::mat4 model = glm::translate(glm::mat4(1.0f), BRIDGE_START + glm::vec3(i * BRIDGE_SEGMENT_LENGTH, 0.0f, 0.0f));
        model = glm::rotate(model, glm::radians(-90.0f), glm::vec3(0.0f, 1.0f, 0.0f));   // bucata e modelata pe -Z, o intoarcem pe +X
        drawModel(pod, model, shader);
    }

    // steagurile (vazute din ambele parti => fara culling)
    glDisable(GL_CULL_FACE);
    glUniform1i(glGetUniformLocation(shader.shaderProgram, "windObject"), 1);   // steagurile flutura
    for (int i = 0; i < scene::NUM_FLAGS; i++)
        drawModel(steag, glm::translate(glm::mat4(1.0f), scene::FLAGS[i]), shader);
    glUniform1i(glGetUniformLocation(shader.shaderProgram, "windObject"), 0);
    glEnable(GL_CULL_FACE);
}

void renderScene() {
    glm::mat4 lightSpaceTrMatrix = computeLightSpaceTrMatrix();

    //   harta de umbre  
    depthMapShader.useShaderProgram();
    glUniformMatrix4fv(glGetUniformLocation(depthMapShader.shaderProgram, "lightSpaceTrMatrix"),
        1, GL_FALSE, glm::value_ptr(lightSpaceTrMatrix));
    glViewport(0, 0, SHADOW_SIZE, SHADOW_SIZE);           // desenam in textura nu pe ecran
    glBindFramebuffer(GL_FRAMEBUFFER, shadowMapFBO);
    glClear(GL_DEPTH_BUFFER_BIT);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);            // harta trebuie umpluta in orice mod
    drawObjects(depthMapShader);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    //  scena normala, pe ecran
    glViewport(0, 0, fbWidth, fbHeight);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // modul de vizualizare desenat dupa ce apas tasta 
    if (viewMode == 2)      glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);    // contur
    else if (viewMode == 4) glPolygonMode(GL_FRONT_AND_BACK, GL_POINT);   // puncte
    else                    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);    //pline
    glPointSize(2.0f);

    myBasicShader.useShaderProgram();
    GLuint p = myBasicShader.shaderProgram;
    glUniform1i(glGetUniformLocation(p, "flatShading"), viewMode == 3 ? 1 : 0);

    view = myCamera.getViewMatrix();
    glUniformMatrix4fv(glGetUniformLocation(p, "view"), 1, GL_FALSE, glm::value_ptr(view));
    glm::vec3 camPos = myCamera.getPosition();
    glUniform3fv(glGetUniformLocation(p, "viewPos"), 1, glm::value_ptr(camPos));

    // umbrele: aceeasi matrice a soarelui + harta de umbre pe unitatea de textura 3
    glUniformMatrix4fv(glGetUniformLocation(p, "lightSpaceTrMatrix"), 1, GL_FALSE, glm::value_ptr(lightSpaceTrMatrix));
    glActiveTexture(GL_TEXTURE3);
    glBindTexture(GL_TEXTURE_2D, depthMapTexture);
    glUniform1i(glGetUniformLocation(p, "shadowMap"), 3);
    glUniform1i(glGetUniformLocation(p, "shadowsOn"), shadowsOn ? 1 : 0);


    // vantul facut cu rafale deci variaza in timp 
    float t = (float)glfwGetTime();
    windStrength = windOn ? 0.65f + 0.35f * sin(t * 0.7f) * sin(t * 1.9f) : 0.0f;
    glUniform1f(glGetUniformLocation(p, "time"), t);
    glUniform1f(glGetUniformLocation(p, "windStrength"), windStrength);

    drawObjects(myBasicShader);

    // desenez ceru unde nu am nimic in fata da inainte de flacari
    drawSkybox();

    //flacari
    drawParticles();
}
void cleanup() {
    myWindow.Delete();
}

int main(int argc, const char * argv[]) {

    try {
        initOpenGLWindow();
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return EXIT_FAILURE;
    }

    initOpenGLState();
	initModels();
	initShaders();
	initUniforms();
    initFBO();
    initParticles();
    initSkybox();
    setWindowCallbacks();

	glCheckError();

    std::cout << "\nTaste: W A S D - mers | mouse - privit | Space / Ctrl - sus / jos | Shift - alergare\n"
              << "       E - poarta (langa ea) | N - zi/noapte | C - coliziuni | U - umbre | 1-4 - moduri | O - cufar | T - tur | K - pozitie camera | Esc - iesire\n"
              << "Tunul: sageti - muta | PageUp/PageDown - sus/jos | Q/R - roteste | +/- - mareste/micsoreaza | 0 - reset\n" << std::endl;

    double lastTime = glfwGetTime();
    double fpsTimer = lastTime;
    int frames = 0;

	// application loop
	while (!glfwWindowShouldClose(myWindow.getWindow())) {
        double now = glfwGetTime();
        deltaTime = (float)(now - lastTime);
        lastTime = now;

        // FPS in titlul ferestrei, o data pe secunda
        frames++;
        if (now - fpsTimer >= 1.0) {
            std::string title = "Castel - Proiect PG  |  " + std::to_string(frames) + " FPS";
            glfwSetWindowTitle(myWindow.getWindow(), title.c_str());
            frames = 0;
            fpsTimer = now;
        }

        if (tourActive)
            updateCameraTour();   // camera e condusa de animatie
        else
            processMovement();    // camera e condusa de tine (WASD)
        processCannonControls();
        updateAnimations();
        updateTorchFlicker((float)now);
        updateParticles(deltaTime);
	    renderScene();

		glfwPollEvents();
		glfwSwapBuffers(myWindow.getWindow());

		glCheckError();
	}

	cleanup();

    return EXIT_SUCCESS;
}
