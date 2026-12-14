#ifndef Camera_hpp
#define Camera_hpp

#include <glm/glm.hpp>
#include <glm/gtx/transform.hpp>

namespace gps {

    // MOVE_UP / MOVE_DOWN adaugate fata de schelet (urcare / coborare pe verticala)
    enum MOVE_DIRECTION {MOVE_FORWARD, MOVE_BACKWARD, MOVE_RIGHT, MOVE_LEFT, MOVE_UP, MOVE_DOWN};

    class Camera {

    public:
        //Camera constructor
        Camera(glm::vec3 cameraPosition, glm::vec3 cameraTarget, glm::vec3 cameraUp);
        //return the view matrix, using the glm::lookAt() function
        glm::mat4 getViewMatrix();
        //update the camera internal parameters following a camera move event
        void move(MOVE_DIRECTION direction, float speed);
        //update the camera internal parameters following a camera rotate event
        //yaw - camera rotation around the y axis
        //pitch - camera rotation around the x axis
        void rotate(float pitch, float yaw);

        glm::vec3 getPosition() const { return cameraPosition; }
        // muta camera fara sa-i schimbe directia (folosit la coliziuni)
        void setPosition(glm::vec3 position) {
            cameraPosition = position;
            cameraTarget = cameraPosition + cameraFrontDirection;
        }
        glm::vec3 getFrontDirection() const { return cameraFrontDirection; }
        // pune camera intr-o pozitie data, privind spre un punct (folosit de animatia de prezentare)
        void setPositionAndTarget(glm::vec3 position, glm::vec3 target);

    private:
        glm::vec3 cameraPosition;
        glm::vec3 cameraTarget;
        glm::vec3 cameraFrontDirection;
        glm::vec3 cameraRightDirection;
        glm::vec3 cameraUpDirection;

        float yaw;    // unghiul stanga-dreapta, in grade
        float pitch;  // unghiul sus-jos, in grade

        // recalculeaza directiile front / right din yaw si pitch
        void updateVectors();
    };
}

#endif /* Camera_hpp */
