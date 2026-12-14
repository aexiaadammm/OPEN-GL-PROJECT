#include "Camera.hpp"

namespace gps {

    //Camera constructor
    Camera::Camera(glm::vec3 cameraPosition, glm::vec3 cameraTarget, glm::vec3 cameraUp) {
        this->cameraUpDirection = cameraUp;
        setPositionAndTarget(cameraPosition, cameraTarget);
    }

    void Camera::setPositionAndTarget(glm::vec3 position, glm::vec3 target) {
        cameraPosition = position;
        cameraTarget = target;
        // directia in care priveste camera = tinta - pozitie 
        cameraFrontDirection = glm::normalize(target - position);
        // unghiurile  
        pitch = glm::degrees(asin(cameraFrontDirection.y)); //SUS JOS
        yaw = glm::degrees(atan2(cameraFrontDirection.z, cameraFrontDirection.x)); //STANGA DREAPTA
        // dreapta e prod vectorial dintre inainte si sus
        cameraRightDirection = glm::normalize(glm::cross(cameraFrontDirection, cameraUpDirection));
    }

     
    glm::mat4 Camera::getViewMatrix() {
        return glm::lookAt(cameraPosition, cameraPosition + cameraFrontDirection, cameraUpDirection);
    }

     
    void Camera::move(MOVE_DIRECTION direction, float speed) {
        switch (direction) {
        case MOVE_FORWARD:  cameraPosition += cameraFrontDirection * speed; break;
        case MOVE_BACKWARD: cameraPosition -= cameraFrontDirection * speed; break;
        case MOVE_RIGHT:    cameraPosition += cameraRightDirection * speed; break;
        case MOVE_LEFT:     cameraPosition -= cameraRightDirection * speed; break;
        case MOVE_UP:       cameraPosition += cameraUpDirection * speed; break;
        case MOVE_DOWN:     cameraPosition -= cameraUpDirection * speed; break;
        }
        cameraTarget = cameraPosition + cameraFrontDirection; //sa fie in fata camerei
    }

    
    void Camera::rotate(float pitch, float yaw) {
        this->yaw += yaw;
        this->pitch += pitch;
        // limitam pitch-ul ca sa nu se dea camera peste cap
        if (this->pitch > 89.0f)  this->pitch = 89.0f;
        if (this->pitch < -89.0f) this->pitch = -89.0f;
        updateVectors();
    }

    void Camera::updateVectors() {
        
        glm::vec3 front;
        front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
        front.y = sin(glm::radians(pitch));
        front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
        cameraFrontDirection = glm::normalize(front);
        cameraRightDirection = glm::normalize(glm::cross(cameraFrontDirection, cameraUpDirection));
        cameraTarget = cameraPosition + cameraFrontDirection;
    }
}
