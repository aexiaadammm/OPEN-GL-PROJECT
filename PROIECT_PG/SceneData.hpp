 
#ifndef SceneData_hpp
#define SceneData_hpp

#include <glm/glm.hpp>

namespace scene {

    struct PointLight { glm::vec3 position; glm::vec3 color; };
    struct Placement { glm::vec3 position; float rotationY; float scale; };
    struct Box { glm::vec3 min; glm::vec3 max; };

    // felinare pe stalpi (drum + curte)
    const int NUM_LANTERNS = 16;
    const PointLight LANTERNS[NUM_LANTERNS] = {
        { glm::vec3(-2.852f, 3.000f, 28.600f), glm::vec3(1.000f, 0.620f, 0.280f) },
        { glm::vec3(4.348f, 3.000f, 28.600f), glm::vec3(1.000f, 0.620f, 0.280f) },
        { glm::vec3(0.350f, 3.000f, 43.000f), glm::vec3(1.000f, 0.620f, 0.280f) },
        { glm::vec3(7.551f, 3.000f, 43.000f), glm::vec3(1.000f, 0.620f, 0.280f) },
        { glm::vec3(2.338f, 3.000f, 57.400f), glm::vec3(1.000f, 0.620f, 0.280f) },
        { glm::vec3(9.538f, 3.000f, 57.400f), glm::vec3(1.000f, 0.620f, 0.280f) },
        { glm::vec3(0.639f, 3.035f, 71.800f), glm::vec3(1.000f, 0.620f, 0.280f) },
        { glm::vec3(7.839f, 3.000f, 71.800f), glm::vec3(1.000f, 0.620f, 0.280f) },
        { glm::vec3(-2.753f, 4.647f, 86.200f), glm::vec3(1.000f, 0.620f, 0.280f) },
        { glm::vec3(4.447f, 3.469f, 86.200f), glm::vec3(1.000f, 0.620f, 0.280f) },
        { glm::vec3(-3.000f, 3.000f, 15.000f), glm::vec3(1.000f, 0.620f, 0.280f) },
        { glm::vec3(3.000f, 3.000f, 15.000f), glm::vec3(1.000f, 0.620f, 0.280f) },
        { glm::vec3(-5.500f, 3.000f, 4.500f), glm::vec3(1.000f, 0.620f, 0.280f) },
        { glm::vec3(-13.800f, 3.000f, -1.600f), glm::vec3(1.000f, 0.620f, 0.280f) },
        { glm::vec3(-6.200f, 3.000f, -1.600f), glm::vec3(1.000f, 0.620f, 0.280f) },
        { glm::vec3(5.000f, 3.000f, -0.500f), glm::vec3(1.000f, 0.620f, 0.280f) },
    };

    // torte pe ziduri
    const int NUM_TORCHES = 6;
    const PointLight TORCHES[NUM_TORCHES] = {
        { glm::vec3(-3.000f, 4.700f, 25.750f), glm::vec3(1.000f, 0.500f, 0.180f) },
        { glm::vec3(3.000f, 4.700f, 25.750f), glm::vec3(1.000f, 0.500f, 0.180f) },
        { glm::vec3(-3.000f, 4.700f, 18.250f), glm::vec3(1.000f, 0.500f, 0.180f) },
        { glm::vec3(3.000f, 4.700f, 18.250f), glm::vec3(1.000f, 0.500f, 0.180f) },
        { glm::vec3(-24.250f, 4.500f, -0.000f), glm::vec3(1.000f, 0.500f, 0.180f) },
        { glm::vec3(24.250f, 4.500f, 8.000f), glm::vec3(1.000f, 0.500f, 0.180f) },
    };

    // tunuri: pozitie, rotatie in jurul axei Y (radiani), scalare
    const int NUM_CANNONS = 4;
    const Placement CANNONS[NUM_CANNONS] = {
        { glm::vec3(-6.000f, 12.000f, 23.500f), 3.1416f, 1.100f },  // CannonGateW
        { glm::vec3(6.000f, 12.000f, 23.500f), 3.1416f, 1.100f },  // CannonGateE
        { glm::vec3(17.000f, 8.000f, 22.200f), 3.1416f, 1.000f },  // CannonWall
        { glm::vec3(-17.000f, 8.000f, 22.200f), 3.1416f, 1.000f }, // tunul de pe zidul de vest (simetric cu cel de est)
    };

    // steaguri: punctul unde panza se prinde de catarg
    const int NUM_FLAGS = 5;
    const glm::vec3 FLAGS[NUM_FLAGS] = {
        glm::vec3(-26.000f, 22.250f, 22.002f),  // Tower1_Flag
        glm::vec3(26.000f, 22.250f, 22.002f),  // Tower2_Flag
        glm::vec3(-26.000f, 22.250f, -23.998f),  // Tower3_Flag
        glm::vec3(26.000f, 22.250f, -23.998f),  // Tower4_Flag
        glm::vec3(-4.000f, 31.250f, -15.998f),  // KeepTurret_Flag
    };

    // grilajul portii: pozitia de jos (centru) si inaltimea
    const glm::vec3 PORTCULLIS_POSITION = glm::vec3(0.000f, 2.250f, 24.400f);
    const float PORTCULLIS_HEIGHT = 6.750f;

    //dinamice 
    // cutii de coliziune pentru ziduri, turnuri, cladiri, copaci, pietre
    const int NUM_COLLIDERS = 110;
    const Box COLLIDERS[NUM_COLLIDERS] = {
        { glm::vec3(-30.450f, -0.500f, 17.527f), glm::vec3(-21.550f, 14.150f, 26.473f) },  // Tower1
        { glm::vec3(21.550f, -0.500f, 17.527f), glm::vec3(30.450f, 14.150f, 26.473f) },  // Tower2
        { glm::vec3(-30.450f, -0.500f, -28.473f), glm::vec3(-21.550f, 14.150f, -19.527f) },  // Tower3
        { glm::vec3(21.550f, -0.500f, -28.473f), glm::vec3(30.450f, 14.150f, -19.527f) },  // Tower4
        { glm::vec3(-16.900f, -0.500f, -16.900f), glm::vec3(-3.100f, 21.150f, -1.800f) },  // Keep
        { glm::vec3(0.600f, 0.000f, -10.230f), glm::vec3(24.860f, 8.530f, -6.000f) },  // Cazarma (Modular Fort 01)
        { glm::vec3(-1.329f, 0.000f, 4.347f), glm::vec3(4.329f, 3.565f, 9.653f) },  // Well
        { glm::vec3(2.734f, 0.000f, -1.761f), glm::vec3(3.866f, 1.495f, -0.639f) },  // Barrel1
        { glm::vec3(3.759f, 0.000f, -1.644f), glm::vec3(5.041f, 1.495f, -0.356f) },  // Barrel2
        { glm::vec3(3.168f, 0.000f, -2.735f), glm::vec3(4.432f, 1.495f, -1.465f) },  // Barrel3
        { glm::vec3(15.872f, 0.000f, 5.375f), glm::vec3(17.128f, 1.495f, 6.625f) },  // Barrel4
        { glm::vec3(16.850f, 0.000f, 5.745f), glm::vec3(17.950f, 1.495f, 6.855f) },  // Barrel5
        { glm::vec3(3.184f, -0.200f, -42.425f), glm::vec3(4.184f, 10.689f, -41.425f) },  // Tree1
        { glm::vec3(54.056f, -0.210f, -24.728f), glm::vec3(55.056f, 10.636f, -23.728f) },  // Tree2
        { glm::vec3(-51.441f, -0.200f, 11.453f), glm::vec3(-50.441f, 12.994f, 12.453f) },  // Tree3
        { glm::vec3(39.273f, 3.849f, 73.025f), glm::vec3(40.273f, 14.917f, 74.025f) },  // Tree4
        { glm::vec3(-60.011f, 2.365f, 46.174f), glm::vec3(-59.011f, 10.961f, 47.174f) },  // Tree5
        { glm::vec3(-41.204f, -0.200f, -7.318f), glm::vec3(-40.204f, 17.338f, -6.318f) },  // Tree6
        { glm::vec3(-51.826f, -0.200f, 15.339f), glm::vec3(-50.826f, 12.619f, 16.339f) },  // Tree7
        { glm::vec3(63.067f, 1.486f, 57.475f), glm::vec3(64.067f, 10.935f, 58.475f) },  // Tree8
        { glm::vec3(-50.445f, 0.097f, 35.268f), glm::vec3(-49.445f, 14.429f, 36.268f) },  // Tree9
        { glm::vec3(69.386f, 0.029f, -21.435f), glm::vec3(70.386f, 12.673f, -20.435f) },  // Tree10
        { glm::vec3(-55.812f, -0.188f, -10.605f), glm::vec3(-54.812f, 8.471f, -9.605f) },  // Tree11
        { glm::vec3(-41.437f, -0.200f, -25.482f), glm::vec3(-40.437f, 13.967f, -24.482f) },  // Tree12
        { glm::vec3(34.101f, -0.200f, 23.233f), glm::vec3(35.101f, 11.031f, 24.233f) },  // Tree13
        { glm::vec3(73.867f, 0.586f, -21.001f), glm::vec3(74.867f, 11.990f, -20.001f) },  // Tree14
        { glm::vec3(52.205f, -0.200f, -6.549f), glm::vec3(53.205f, 16.822f, -5.549f) },  // Tree15
        { glm::vec3(-78.018f, -0.573f, -49.403f), glm::vec3(-77.018f, 13.382f, -48.403f) },  // Tree16
        { glm::vec3(-13.240f, -0.200f, -46.045f), glm::vec3(-12.240f, 8.246f, -45.045f) },  // Tree17
        { glm::vec3(43.694f, -0.200f, -13.279f), glm::vec3(44.694f, 14.462f, -12.279f) },  // Tree18
        { glm::vec3(-10.962f, -0.200f, -40.897f), glm::vec3(-9.962f, 11.933f, -39.897f) },  // Tree19
        { glm::vec3(9.823f, -0.200f, -38.628f), glm::vec3(10.823f, 8.363f, -37.628f) },  // Tree20
        { glm::vec3(62.317f, -0.224f, -17.005f), glm::vec3(63.317f, 18.070f, -16.005f) },  // Tree21
        { glm::vec3(47.843f, 0.418f, -47.214f), glm::vec3(48.843f, 12.483f, -46.214f) },  // Tree22
        { glm::vec3(51.610f, -0.400f, -0.120f), glm::vec3(57.925f, 4.319f, 8.631f) },  // Rock1
        { glm::vec3(48.808f, -0.400f, -15.268f), glm::vec3(52.840f, 2.286f, -8.709f) },  // Rock2
        { glm::vec3(22.970f, -0.398f, 45.445f), glm::vec3(31.565f, 3.877f, 52.226f) },  // Rock3
        { glm::vec3(-0.324f, -0.400f, -45.377f), glm::vec3(4.338f, 2.259f, -38.501f) },  // Rock4
        { glm::vec3(48.850f, -0.406f, 22.714f), glm::vec3(57.536f, 4.291f, 28.963f) },  // Rock5
        { glm::vec3(48.920f, -0.395f, 33.549f), glm::vec3(54.092f, 2.086f, 40.356f) },  // Rock6
        { glm::vec3(-41.413f, -0.400f, -7.482f), glm::vec3(-31.459f, 5.636f, 4.865f) },  // Rock7
        { glm::vec3(58.731f, -0.596f, 41.625f), glm::vec3(64.720f, 1.759f, 48.349f) },  // Rock8
        { glm::vec3(-41.093f, 0.360f, 47.666f), glm::vec3(-32.076f, 6.535f, 59.609f) },  // Rock9
        { glm::vec3(30.545f, -0.400f, 7.041f), glm::vec3(37.928f, 2.389f, 12.257f) },  // Rock10
        { glm::vec3(58.478f, -0.472f, 8.883f), glm::vec3(67.078f, 3.556f, 16.268f) },  // Rock11
        { glm::vec3(-41.250f, -0.259f, 41.189f), glm::vec3(-37.105f, 2.482f, 47.900f) },  // Rock12
        { glm::vec3(-27.200f, 0.000f, -25.200f), glm::vec3(27.200f, 9.200f, -22.800f) },  // Wall0
        { glm::vec3(-27.200f, 0.000f, 20.800f), glm::vec3(-9.000f, 9.200f, 23.200f) },  // Wall1
        { glm::vec3(9.000f, 0.000f, 20.800f), glm::vec3(27.200f, 9.200f, 23.200f) },  // Wall2
        { glm::vec3(-27.200f, 0.000f, -25.200f), glm::vec3(-24.800f, 9.200f, 23.200f) },  // Wall3
        { glm::vec3(24.800f, 0.000f, -25.200f), glm::vec3(27.200f, 9.200f, 23.200f) },  // Wall4
        { glm::vec3(-9.000f, 0.000f, 18.800f), glm::vec3(-3.000f, 13.200f, 25.200f) },  // Wall5
        { glm::vec3(3.000f, 0.000f, 18.800f), glm::vec3(9.000f, 13.200f, 25.200f) },  // Wall6
        // decorul adaugat (Poly Haven)
        { glm::vec3(-18.300f, 0.000f, 11.000f), glm::vec3(-13.700f, 1.000f, 15.000f) },  // grupul de butoaie
        { glm::vec3(12.600f, 0.000f, -5.400f), glm::vec3(14.600f, 0.900f, -4.400f) },  // butoaiele de vin
        { glm::vec3(6.000f, 0.000f, -5.200f), glm::vec3(6.800f, 0.400f, -4.600f) },  // lada mica
        { glm::vec3(18.900f, 0.000f, -5.200f), glm::vec3(21.400f, 0.900f, -4.000f) },  // lazile stivuite
        { glm::vec3(16.000f, 0.000f, -5.500f), glm::vec3(17.200f, 0.900f, -4.900f) },  // banca
        { glm::vec3(-13.500f, 0.000f, 7.900f), glm::vec3(-10.500f, 0.750f, 10.100f) },  // masa de picnic
        { glm::vec3(-14.600f, 0.000f, 32.700f), glm::vec3(-13.000f, 0.600f, 34.300f) },  // buturuga cu toporul
        // sala de banchet din coltul de est
        { glm::vec3(18.600f, 0.000f, 1.600f), glm::vec3(19.000f, 3.000f, 2.000f) },     // stalpii din fata
        { glm::vec3(18.600f, 0.000f, 5.200f), glm::vec3(19.000f, 3.000f, 5.600f) },
        { glm::vec3(18.600f, 0.000f, 8.800f), glm::vec3(19.000f, 3.000f, 9.200f) },
        { glm::vec3(18.600f, 0.000f, 12.400f), glm::vec3(19.000f, 3.000f, 12.800f) },
        { glm::vec3(18.600f, 0.000f, 16.000f), glm::vec3(19.000f, 3.000f, 16.400f) },
        { glm::vec3(20.200f, 0.000f, 3.100f), glm::vec3(22.600f, 1.000f, 16.200f) },    // masa lunga si scaunele
        { glm::vec3(23.750f, 0.000f, 4.200f), glm::vec3(24.800f, 1.000f, 6.600f) },     // canapelele
        { glm::vec3(23.750f, 0.000f, 11.400f), glm::vec3(24.800f, 1.000f, 13.800f) },
        // gardul gradinii (cu intrare pe latura dinspre drum)
        { glm::vec3(14.400f, 0.000f, 27.900f), glm::vec3(23.600f, 1.000f, 28.100f) },
        { glm::vec3(14.400f, 0.000f, 35.900f), glm::vec3(23.600f, 1.000f, 36.100f) },
        { glm::vec3(23.400f, 0.000f, 27.900f), glm::vec3(23.600f, 1.000f, 36.100f) },
        { glm::vec3(14.400f, 0.000f, 27.900f), glm::vec3(14.600f, 1.000f, 31.000f) },
        { glm::vec3(14.400f, 0.000f, 33.000f), glm::vec3(14.600f, 1.000f, 36.100f) },
        { glm::vec3(-40.600f, 0.000f, 7.900f), glm::vec3(-31.400f, 1.000f, 8.100f) },   // gardurile celor doua gradini noi
        { glm::vec3(-40.600f, 0.000f, 15.900f), glm::vec3(-31.400f, 1.000f, 16.100f) },
        { glm::vec3(-31.600f, 0.000f, 7.900f), glm::vec3(-31.400f, 1.000f, 16.100f) },
        { glm::vec3(-40.600f, 0.000f, 7.900f), glm::vec3(-40.400f, 1.000f, 11.000f) },
        { glm::vec3(-40.600f, 0.000f, 13.000f), glm::vec3(-40.400f, 1.000f, 16.100f) },
        { glm::vec3(33.400f, 0.000f, -16.100f), glm::vec3(42.600f, 1.000f, -15.900f) },
        { glm::vec3(33.400f, 0.000f, -8.100f), glm::vec3(42.600f, 1.000f, -7.900f) },
        { glm::vec3(42.400f, 0.000f, -16.100f), glm::vec3(42.600f, 1.000f, -7.900f) },
        { glm::vec3(33.400f, 0.000f, -16.100f), glm::vec3(33.600f, 1.000f, -13.000f) },
        { glm::vec3(33.400f, 0.000f, -11.000f), glm::vec3(33.600f, 1.000f, -7.900f) },
        // curtea de antrenament (culoarul de la vest de donjon)
        { glm::vec3(-24.800f, 0.000f, -16.300f), glm::vec3(-24.300f, 2.000f, -4.700f) },   // rastelele de pe zid
        { glm::vec3(-21.300f, 0.000f, -13.300f), glm::vec3(-17.500f, 2.000f, -4.700f) },   // manechinele
        { glm::vec3(-23.600f, 0.000f, -18.700f), glm::vec3(-17.600f, 2.000f, -17.500f) },  // tintele
        // ferma de la est de castel
        { glm::vec3(40.300f, 0.000f, -4.000f), glm::vec3(47.700f, 6.000f, 4.000f) },       // hambarul
        { glm::vec3(36.000f, 0.000f, 7.800f), glm::vec3(48.000f, 1.000f, 8.200f) },        // tarcul: gard sud
        { glm::vec3(36.000f, 0.000f, 19.800f), glm::vec3(48.000f, 1.000f, 20.200f) },      // gard nord
        { glm::vec3(47.800f, 0.000f, 8.000f), glm::vec3(48.200f, 1.000f, 20.000f) },       // gard est
        { glm::vec3(35.800f, 0.000f, 8.000f), glm::vec3(36.200f, 1.000f, 12.000f) },       // gard vest (cu poarta la mijloc)
        { glm::vec3(35.800f, 0.000f, 16.000f), glm::vec3(36.200f, 1.000f, 20.000f) },
        { glm::vec3(45.800f, 0.000f, 21.300f), glm::vec3(48.200f, 1.800f, 23.700f) },      // cotetul
        // biblioteca din partea de vest a curtii
        { glm::vec3(-19.000f, 0.000f, 0.200f), glm::vec3(-18.600f, 3.000f, 0.600f) },   // stalp
        { glm::vec3(-19.000f, 0.000f, 3.800f), glm::vec3(-18.600f, 3.000f, 4.200f) },   // stalp
        { glm::vec3(-19.000f, 0.000f, 7.400f), glm::vec3(-18.600f, 3.000f, 7.800f) },   // stalp
        { glm::vec3(-19.000f, 0.000f, 11.000f), glm::vec3(-18.600f, 3.000f, 11.400f) },   // stalp
        { glm::vec3(-19.000f, 0.000f, 14.600f), glm::vec3(-18.600f, 3.000f, 15.000f) },   // stalp
        { glm::vec3(-24.800f, 0.000f, 0.900f), glm::vec3(-24.100f, 2.100f, 14.300f) },   // rafturile
        { glm::vec3(-22.600f, 0.000f, 2.400f), glm::vec3(-19.400f, 1.000f, 5.600f) },    // masa 1 + fotolii
        { glm::vec3(-22.600f, 0.000f, 9.900f), glm::vec3(-19.400f, 1.000f, 13.100f) },   // masa 2 + fotolii
        { glm::vec3(-24.500f, 0.000f, 7.300f), glm::vec3(-23.300f, 1.400f, 8.700f) },    // bustul
        // statuile de langa poarta, in curte
        { glm::vec3(-7.900f, 0.000f, 15.900f), glm::vec3(-6.100f, 2.100f, 17.700f) },
        { glm::vec3(6.100f, 0.000f, 15.900f), glm::vec3(7.900f, 2.100f, 17.700f) },
        // hambarul din vest si gradina de langa poteca
        { glm::vec3(-31.700f, 0.000f, 47.000f), glm::vec3(-24.300f, 6.000f, 55.000f) },
        { glm::vec3(-19.600f, 0.000f, 52.900f), glm::vec3(-10.400f, 1.000f, 53.100f) },
        { glm::vec3(-19.600f, 0.000f, 60.900f), glm::vec3(-10.400f, 1.000f, 61.100f) },
        { glm::vec3(-19.600f, 0.000f, 52.900f), glm::vec3(-19.400f, 1.000f, 61.100f) },
        { glm::vec3(-10.600f, 0.000f, 52.900f), glm::vec3(-10.400f, 1.000f, 56.000f) },
        { glm::vec3(-10.600f, 0.000f, 58.000f), glm::vec3(-10.400f, 1.000f, 61.100f) },
    };

     //pentru cele care se repeta

    const Placement USA_DONJON = { glm::vec3(-10.0f, 0.9f, -3.72f), 0.0f, 1.0f };   // peste usa veche a donjonului

    const int NUM_SCUTURI = 4;
    const Placement SCUTURI[NUM_SCUTURI] = {
        { glm::vec3(-5.5f, 4.8f, 18.72f), 0.0f, 1.0f },                  // pe poarta, spre curte
        { glm::vec3( 5.5f, 4.8f, 18.72f), 0.0f, 1.0f },
        { glm::vec3(-15.2f, 4.6f, -1.74f), glm::radians(180.0f), 1.0f }, // pe donjon, intorse spre curte
        { glm::vec3(-4.8f, 4.6f, -1.74f), glm::radians(180.0f), 1.0f },
    };

    const Placement BUTOAIE = { glm::vec3(-16.0f, 0.0f, 13.0f), glm::radians(30.0f), 1.0f };  // grupul de butoaie de langa poarta

    const int NUM_BUTOAIE_VIN = 2;
    const Placement BUTOAIE_VIN[NUM_BUTOAIE_VIN] = {
        { glm::vec3(13.0f, 0.0f, -4.8f), 0.0f, 1.0f },                   // in fata cazarmei
        { glm::vec3(14.2f, 0.0f, -5.0f), glm::radians(40.0f), 1.0f },
    };

    const int NUM_LAZI = 3;
    const Placement LAZI[NUM_LAZI] = {
        { glm::vec3(6.4f, 0.0f, -4.9f), glm::radians(15.0f), 1.0f },     // langa cufar
        { glm::vec3(19.5f, 0.45f, -4.6f), glm::radians(80.0f), 1.0f },   // pusa deasupra lazii mari
        { glm::vec3(20.9f, 0.0f, -4.9f), glm::radians(-10.0f), 1.0f },
    };
    const Placement LADA_MARE = { glm::vec3(19.5f, 0.0f, -4.6f), glm::radians(90.0f), 1.0f };

    const Placement BANCA = { glm::vec3(16.6f, 0.0f, -5.2f), 0.0f, 1.0f };
    const Placement MASA = { glm::vec3(-12.0f, 0.0f, 9.0f), glm::radians(90.0f), 1.0f };

    const int NUM_GALETI = 4;
    const Placement GALETI[NUM_GALETI] = {
        { glm::vec3(5.2f, 0.0f, 6.2f), 0.0f, 1.0f },                     // langa fantana
        { glm::vec3(-13.2f, 0.0f, 15.2f), glm::radians(25.0f), 1.0f },   // langa butoaie
        { glm::vec3(-8.7f, 0.0f, 38.6f), glm::radians(70.0f), 1.0f },    // langa foc
        { glm::vec3(13.9f, 0.0f, 33.6f), glm::radians(15.0f), 1.0f },    // la intrarea in gradina
    };

    const Placement BUTURUGA = { glm::vec3(-13.8f, 0.17f, 33.5f), glm::radians(40.0f), 1.0f };
    // toporul e infipt in buturuga: pe langa T * R * S are si o inclinare in jurul axei X
    const Placement TOPOR = { glm::vec3(-13.75f, 0.67f, 33.5f), glm::radians(110.0f), 1.4f };
    const float TOPOR_INCLINARE = glm::radians(18.0f);

    // plantele de pe iarba, afara (rotatii si marimi putin diferite, ca sa nu arate copiate)
    const int NUM_FLORI_GALBENE = 3;
    const Placement FLORI_GALBENE[NUM_FLORI_GALBENE] = {
        { glm::vec3(-8.0f, -0.02f, 46.0f), glm::radians(86.0f), 1.66f },
        { glm::vec3(11.5f, -0.02f, 52.0f), glm::radians(133.0f), 1.68f },
        { glm::vec3(-12.0f, 0.76f, 70.0f), glm::radians(225.0f), 1.47f },
    };
    const int NUM_FLORI_PORTOCALII = 3;
    const Placement FLORI_PORTOCALII[NUM_FLORI_PORTOCALII] = {
        { glm::vec3(12.0f, -0.02f, 46.0f), glm::radians(5.0f), 1.44f },
        { glm::vec3(-9.0f, 0.0f, 58.0f), glm::radians(93.0f), 1.25f },
        { glm::vec3(11.0f, -0.42f, 78.0f), glm::radians(358.0f), 1.32f },
    };
    const int NUM_MACRIS = 4;
    const Placement MACRIS[NUM_MACRIS] = {
        { glm::vec3(-6.0f, -0.02f, 40.0f), glm::radians(301.0f), 4.08f },
        { glm::vec3(-0.5f, -0.03f, 60.0f), glm::radians(230.0f), 3.75f },
        { glm::vec3(-25.0f, -0.02f, 30.0f), glm::radians(229.0f), 4.47f },
        { glm::vec3(25.5f, -0.02f, 27.5f), glm::radians(188.0f), 4.34f },
    };
    const int NUM_FERIGI = 5;
    const Placement FERIGI[NUM_FERIGI] = {
        { glm::vec3(-16.0f, -0.02f, 46.0f), glm::radians(242.0f), 1.19f },
        { glm::vec3(14.0f, -0.02f, 42.0f), glm::radians(273.0f), 1.36f },
        { glm::vec3(-19.0f, 0.60f, 64.0f), glm::radians(108.0f), 1.18f },
        { glm::vec3(31.5f, -0.02f, 33.5f), glm::radians(20.0f), 1.30f },     // pe malul lacului de est
        { glm::vec3(-48.5f, -0.02f, 25.0f), glm::radians(200.0f), 1.25f },   // pe malul lacului de vest
    };
    const int NUM_TUFISURI = 3;
    const Placement TUFISURI[NUM_TUFISURI] = {
        { glm::vec3(-28.0f, -0.02f, 22.0f), glm::radians(312.0f), 1.53f },
        { glm::vec3(27.0f, -0.02f, 32.0f), glm::radians(259.0f), 1.68f },
        { glm::vec3(17.0f, 0.10f, 68.0f), glm::radians(257.0f), 1.70f },
    };

    // ===================================================== sala de banchet din coltul de est al curtii
    // constructia (podea, stalpi, grinzi, acoperis) e facuta de mine in Blender din cutii
    const Placement SALA = { glm::vec3(21.7f, 0.0f, 9.0f), 0.0f, 1.0f };
    const float PODEA_Y = 0.06f;                 // grosimea podelei: totul din sala sta pe ea

    // masa lunga: 4 mese puse cap la cap, fiecare marita de 1.4 ori (2.52 m) => ~10 m
    const float MASA_X = 21.4f;                  // axa mesei (de-a lungul lui z)
    const float MASA_Y = PODEA_Y + 0.77f;        // inaltimea blatului
    const int NUM_MESE = 4;
    const Placement MESE[NUM_MESE] = {
        { glm::vec3(MASA_X, PODEA_Y, 5.22f), glm::radians(90.0f), 1.4f },
        { glm::vec3(MASA_X, PODEA_Y, 7.74f), glm::radians(90.0f), 1.4f },
        { glm::vec3(MASA_X, PODEA_Y, 10.26f), glm::radians(90.0f), 1.4f },
        { glm::vec3(MASA_X, PODEA_Y, 12.78f), glm::radians(90.0f), 1.4f },
    };

    // locurile de pe margini: le calculam in bucla (vezi drawObjects): scaun + farfurie + pocal
    const int LOCURI_PE_PARTE = 8;
    const float PRIMUL_LOC_Z = 4.6f;
    const float DISTANTA_LOCURI = 1.2f;
    const float SCAUN_SCALA = 0.6f;              // scaunul gotic e foarte mare in model (2.27 m)

    // scaunele din capetele mesei, mai mari (ca niste tronuri)
    const int NUM_SCAUNE_CAP = 2;
    const Placement SCAUNE_CAP[NUM_SCAUNE_CAP] = {
        { glm::vec3(MASA_X, PODEA_Y, 3.35f), 0.0f, 0.75f },
        { glm::vec3(MASA_X, PODEA_Y + 0.27f, 15.3f), glm::radians(180.0f), 0.9f },   // tronul, pe podium
    };

    // podiumul tronului, in capatul mesei
    const Placement PODIUM = { glm::vec3(MASA_X, PODEA_Y, 15.3f), 0.0f, 1.0f };

    // canapelele chinezesti, cu spatele la zid
    const int NUM_CANAPELE = 2;
    const Placement CANAPELE[NUM_CANAPELE] = {
        { glm::vec3(24.25f, PODEA_Y, 5.4f), glm::radians(-90.0f), 1.0f },
        { glm::vec3(24.25f, PODEA_Y, 12.6f), glm::radians(-90.0f), 1.0f },
    };

    // pe mijlocul mesei
    const int NUM_CANDELABRE = 3;
    const Placement CANDELABRE[NUM_CANDELABRE] = {
        { glm::vec3(MASA_X, MASA_Y, 6.4f), 0.0f, 1.0f },
        { glm::vec3(MASA_X, MASA_Y, 9.0f), glm::radians(30.0f), 1.0f },
        { glm::vec3(MASA_X, MASA_Y, 12.4f), 0.0f, 1.0f },
    };
    const int NUM_FARFURII_CAP = 2;
    const Placement FARFURII_CAP[NUM_FARFURII_CAP] = {
        { glm::vec3(MASA_X, MASA_Y, 4.2f), 0.0f, 1.0f },
        { glm::vec3(MASA_X, MASA_Y, 13.8f), glm::radians(60.0f), 1.0f },
    };
    const int NUM_CASTROANE = 2;
    const Placement CASTROANE[NUM_CASTROANE] = {
        { glm::vec3(MASA_X, MASA_Y, 7.6f), 0.0f, 1.0f },
        { glm::vec3(MASA_X, MASA_Y, 10.9f), glm::radians(40.0f), 1.0f },
    };
    const int NUM_MERE = 7;
    const Placement MERE[NUM_MERE] = {
        { glm::vec3(MASA_X - 0.04f, MASA_Y + 0.03f, 7.57f), 0.0f, 1.0f },          // in primul castron
        { glm::vec3(MASA_X + 0.05f, MASA_Y + 0.03f, 7.64f), glm::radians(70.0f), 1.0f },
        { glm::vec3(MASA_X, MASA_Y + 0.03f, 10.9f), glm::radians(150.0f), 1.0f },   // in al doilea
        { glm::vec3(MASA_X + 0.04f, MASA_Y + 0.02f, 13.85f), glm::radians(30.0f), 1.0f },  // pe farfuria din capat
        { glm::vec3(13.75f, 0.03f, 30.57f), 0.0f, 1.0f },                    // in cosul de la gradina
        { glm::vec3(13.85f, 0.03f, 30.63f), glm::radians(90.0f), 1.0f },
        { glm::vec3(13.80f, 0.05f, 30.52f), glm::radians(200.0f), 1.0f },
    };
    const Placement CEAPA = { glm::vec3(MASA_X - 0.05f, MASA_Y + 0.02f, 13.75f), 0.0f, 1.0f };
    const Placement CARTOF = { glm::vec3(MASA_X, MASA_Y + 0.07f, 4.2f), 0.0f, 1.0f };
    const Placement TOCATOR = { glm::vec3(MASA_X, MASA_Y, 8.2f), glm::radians(90.0f), 1.0f };
    const Placement CUTIE_BRANZA = { glm::vec3(MASA_X, MASA_Y + 0.04f, 8.25f), glm::radians(90.0f), 1.0f };   // pe tocator
    const int NUM_CANI = 2;
    const Placement CANI[NUM_CANI] = {
        { glm::vec3(MASA_X, MASA_Y, 9.8f), glm::radians(45.0f), 1.0f },
        { glm::vec3(MASA_X + 0.05f, MASA_Y, 4.85f), glm::radians(200.0f), 1.0f },
    };
    // policandrele atarna de tavan (modelul are punctul de prindere in origine, sus)
    const int NUM_POLICANDRE = 2;
    const Placement POLICANDRE[NUM_POLICANDRE] = {
        { glm::vec3(MASA_X, 3.74f, 6.3f), 0.0f, 1.0f },
        { glm::vec3(MASA_X, 3.74f, 11.7f), glm::radians(45.0f), 1.0f },
    };
    // scuturi: pe stalpii din fata (spre curte) si pe zid, deasupra canapelelor
    const int NUM_SCUTURI_SALA = 5;
    const Placement SCUTURI_SALA[NUM_SCUTURI_SALA] = {
        { glm::vec3(18.55f, 1.9f, 5.4f), glm::radians(90.0f), 1.0f },
        { glm::vec3(18.55f, 1.9f, 9.0f), glm::radians(90.0f), 1.0f },
        { glm::vec3(18.55f, 1.9f, 12.6f), glm::radians(90.0f), 1.0f },
        { glm::vec3(24.72f, 2.3f, 5.4f), glm::radians(90.0f), 1.0f },
        { glm::vec3(24.72f, 2.3f, 12.6f), glm::radians(90.0f), 1.0f },
    };

    // ===================================================== gradina de legume, afara, langa drum
    // gardul si straturile sunt un singur model (facut de mine), desenat de 3 ori; legumele le punem relativ la fiecare gradina
    const int NUM_GRADINI = 4;
    const Placement GRADINI[NUM_GRADINI] = {
        { glm::vec3(19.0f, 0.0f, 32.0f), 0.0f, 1.0f },     // langa drum, in dreapta portii
        { glm::vec3(-36.0f, 0.0f, 12.0f), 0.0f, 1.0f },    // la vest de castel
        { glm::vec3(38.0f, 0.0f, -12.0f), 0.0f, 1.0f },    // langa ferma
        { glm::vec3(-15.0f, 0.0f, 57.0f), glm::radians(180.0f), 1.0f },   // in vest, langa poteca (intrarea spre drum)
    };
    const int NUM_STRATURI = 4;
    const float STRAT_X[NUM_STRATURI] = { -2.7f, -0.9f, 0.9f, 2.7f };   // in coordonatele gradinii
    const float STRAT_Y = 0.29f;                 // inaltimea pamantului din strat
    const int PLANTE_PE_RAND = 8;
    const Placement COS = { glm::vec3(13.8f, 0.0f, 30.6f), glm::radians(20.0f), 1.0f };   // cos cu mere la intrare

    // ===================================================== lacuri: o elipsa de apa, scalata si rotita
    // sub fiecare lac am adancit terenul, deci apa se vede doar in groapa
    const int NUM_LACURI = 3;
    const Placement LACURI[NUM_LACURI] = {
        { glm::vec3(40.0f, -0.25f, 38.0f), glm::radians(20.0f), 7.0f },    // la est de drum
        { glm::vec3(-42.0f, -0.25f, 27.0f), glm::radians(-15.0f), 6.0f },  // la vest de castel
        { glm::vec3(78.0f, -0.35f, 60.0f), 0.0f, 9.0f },                   // departe, spre est
    };

    // ===================================================== curtea de antrenament (culoarul de la vest de donjon)
    // modelele sunt de la Quaternius (CC0); le-am adus la dimensiuni reale in Blender
    const int NUM_RASTELE = 3;
    const Placement RASTELE[NUM_RASTELE] = {                          // rastele cu sabii, pe zidul de vest
        { glm::vec3(-24.58f, 1.0f, -6.0f), glm::radians(90.0f), 1.0f },
        { glm::vec3(-24.58f, 1.0f, -10.5f), glm::radians(90.0f), 1.0f },
        { glm::vec3(-24.58f, 1.0f, -15.0f), glm::radians(90.0f), 1.0f },
    };
    const int NUM_SCUTURI_ROTUNDE = 2;
    const Placement SCUTURI_ROTUNDE[NUM_SCUTURI_ROTUNDE] = {          // intre rastele
        { glm::vec3(-24.68f, 2.1f, -8.25f), glm::radians(90.0f), 1.0f },
        { glm::vec3(-24.68f, 2.1f, -12.75f), glm::radians(90.0f), 1.0f },
    };
    const int NUM_MANECHINE = 4;
    const Placement MANECHINE[NUM_MANECHINE] = {
        { glm::vec3(-20.5f, 0.0f, -5.5f), glm::radians(90.0f), 1.0f },
        { glm::vec3(-20.5f, 0.0f, -9.0f), glm::radians(90.0f), 1.0f },
        { glm::vec3(-20.5f, 0.0f, -12.5f), glm::radians(90.0f), 1.0f },
        { glm::vec3(-18.2f, 0.0f, -7.2f), glm::radians(60.0f), 1.0f },
    };
    // armurile stau pe manechine: aceeasi pozitie (x, z), ridicate la inaltimea pieptului
    const float ARMURA_Y = 0.85f;
    const Placement ARMURA_METAL = { glm::vec3(-20.5f, ARMURA_Y, -5.5f), glm::radians(90.0f), 1.2f };
    const Placement ARMURA_PIELE = { glm::vec3(-20.5f, ARMURA_Y + 0.02f, -9.0f), glm::radians(90.0f), 1.25f };
    const int NUM_TINTE = 3;
    const Placement TINTE[NUM_TINTE] = {                              // tinte pentru tir cu arcul, la capatul culoarului
        { glm::vec3(-22.8f, 0.0f, -18.0f), 0.0f, 1.0f },
        { glm::vec3(-20.6f, 0.0f, -18.3f), glm::radians(8.0f), 1.0f },
        { glm::vec3(-18.4f, 0.0f, -18.0f), glm::radians(-8.0f), 1.0f },
    };
    // sabiile infipte in pamant si sulitele sprijinite de donjon: au si o inclinare (vezi drawObjects)
    const int NUM_SABII = 3;
    const Placement SABII[NUM_SABII] = {
        { glm::vec3(-19.2f, 0.85f, -10.8f), glm::radians(20.0f), 1.0f },
        { glm::vec3(-19.0f, 0.85f, -11.5f), glm::radians(75.0f), 1.0f },
        { glm::vec3(-22.2f, 0.85f, -14.0f), glm::radians(140.0f), 1.0f },
    };
    const int NUM_SULITE = 4;
    const Placement SULITE[NUM_SULITE] = {
        { glm::vec3(-17.3f, 0.0f, -4.0f), glm::radians(90.0f), 1.0f },
        { glm::vec3(-17.3f, 0.0f, -4.6f), glm::radians(90.0f), 1.0f },
        { glm::vec3(-17.3f, 0.0f, -14.5f), glm::radians(90.0f), 1.0f },
        { glm::vec3(-17.3f, 0.0f, -15.1f), glm::radians(90.0f), 1.0f },
    };
    const float SULITA_INCLINARE = 12.0f;   // grade, spre zidul donjonului

    // ===================================================== ferma de la est de castel
    const int NUM_HAMBARE = 2;
    const Placement HAMBARE[NUM_HAMBARE] = {
        { glm::vec3(44.0f, 0.0f, 0.0f), glm::radians(-90.0f), 1.0f },    // la ferma, deschis spre castel
        { glm::vec3(-28.0f, 0.05f, 51.0f), glm::radians(90.0f), 1.0f },  // in vest, la capatul potecii, deschis spre drum
    };
    const Placement CARUTA2 = { glm::vec3(-22.0f, 0.0f, 46.5f), glm::radians(-25.0f), 1.0f };
    const Placement CARUTA = { glm::vec3(38.5f, 0.0f, -5.0f), glm::radians(35.0f), 1.0f };
    const Placement CARUTA_PIATA = { glm::vec3(39.0f, 0.0f, 5.0f), glm::radians(-20.0f), 1.0f };
    const Placement COTET = { glm::vec3(47.0f, 0.0f, 22.5f), glm::radians(180.0f), 1.0f };
    const int NUM_SNOPI = 15;
    const Placement SNOPI[NUM_SNOPI] = {                              // snopi de fan, in hambar si in jurul lui
        { glm::vec3(42.0f, 0.0f, -2.0f), 0.0f, 1.0f }, { glm::vec3(42.9f, 0.0f, -2.2f), glm::radians(40.0f), 1.0f },
        { glm::vec3(42.4f, 0.0f, -1.2f), glm::radians(80.0f), 1.1f }, { glm::vec3(45.5f, 0.0f, 2.3f), glm::radians(20.0f), 1.0f },
        { glm::vec3(46.3f, 0.0f, 2.1f), glm::radians(130.0f), 0.9f }, { glm::vec3(39.6f, 0.0f, -2.6f), 0.0f, 1.0f },
        { glm::vec3(39.9f, 0.0f, 2.6f), glm::radians(60.0f), 1.0f }, { glm::vec3(37.4f, 0.0f, 9.0f), glm::radians(10.0f), 0.9f },
        { glm::vec3(46.8f, 0.0f, 18.9f), glm::radians(200.0f), 1.0f },
        { glm::vec3(-29.5f, 0.05f, 49.5f), 0.0f, 1.0f }, { glm::vec3(-30.0f, 0.05f, 52.3f), glm::radians(60.0f), 1.1f },   // in hambarul din vest
        { glm::vec3(-28.8f, 0.05f, 53.0f), glm::radians(140.0f), 1.0f }, { glm::vec3(-23.4f, 0.0f, 48.3f), glm::radians(20.0f), 1.0f },
        { glm::vec3(-23.6f, 0.0f, 54.0f), glm::radians(80.0f), 0.9f }, { glm::vec3(-21.0f, 0.0f, 44.8f), glm::radians(200.0f), 1.0f },
    };
    // tarcul: segmente de gard de 4 m (cu o poarta pe latura de vest)
    const int NUM_GARDURI = 11;
    const Placement GARDURI[NUM_GARDURI] = {
        { glm::vec3(38.0f, 0.0f, 8.0f), 0.0f, 1.0f }, { glm::vec3(42.0f, 0.0f, 8.0f), 0.0f, 1.0f }, { glm::vec3(46.0f, 0.0f, 8.0f), 0.0f, 1.0f },
        { glm::vec3(38.0f, 0.0f, 20.0f), 0.0f, 1.0f }, { glm::vec3(42.0f, 0.0f, 20.0f), 0.0f, 1.0f }, { glm::vec3(46.0f, 0.0f, 20.0f), 0.0f, 1.0f },
        { glm::vec3(48.0f, 0.0f, 10.0f), glm::radians(90.0f), 1.0f }, { glm::vec3(48.0f, 0.0f, 14.0f), glm::radians(90.0f), 1.0f }, { glm::vec3(48.0f, 0.0f, 18.0f), glm::radians(90.0f), 1.0f },
        { glm::vec3(36.0f, 0.0f, 10.0f), glm::radians(90.0f), 1.0f }, { glm::vec3(36.0f, 0.0f, 18.0f), glm::radians(90.0f), 1.0f },
    };
    // animalele din tarc
    const int NUM_VACI = 3;
    const Placement VACI[NUM_VACI] = {
        { glm::vec3(39.0f, 0.0f, 11.0f), glm::radians(30.0f), 1.0f }, { glm::vec3(42.5f, 0.0f, 10.5f), glm::radians(110.0f), 1.0f },
        { glm::vec3(45.5f, 0.0f, 16.5f), glm::radians(250.0f), 1.0f },
    };
    const Placement VACA_MARO = { glm::vec3(40.5f, 0.0f, 17.5f), glm::radians(-60.0f), 1.0f };
    const int NUM_CAI = 3;
    const Placement CAI[NUM_CAI] = {
        { glm::vec3(44.0f, 0.0f, 13.5f), glm::radians(200.0f), 1.0f }, { glm::vec3(38.5f, 0.0f, 14.5f), glm::radians(80.0f), 1.0f },
        { glm::vec3(-21.0f, 0.0f, 49.2f), glm::radians(100.0f), 1.0f },   // langa caruta din vest
    };
    const Placement CAL_MARO = { glm::vec3(33.5f, 0.0f, 2.0f), glm::radians(160.0f), 1.0f };   // calul inhamat langa caruta, afara din tarc
    const int NUM_OI = 5;
    const Placement OI[NUM_OI] = {
        { glm::vec3(45.5f, 0.0f, 10.5f), glm::radians(10.0f), 1.0f }, { glm::vec3(46.5f, 0.0f, 11.6f), glm::radians(70.0f), 0.9f },
        { glm::vec3(44.8f, 0.0f, 11.9f), glm::radians(160.0f), 1.0f }, { glm::vec3(41.5f, 0.0f, 18.5f), glm::radians(300.0f), 0.95f },
        { glm::vec3(37.8f, 0.0f, 18.3f), glm::radians(220.0f), 1.0f },
    };
    const int NUM_PORCI = 2;
    const Placement PORCI[NUM_PORCI] = {
        { glm::vec3(42.0f, 0.0f, 14.8f), glm::radians(45.0f), 1.0f }, { glm::vec3(43.2f, 0.0f, 15.6f), glm::radians(120.0f), 0.9f },
    };

    // ===================================================== brazi pe dealurile din jur (Quaternius, CC0)
    // pozitii alese aleator (in afara castelului, drumului, lacurilor si fermei), inaltimea luata de pe teren
    const int NUM_BRAZI = 20;
    const Placement BRAZI[NUM_BRAZI] = {
        { glm::vec3(-75.0f, 1.72f, -64.7f), glm::radians(48.0f), 1.0f },
        { glm::vec3(96.6f, 6.35f, -6.8f), glm::radians(315.0f), 1.11f },
        { glm::vec3(-68.3f, 1.81f, 33.8f), glm::radians(282.0f), 1.3f },
        { glm::vec3(-19.3f, -0.03f, -56.1f), glm::radians(117.0f), 1.03f },
        { glm::vec3(-92.2f, 3.55f, 94.7f), glm::radians(350.0f), 0.75f },
        { glm::vec3(80.4f, 0.2f, 22.7f), glm::radians(60.0f), 0.82f },
        { glm::vec3(-100.8f, -0.08f, 23.4f), glm::radians(96.0f), 1.0f },
        { glm::vec3(107.3f, 4.98f, 5.1f), glm::radians(214.0f), 1.1f },
        { glm::vec3(114.8f, 5.08f, 15.3f), glm::radians(303.0f), 0.92f },
        { glm::vec3(59.8f, 2.44f, -62.8f), glm::radians(51.0f), 0.77f },
        { glm::vec3(10.6f, 0.06f, -58.9f), glm::radians(151.0f), 0.96f },
        { glm::vec3(-58.1f, 4.53f, 75.6f), glm::radians(300.0f), 1.02f },
        { glm::vec3(42.6f, -0.15f, -32.4f), glm::radians(78.0f), 0.92f },
        { glm::vec3(28.4f, -0.15f, -47.6f), glm::radians(97.0f), 0.84f },
        { glm::vec3(-106.1f, 5.31f, -26.5f), glm::radians(314.0f), 0.79f },
        { glm::vec3(34.7f, 2.51f, 84.5f), glm::radians(292.0f), 1.29f },
        { glm::vec3(-75.7f, 5.16f, 104.0f), glm::radians(169.0f), 1.11f },
        { glm::vec3(-56.5f, 1.39f, -50.1f), glm::radians(159.0f), 0.93f },
        { glm::vec3(-41.1f, 0.74f, -51.8f), glm::radians(6.0f), 1.08f },
        { glm::vec3(-88.1f, 2.02f, 36.1f), glm::radians(265.0f), 1.16f },
    };
    const int NUM_BRAZI2 = 14;
    const Placement BRAZI2[NUM_BRAZI2] = {
        { glm::vec3(-93.9f, 2.01f, 10.4f), glm::radians(94.0f), 1.19f },
        { glm::vec3(93.2f, -0.47f, 74.7f), glm::radians(355.0f), 1.1f },
        { glm::vec3(113.1f, 6.98f, 40.8f), glm::radians(307.0f), 0.77f },
        { glm::vec3(-43.5f, 5.17f, 98.7f), glm::radians(100.0f), 1.04f },
        { glm::vec3(97.2f, 0.62f, 60.9f), glm::radians(205.0f), 0.81f },
        { glm::vec3(32.0f, 3.3f, 110.4f), glm::radians(172.0f), 0.8f },
        { glm::vec3(-30.5f, 0.59f, -58.0f), glm::radians(247.0f), 1.08f },
        { glm::vec3(-68.9f, 0.94f, 9.6f), glm::radians(200.0f), 0.89f },
        { glm::vec3(-17.0f, 2.25f, 75.8f), glm::radians(35.0f), 0.82f },
        { glm::vec3(56.7f, -0.17f, -17.4f), glm::radians(8.0f), 0.79f },
        { glm::vec3(-100.8f, 0.96f, -48.8f), glm::radians(243.0f), 1.25f },
        { glm::vec3(-9.6f, 3.62f, -102.1f), glm::radians(66.0f), 1.19f },
        { glm::vec3(-60.5f, 3.99f, 96.3f), glm::radians(39.0f), 1.23f },
        { glm::vec3(-57.9f, 0.12f, 120.2f), glm::radians(355.0f), 1.07f },
    };

    // ===================================================== biblioteca, in partea de vest a curtii
    // aceeasi constructie ca sala de banchet (acelasi model), intoarsa cu spatele la zidul de vest
    const Placement SALA_BIBLIOTECA = { glm::vec3(-21.7f, 0.0f, 7.6f), glm::radians(180.0f), 1.0f };
    const float PODEA_BIBLIOTECA = 0.06f;
    const int NUM_RAFTURI = 6;
    const Placement RAFTURI[NUM_RAFTURI] = {                         // rafturi pline cu carti, lipite de zid
        { glm::vec3(-24.45f, PODEA_BIBLIOTECA, 1.6f), glm::radians(90.0f), 1.0f },
        { glm::vec3(-24.45f, PODEA_BIBLIOTECA, 3.0f), glm::radians(90.0f), 1.0f },
        { glm::vec3(-24.45f, PODEA_BIBLIOTECA, 4.4f), glm::radians(90.0f), 1.0f },
        { glm::vec3(-24.45f, PODEA_BIBLIOTECA, 10.8f), glm::radians(90.0f), 1.0f },
        { glm::vec3(-24.45f, PODEA_BIBLIOTECA, 12.2f), glm::radians(90.0f), 1.0f },
        { glm::vec3(-24.45f, PODEA_BIBLIOTECA, 13.6f), glm::radians(90.0f), 1.0f },
    };
    const int NUM_MESE_ROTUNDE = 3;
    const Placement MESE_ROTUNDE[NUM_MESE_ROTUNDE] = {               // doua mese de citit + una sub bust
        { glm::vec3(-21.0f, PODEA_BIBLIOTECA, 4.0f), 0.0f, 0.8f },
        { glm::vec3(-21.0f, PODEA_BIBLIOTECA, 11.5f), glm::radians(40.0f), 0.8f },
        { glm::vec3(-23.9f, PODEA_BIBLIOTECA, 8.0f), 0.0f, 0.6f },
    };
    const float MASA_ROTUNDA_Y = PODEA_BIBLIOTECA + 0.80f;   // inaltimea blatului (1.0 m * 0.8)
    const int NUM_FOTOLII = 6;
    const Placement FOTOLII[NUM_FOTOLII] = {                         // cate 3 fotolii in jurul fiecarei mese, cu fata spre masa
        { glm::vec3(-20.51f, PODEA_BIBLIOTECA, 4.85f), glm::radians(-150.0f), 1.0f },
        { glm::vec3(-21.98f, PODEA_BIBLIOTECA, 4.00f), glm::radians(90.0f), 1.0f },
        { glm::vec3(-20.51f, PODEA_BIBLIOTECA, 3.15f), glm::radians(-30.0f), 1.0f },
        { glm::vec3(-20.51f, PODEA_BIBLIOTECA, 12.35f), glm::radians(-150.0f), 1.0f },
        { glm::vec3(-21.98f, PODEA_BIBLIOTECA, 11.50f), glm::radians(90.0f), 1.0f },
        { glm::vec3(-20.51f, PODEA_BIBLIOTECA, 10.65f), glm::radians(-30.0f), 1.0f },
    };
    const int NUM_CARTI_MASA = 3;
    const Placement CARTI_MASA[NUM_CARTI_MASA] = {                   // seturi de carti pe mese
        { glm::vec3(-21.25f, MASA_ROTUNDA_Y, 3.9f), glm::radians(30.0f), 1.0f },
        { glm::vec3(-21.2f, MASA_ROTUNDA_Y, 11.35f), glm::radians(-50.0f), 1.0f },
        { glm::vec3(-20.75f, MASA_ROTUNDA_Y, 11.8f), glm::radians(80.0f), 0.8f },
    };
    const Placement BUST = { glm::vec3(-23.9f, PODEA_BIBLIOTECA + 0.60f, 8.0f), glm::radians(90.0f), 1.6f };   // pe masuta mica
    const int NUM_SFESNICE_BIBLIOTECA = 2;
    const Placement SFESNICE_BIBLIOTECA[NUM_SFESNICE_BIBLIOTECA] = {
        { glm::vec3(-20.75f, MASA_ROTUNDA_Y, 4.25f), 0.0f, 1.0f },
        { glm::vec3(-21.25f, MASA_ROTUNDA_Y, 11.75f), 0.0f, 1.0f },
    };

    // ===================================================== verdeata si statui in curte
    const int NUM_STATUI = 2;
    const Placement STATUI[NUM_STATUI] = {                           // de o parte si de alta a portii, spre curte
        { glm::vec3(-7.0f, 0.0f, 16.8f), glm::radians(180.0f), 1.2f },
        { glm::vec3(7.0f, 0.0f, 16.8f), glm::radians(180.0f), 1.2f },
    };
    const int NUM_GHIVECE = 8;
    const Placement GHIVECE[NUM_GHIVECE] = {                         // plante in ghivece
        { glm::vec3(-11.6f, 0.0f, -1.2f), 0.0f, 3.5f }, { glm::vec3(-8.4f, 0.0f, -1.2f), glm::radians(90.0f), 3.5f },   // langa usa donjonului
        { glm::vec3(-2.0f, 0.0f, 3.6f), 0.0f, 3.2f }, { glm::vec3(5.0f, 0.0f, 10.4f), glm::radians(45.0f), 3.2f },        // langa fantana
        { glm::vec3(18.3f, 0.0f, 0.8f), 0.0f, 3.5f }, { glm::vec3(18.3f, 0.0f, 17.2f), glm::radians(120.0f), 3.5f },      // la sala de banchet
        { glm::vec3(-18.3f, 0.0f, -0.4f), 0.0f, 3.5f }, { glm::vec3(-18.3f, 0.0f, 15.6f), glm::radians(200.0f), 3.5f },   // la biblioteca
    };
    const int NUM_JARDINIERE = 6;
    const Placement JARDINIERE[NUM_JARDINIERE] = {                   // jardiniere cu flori, langa zidul de sud
        { glm::vec3(-20.0f, 0.0f, 20.2f), 0.0f, 1.3f }, { glm::vec3(-16.0f, 0.0f, 20.2f), 0.0f, 1.3f }, { glm::vec3(-12.0f, 0.0f, 20.2f), 0.0f, 1.3f },
        { glm::vec3(12.0f, 0.0f, 20.2f), 0.0f, 1.3f }, { glm::vec3(16.0f, 0.0f, 20.2f), 0.0f, 1.3f }, { glm::vec3(20.0f, 0.0f, 20.2f), 0.0f, 1.3f },
    };
    const float JARDINIERA_Y = 0.50f;                                // inaltimea pamantului din jardiniera
    const int NUM_PLANTE_ZID = 10;
    const Placement PLANTE_ZID[NUM_PLANTE_ZID] = {                   // plante mari in ghiveci la baza zidurilor (zid de sud, donjon, est, nord)
        { glm::vec3(-18.00f, 0.0f, 19.88f), glm::radians(0.0f), 5.0f },
        { glm::vec3(-13.00f, 0.0f, 19.88f), glm::radians(67.0f), 5.5f },
        { glm::vec3(13.00f, 0.0f, 19.88f), glm::radians(134.0f), 6.0f },
        { glm::vec3(18.00f, 0.0f, 19.88f), glm::radians(201.0f), 5.0f },
        { glm::vec3(-16.00f, 0.0f, -0.88f), glm::radians(268.0f), 5.5f },
        { glm::vec3(-4.00f, 0.0f, -0.88f), glm::radians(335.0f), 6.0f },
        { glm::vec3(23.88f, 0.0f, -14.00f), glm::radians(42.0f), 5.0f },
        { glm::vec3(23.88f, 0.0f, -18.50f), glm::radians(109.0f), 5.5f },
        { glm::vec3(8.00f, 0.0f, -21.88f), glm::radians(176.0f), 6.0f },
        { glm::vec3(14.00f, 0.0f, -21.88f), glm::radians(243.0f), 5.0f },
    };

    // ===================================================== dragonul (free3d.com, Personal Use), pe acoperisul donjonului
    const Placement DRAGON = { glm::vec3(-10.0f, 20.0f, -9.5f), 0.0f, 9.0f };   // acoperisul e la y = 20; modelul are 1 m inaltime -> 9 m, cu capul spre curte
}

#endif // SceneData_hpp
